#pragma once

#include "F4SE/API.h"
#include "F4SE/Impl/RegistrationTraits.h"
#include "F4SE/Interfaces.h"

namespace F4SE
{
	namespace Impl
	{
		template <class Filter>
		class EventFilter
		{
		public:
			/**
			 * The scripts registered for one Papyrus event, by VM handle, under the filter each registered with:
			 * SendEvent(filter) reaches the scripts of that filter. A std::string filter is saved as its text, a
			 * std::uint32_t one as a form ID (Load maps it to this session's), any other as its bytes.
			 */
			class RegistrationMapBase
			{
			public:
				RegistrationMapBase() = delete;
				RegistrationMapBase(const std::string_view& a_eventName);
				RegistrationMapBase(const RegistrationMapBase& a_rhs);
				RegistrationMapBase(RegistrationMapBase&& a_rhs);
				~RegistrationMapBase();

				RegistrationMapBase& operator=(const RegistrationMapBase& a_rhs);
				RegistrationMapBase& operator=(RegistrationMapBase&& a_rhs);

				bool Register(const RE::TESForm* a_form, Filter a_filter);
				bool Register(const RE::BGSBaseAlias* a_alias, Filter a_filter);
				bool Register(const RE::ActiveEffect* a_activeEffect, Filter a_filter);
				bool Unregister(const RE::TESForm* a_form, Filter a_filter);
				bool Unregister(const RE::BGSBaseAlias* a_alias, Filter a_filter);
				bool Unregister(const RE::ActiveEffect* a_activeEffect, Filter a_filter);
				void UnregisterAll(const RE::TESForm* a_form);
				void UnregisterAll(const RE::BGSBaseAlias* a_alias);
				void UnregisterAll(const RE::ActiveEffect* a_activeEffect);
				void UnregisterAll(RE::VMHandle a_handle);
				void Clear();
				bool Save(const SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version);
				bool Save(const SerializationInterface* a_intfc);
				bool Load(const SerializationInterface* a_intfc);
				void Revert(const SerializationInterface*);

			protected:
				using Lock = std::recursive_mutex;
				using Locker = std::lock_guard<Lock>;

				bool Register(const void* a_object, Filter a_filter, RE::VMTypeID a_typeID);
				bool Unregister(const void* a_object, Filter a_filter, RE::VMTypeID a_typeID);
				void UnregisterAll(const void* a_object, RE::VMTypeID a_typeID);
				void PersistAll(bool a_persist) const;

				bool SaveFilter(const SerializationInterface* a_intfc, const Filter& a_filter) const;
				bool LoadFilter(const SerializationInterface* a_intfc, Filter& a_filter) const;

				std::map<Filter, std::set<RE::VMHandle>> _regs;
				std::string                              _eventName;
				mutable Lock                             _lock;
			};

			template <class, class... Args>
			class RegistrationMap;

			template <class... Args>
				requires(RE::BSScript::detail::valid_parameter<Args> && ...)
			class RegistrationMap<void, Args...> :
				public RegistrationMapBase
			{
			private:
				using super = RegistrationMapBase;

			public:
				RegistrationMap() = delete;
				RegistrationMap(const RegistrationMap&) = default;
				RegistrationMap(RegistrationMap&&) = default;

				inline RegistrationMap(const std::string_view& a_eventName) :
					super(a_eventName)
				{}

				~RegistrationMap() = default;

				RegistrationMap& operator=(const RegistrationMap&) = default;
				RegistrationMap& operator=(RegistrationMap&&) = default;

				/**
				 * Sends the event now to the scripts registered under a_filter, with these arguments. Game thread only.
				 */
				inline void SendEvent(const Filter& a_filter, Args... a_args)
				{
					const auto vm = GetVM();
					if (!vm) {
						return;
					}
					typename super::Locker locker(this->_lock);
					const auto             it = this->_regs.find(a_filter);
					if (it == this->_regs.end()) {
						return;
					}
					const RE::BSFixedString eventName(this->_eventName);
					const auto              packed = RE::BSScript::detail::PackVariables(a_args...);
					for (auto& handle : it->second) {
						SendPackedEvent(*vm, handle, eventName, packed);
					}
				}

				/**
				 * Sends the event from F4SE's task queue, on the game thread. The map must outlive the task.
				 */
				inline void QueueEvent(Filter a_filter, Args... a_args)
				{
					std::tuple args(VMArg(std::forward<Args>(a_args))...);
					if (const auto task = GetTaskInterface()) {
						task->AddTask([a_filter, args, this]() mutable {
							SendEvent_Tuple(a_filter, std::move(args), index_sequence_for_tuple<decltype(args)>{});
						});
					}
				}

			private:
				template <class Tuple, std::size_t... I>
				inline void SendEvent_Tuple(const Filter& a_filter, Tuple&& a_tuple, std::index_sequence<I...>)
				{
					SendEvent(a_filter, std::get<I>(std::forward<Tuple>(a_tuple)).Unpack()...);
				}
			};

			template <>
			class RegistrationMap<void> :
				public RegistrationMapBase
			{
			private:
				using super = RegistrationMapBase;

			public:
				RegistrationMap() = delete;
				RegistrationMap(const RegistrationMap&) = default;
				RegistrationMap(RegistrationMap&&) = default;

				inline RegistrationMap(const std::string_view& a_eventName) :
					super(a_eventName)
				{}

				~RegistrationMap() = default;

				RegistrationMap& operator=(const RegistrationMap&) = default;
				RegistrationMap& operator=(RegistrationMap&&) = default;

				/**
				 * Sends the event now, without arguments, to the scripts registered under a_filter. Game thread only.
				 */
				inline void SendEvent(const Filter& a_filter)
				{
					const auto vm = GetVM();
					if (!vm) {
						return;
					}
					typename super::Locker locker(this->_lock);
					const auto             it = this->_regs.find(a_filter);
					if (it == this->_regs.end()) {
						return;
					}
					const RE::BSFixedString                        eventName(this->_eventName);
					const RE::BSScrapArray<RE::BSScript::Variable> none;
					for (auto& handle : it->second) {
						SendPackedEvent(*vm, handle, eventName, none);
					}
				}

				/**
				 * Sends the event from F4SE's task queue, on the game thread. The map must outlive the task.
				 */
				inline void QueueEvent(Filter a_filter)
				{
					if (const auto task = GetTaskInterface()) {
						task->AddTask([a_filter, this]() { SendEvent(a_filter); });
					}
				}
			};
		};

		template <class Filter>
		EventFilter<Filter>::RegistrationMapBase::RegistrationMapBase(const std::string_view& a_eventName) :
			_regs(),
			_eventName(a_eventName),
			_lock()
		{}

		template <class Filter>
		EventFilter<Filter>::RegistrationMapBase::RegistrationMapBase(const RegistrationMapBase& a_rhs) :
			_regs(),
			_eventName(a_rhs._eventName),
			_lock()
		{
			{
				Locker locker(a_rhs._lock);
				_regs = a_rhs._regs;
			}
			PersistAll(true);
		}

		template <class Filter>
		EventFilter<Filter>::RegistrationMapBase::RegistrationMapBase(RegistrationMapBase&& a_rhs) :
			_regs(),
			_eventName(a_rhs._eventName),
			_lock()
		{
			Locker locker(a_rhs._lock);
			_regs = std::move(a_rhs._regs);
			a_rhs._regs.clear();
		}

		template <class Filter>
		EventFilter<Filter>::RegistrationMapBase::~RegistrationMapBase()
		{
			PersistAll(false);
		}

		template <class Filter>
		auto EventFilter<Filter>::RegistrationMapBase::operator=(const RegistrationMapBase& a_rhs) -> RegistrationMapBase&
		{
			if (this == &a_rhs) {
				return *this;
			}

			Locker locker(_lock);
			Clear();
			{
				Locker rhsLocker(a_rhs._lock);
				_regs = a_rhs._regs;
				_eventName = a_rhs._eventName;
			}
			PersistAll(true);
			return *this;
		}

		template <class Filter>
		auto EventFilter<Filter>::RegistrationMapBase::operator=(RegistrationMapBase&& a_rhs) -> RegistrationMapBase&
		{
			if (this == &a_rhs) {
				return *this;
			}

			Locker locker(_lock);
			Locker rhsLocker(a_rhs._lock);
			Clear();
			_eventName = a_rhs._eventName;
			_regs = std::move(a_rhs._regs);
			a_rhs._regs.clear();
			return *this;
		}

		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Register(const RE::TESForm* a_form, Filter a_filter)
		{
			assert(a_form);
			return Register(a_form, std::move(a_filter), static_cast<RE::VMTypeID>(a_form->GetFormType()));
		}

		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Register(const RE::BGSBaseAlias* a_alias, Filter a_filter)
		{
			assert(a_alias);
			return Register(a_alias, std::move(a_filter), GetAliasVMTypeID(*a_alias));
		}

		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Register(const RE::ActiveEffect* a_activeEffect, Filter a_filter)
		{
			assert(a_activeEffect);
			return Register(a_activeEffect, std::move(a_filter), RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
		}

		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Unregister(const RE::TESForm* a_form, Filter a_filter)
		{
			assert(a_form);
			return Unregister(a_form, std::move(a_filter), static_cast<RE::VMTypeID>(a_form->GetFormType()));
		}

		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Unregister(const RE::BGSBaseAlias* a_alias, Filter a_filter)
		{
			assert(a_alias);
			return Unregister(a_alias, std::move(a_filter), GetAliasVMTypeID(*a_alias));
		}

		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Unregister(const RE::ActiveEffect* a_activeEffect, Filter a_filter)
		{
			assert(a_activeEffect);
			return Unregister(a_activeEffect, std::move(a_filter), RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
		}

		template <class Filter>
		void EventFilter<Filter>::RegistrationMapBase::UnregisterAll(const RE::TESForm* a_form)
		{
			assert(a_form);
			UnregisterAll(a_form, static_cast<RE::VMTypeID>(a_form->GetFormType()));
		}

		template <class Filter>
		void EventFilter<Filter>::RegistrationMapBase::UnregisterAll(const RE::BGSBaseAlias* a_alias)
		{
			assert(a_alias);
			UnregisterAll(a_alias, GetAliasVMTypeID(*a_alias));
		}

		template <class Filter>
		void EventFilter<Filter>::RegistrationMapBase::UnregisterAll(const RE::ActiveEffect* a_activeEffect)
		{
			assert(a_activeEffect);
			UnregisterAll(a_activeEffect, RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
		}

		/**
		 * Removes one handle from every filter it is registered under.
		 */
		template <class Filter>
		void EventFilter<Filter>::RegistrationMapBase::UnregisterAll(RE::VMHandle a_handle)
		{
			const auto vm = GetVM();
			if (!vm) {
				log::error("failed to get the VM"sv);
				return;
			}

			Locker locker(_lock);
			for (auto& [filter, handles] : _regs) {
				if (handles.erase(a_handle) != 0) {
					vm->GetObjectHandlePolicy().ReleaseHandle(a_handle);
				}
			}
		}

		template <class Filter>
		void EventFilter<Filter>::RegistrationMapBase::Clear()
		{
			Locker locker(_lock);
			PersistAll(false);
			_regs.clear();
		}

		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Save(const SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version)
		{
			assert(a_intfc);
			if (!a_intfc->OpenRecord(a_type, a_version)) {
				log::error("failed to open record"sv);
				return false;
			}
			return Save(a_intfc);
		}

		/**
		 * Writes the filter count, then per filter the filter, its handle count and its handles: libxse's record.
		 */
		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Save(const SerializationInterface* a_intfc)
		{
			assert(a_intfc);
			Locker            locker(_lock);
			const std::size_t numRegs = _regs.size();
			if (!a_intfc->WriteRecordData(numRegs)) {
				log::error("failed to save the filter count ({})"sv, numRegs);
				return false;
			}
			for (const auto& [filter, handles] : _regs) {
				const std::size_t numHandles = handles.size();
				if (!SaveFilter(a_intfc, filter) || !a_intfc->WriteRecordData(numHandles)) {
					log::error("failed to save a filter"sv);
					return false;
				}
				for (const auto handle : handles) {
					if (!a_intfc->WriteRecordData(handle)) {
						log::error("failed to save handle ({})"sv, handle);
						return false;
					}
				}
			}
			return true;
		}

		/**
		 * Reads what Save wrote, keeping the handles F4SE maps to this session under the filters it could read. Like
		 * RegistrationSetBase::Load, it leaves the VM's persist counts to the save.
		 */
		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Load(const SerializationInterface* a_intfc)
		{
			assert(a_intfc);
			std::size_t numRegs = 0;
			a_intfc->ReadRecordData(numRegs);

			Locker locker(_lock);
			_regs.clear();
			std::size_t  numHandles = 0;
			RE::VMHandle handle = 0;
			for (std::size_t i = 0; i < numRegs; ++i) {
				Filter     filter{};
				const bool loadedFilter = LoadFilter(a_intfc, filter);
				a_intfc->ReadRecordData(numHandles);
				for (std::size_t j = 0; j < numHandles; ++j) {
					a_intfc->ReadRecordData(handle);
					if (const auto resolved = a_intfc->ResolveHandle(handle); resolved && loadedFilter) {
						_regs[filter].insert(*resolved);
					}
				}
			}
			return true;
		}

		template <class Filter>
		void EventFilter<Filter>::RegistrationMapBase::Revert(const SerializationInterface*)
		{
			Clear();
		}

		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Register(const void* a_object, Filter a_filter, RE::VMTypeID a_typeID)
		{
			assert(a_object);
			const auto vm = GetVM();
			if (!vm) {
				log::error("failed to get the VM"sv);
				return false;
			}

			auto&      policy = vm->GetObjectHandlePolicy();
			const auto handle = policy.GetHandleForObject(a_typeID, a_object);
			if (handle == policy.EmptyHandle()) {
				log::error("failed to get a handle for the object"sv);
				return false;
			}

			bool added = false;
			{
				Locker locker(_lock);
				added = _regs[std::move(a_filter)].insert(handle).second;
			}
			if (added) {
				policy.PersistHandle(handle);
			}
			return added;
		}

		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::Unregister(const void* a_object, Filter a_filter, RE::VMTypeID a_typeID)
		{
			assert(a_object);
			const auto vm = GetVM();
			if (!vm) {
				log::error("failed to get the VM"sv);
				return false;
			}

			auto&      policy = vm->GetObjectHandlePolicy();
			const auto handle = policy.GetHandleForObject(a_typeID, a_object);
			if (handle == policy.EmptyHandle()) {
				log::error("failed to get a handle for the object"sv);
				return false;
			}

			Locker     locker(_lock);
			const auto it = _regs.find(a_filter);
			if (it == _regs.end() || it->second.erase(handle) == 0) {
				return false;
			}
			policy.ReleaseHandle(handle);
			return true;
		}

		template <class Filter>
		void EventFilter<Filter>::RegistrationMapBase::UnregisterAll(const void* a_object, RE::VMTypeID a_typeID)
		{
			assert(a_object);
			const auto vm = GetVM();
			if (!vm) {
				log::error("failed to get the VM"sv);
				return;
			}

			auto&      policy = vm->GetObjectHandlePolicy();
			const auto handle = policy.GetHandleForObject(a_typeID, a_object);
			if (handle == policy.EmptyHandle()) {
				log::error("failed to get a handle for the object"sv);
				return;
			}
			UnregisterAll(handle);
		}

		template <class Filter>
		void EventFilter<Filter>::RegistrationMapBase::PersistAll(bool a_persist) const
		{
			if (const auto vm = GetVM()) {
				auto& policy = vm->GetObjectHandlePolicy();
				for (const auto& [filter, handles] : _regs) {
					for (const auto handle : handles) {
						a_persist ? policy.PersistHandle(handle) : policy.ReleaseHandle(handle);
					}
				}
			}
		}

		/**
		 * A std::string filter is its length with the terminating zero, then its text with the zero; any other filter
		 * is its bytes.
		 */
		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::SaveFilter(const SerializationInterface* a_intfc, const Filter& a_filter) const
		{
			if constexpr (std::is_same_v<std::string, Filter>) {
				const std::size_t length = a_filter.length() + 1;
				return a_intfc->WriteRecordData(length) && a_intfc->WriteRecordData(a_filter.c_str(), static_cast<std::uint32_t>(length));
			} else {
				return a_intfc->WriteRecordData(a_filter);
			}
		}

		/**
		 * Reads a filter SaveFilter wrote. A std::uint32_t filter is a form ID, mapped to this session's: false when its
		 * plugin is gone.
		 */
		template <class Filter>
		bool EventFilter<Filter>::RegistrationMapBase::LoadFilter(const SerializationInterface* a_intfc, Filter& a_filter) const
		{
			if constexpr (std::is_same_v<std::string, Filter>) {
				std::size_t length = 0;
				if (!a_intfc->ReadRecordData(length) || length == 0) {
					return false;
				}
				a_filter.resize(length);
				if (a_intfc->ReadRecordData(a_filter.data(), static_cast<std::uint32_t>(length)) != length) {
					return false;
				}
				a_filter.resize(length - 1);
				return true;
			} else if constexpr (std::is_same_v<std::uint32_t, Filter>) {
				if (!a_intfc->ReadRecordData(a_filter)) {
					return false;
				}
				const auto resolved = a_intfc->ResolveFormID(a_filter);
				if (resolved) {
					a_filter = *resolved;
				}
				return resolved.has_value();
			} else {
				return a_intfc->ReadRecordData(a_filter) == sizeof(Filter);
			}
		}
	}

	template <class Filter, class... Args>
	using RegistrationMap = typename Impl::EventFilter<Filter>::template RegistrationMap<void, Args...>;
}
