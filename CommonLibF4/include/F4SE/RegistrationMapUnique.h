#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/FormUtil.h"

#include "F4SE/API.h"
#include "F4SE/Impl/RegistrationTraits.h"
#include "F4SE/Interfaces.h"

namespace F4SE
{
	namespace Impl
	{
		/**
		 * Filter is a class with `bool Save(const SerializationInterface*) const` and `bool Load(const
		 * SerializationInterface*)`, which a registration's record stores it with, and an operator< for the map.
		 */
		template <class Filter>
		class EventFilterUnique
		{
		public:
			using EventFilter = std::pair<Filter, bool>;
			using EventFilterHandleMap = std::map<EventFilter, std::set<RE::VMHandle>>;

			using PassFilterFunc = std::function<bool(const Filter&, bool)>;

			/**
			 * The scripts registered for one Papyrus event about one reference each, under a filter and a match flag:
			 * VM handles grouped by the form ID of the reference (or of the actor an effect is on). SendEvent(target,
			 * pass) reaches the scripts of that reference whose filter pass accepts.
			 */
			class RegistrationMapUniqueBase
			{
			public:
				RegistrationMapUniqueBase() = delete;
				RegistrationMapUniqueBase(const std::string_view& a_eventName);
				RegistrationMapUniqueBase(const RegistrationMapUniqueBase& a_rhs);
				RegistrationMapUniqueBase(RegistrationMapUniqueBase&& a_rhs) noexcept;
				~RegistrationMapUniqueBase();

				RegistrationMapUniqueBase& operator=(const RegistrationMapUniqueBase& a_rhs);
				RegistrationMapUniqueBase& operator=(RegistrationMapUniqueBase&& a_rhs) noexcept;

				bool Register(RE::TESForm* a_form, const Filter& a_filter, bool a_matchFilter);
				bool Register(RE::ActiveEffect* a_activeEffect, const Filter& a_filter, bool a_matchFilter);
				bool Register(RE::BGSRefAlias* a_alias, const Filter& a_filter, bool a_matchFilter);
				bool Unregister(RE::TESForm* a_form, const Filter& a_filter, bool a_matchFilter);
				bool Unregister(RE::ActiveEffect* a_activeEffect, const Filter& a_filter, bool a_matchFilter);
				bool Unregister(RE::BGSRefAlias* a_alias, const Filter& a_filter, bool a_matchFilter);
				void UnregisterAll(const RE::TESForm* a_form);
				void UnregisterAll(RE::ActiveEffect* a_activeEffect);
				void UnregisterAll(RE::BGSRefAlias* a_alias);
				void UnregisterAll(RE::VMHandle a_handle);
				void UnregisterAll(RE::TESFormID a_uniqueID);
				void Clear();
				bool Save(const SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version);
				bool Save(const SerializationInterface* a_intfc);
				bool Load(const SerializationInterface* a_intfc);
				void Revert(const SerializationInterface*);

			protected:
				using Lock = std::recursive_mutex;
				using Locker = std::lock_guard<Lock>;

				bool Register(const void* a_object, RE::TESFormID a_formID, EventFilter a_filter, RE::VMTypeID a_typeID);
				bool Unregister(const void* a_object, RE::TESFormID a_formID, EventFilter a_filter, RE::VMTypeID a_typeID);
				void UnregisterAll(const void* a_object, RE::TESFormID a_formID, RE::VMTypeID a_typeID);
				void PersistAll(bool a_persist) const;

				/**
				 * The form ID a registration of a_form is grouped under: its own when it is a reference, else 0 (none).
				 */
				static RE::TESFormID ReferenceID(const RE::TESForm* a_form)
				{
					const auto reference = a_form->As<RE::TESObjectREFR>();
					return reference ? reference->GetFormID() : 0;
				}

				/**
				 * The form ID of the actor an effect is on, 0 when it isn't on an actor.
				 */
				static RE::TESFormID TargetID(RE::ActiveEffect* a_effect)
				{
					const auto target = a_effect->target;
					return target && target->MagicTargetIsActor() ? static_cast<RE::Actor*>(target)->GetFormID() : 0;
				}

				/**
				 * The form ID of the actor an alias holds, 0 when it holds none.
				 */
				static RE::TESFormID AliasActorID(const RE::BGSRefAlias* a_alias)
				{
					const auto actor = a_alias->GetActorReference();
					return actor ? actor->GetFormID() : 0;
				}

				std::map<RE::TESFormID, EventFilterHandleMap> _regs;
				std::string                                   _eventName;
				mutable Lock                                  _lock;
			};

			template <class, class... Args>
			class RegistrationMapUnique;

			template <class... Args>
				requires(RE::BSScript::detail::valid_parameter<Args> && ...)
			class RegistrationMapUnique<void, Args...> :
				public RegistrationMapUniqueBase
			{
			private:
				using super = RegistrationMapUniqueBase;

			public:
				RegistrationMapUnique() = delete;
				RegistrationMapUnique(const RegistrationMapUnique&) = default;
				RegistrationMapUnique(RegistrationMapUnique&&) = default;

				inline RegistrationMapUnique(const std::string_view& a_eventName) :
					super(a_eventName)
				{}

				~RegistrationMapUnique() = default;

				RegistrationMapUnique& operator=(const RegistrationMapUnique&) = default;
				RegistrationMapUnique& operator=(RegistrationMapUnique&&) = default;

				/**
				 * Sends the event now to the scripts registered for a_target whose filter a_callback passes, with these
				 * arguments. Game thread only.
				 */
				inline void SendEvent(const RE::TESObjectREFR* a_target, PassFilterFunc a_callback, Args... a_args)
				{
					const auto vm = GetVM();
					if (!vm || !a_target) {
						return;
					}
					typename super::Locker locker(this->_lock);
					const auto             it = this->_regs.find(a_target->GetFormID());
					if (it == this->_regs.end()) {
						return;
					}
					const RE::BSFixedString eventName(this->_eventName);
					const auto              packed = RE::BSScript::detail::PackVariables(a_args...);
					for (auto& [eventFilter, handles] : it->second) {
						if (a_callback(eventFilter.first, eventFilter.second)) {
							for (auto& handle : handles) {
								SendPackedEvent(*vm, handle, eventName, packed);
							}
						}
					}
				}

				/**
				 * Sends the event from F4SE's task queue, on the game thread. The map must outlive the task.
				 */
				inline void QueueEvent(RE::TESObjectREFR* a_target, PassFilterFunc a_callback, Args... a_args)
				{
					std::tuple args(VMArg(std::forward<Args>(a_args))...);
					if (const auto task = GetTaskInterface()) {
						task->AddTask([a_target, a_callback, args, this]() mutable {
							SendEvent_Tuple(a_target, a_callback, std::move(args), index_sequence_for_tuple<decltype(args)>{});
						});
					}
				}

			private:
				template <class Tuple, std::size_t... I>
				inline void SendEvent_Tuple(RE::TESObjectREFR* a_target, PassFilterFunc a_callback, Tuple&& a_tuple, std::index_sequence<I...>)
				{
					SendEvent(a_target, a_callback, std::get<I>(std::forward<Tuple>(a_tuple)).Unpack()...);
				}
			};

			template <>
			class RegistrationMapUnique<void> :
				public RegistrationMapUniqueBase
			{
			private:
				using super = RegistrationMapUniqueBase;

			public:
				RegistrationMapUnique() = delete;
				RegistrationMapUnique(const RegistrationMapUnique&) = default;
				RegistrationMapUnique(RegistrationMapUnique&&) = default;

				inline RegistrationMapUnique(const std::string_view& a_eventName) :
					super(a_eventName)
				{}

				~RegistrationMapUnique() = default;

				RegistrationMapUnique& operator=(const RegistrationMapUnique&) = default;
				RegistrationMapUnique& operator=(RegistrationMapUnique&&) = default;

				/**
				 * Sends the event now, without arguments, to the scripts registered for a_target whose filter
				 * a_callback passes. Game thread only.
				 */
				inline void SendEvent(const RE::TESObjectREFR* a_target, PassFilterFunc a_callback)
				{
					const auto vm = GetVM();
					if (!vm || !a_target) {
						return;
					}
					typename super::Locker locker(this->_lock);
					const auto             it = this->_regs.find(a_target->GetFormID());
					if (it == this->_regs.end()) {
						return;
					}
					const RE::BSFixedString                        eventName(this->_eventName);
					const RE::BSScrapArray<RE::BSScript::Variable> none;
					for (auto& [eventFilter, handles] : it->second) {
						if (a_callback(eventFilter.first, eventFilter.second)) {
							for (auto& handle : handles) {
								SendPackedEvent(*vm, handle, eventName, none);
							}
						}
					}
				}

				/**
				 * Sends the event from F4SE's task queue, on the game thread. The map must outlive the task.
				 */
				inline void QueueEvent(RE::TESObjectREFR* a_target, PassFilterFunc a_callback)
				{
					if (const auto task = GetTaskInterface()) {
						task->AddTask([a_target, a_callback, this]() { SendEvent(a_target, a_callback); });
					}
				}
			};
		};

		template <class Filter>
		EventFilterUnique<Filter>::RegistrationMapUniqueBase::RegistrationMapUniqueBase(const std::string_view& a_eventName) :
			_regs(),
			_eventName(a_eventName),
			_lock()
		{}

		template <class Filter>
		EventFilterUnique<Filter>::RegistrationMapUniqueBase::RegistrationMapUniqueBase(const RegistrationMapUniqueBase& a_rhs) :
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
		EventFilterUnique<Filter>::RegistrationMapUniqueBase::RegistrationMapUniqueBase(RegistrationMapUniqueBase&& a_rhs) noexcept :
			_regs(),
			_eventName(a_rhs._eventName),
			_lock()
		{
			Locker locker(a_rhs._lock);
			_regs = std::move(a_rhs._regs);
			a_rhs._regs.clear();
		}

		template <class Filter>
		EventFilterUnique<Filter>::RegistrationMapUniqueBase::~RegistrationMapUniqueBase()
		{
			PersistAll(false);
		}

		template <class Filter>
		auto EventFilterUnique<Filter>::RegistrationMapUniqueBase::operator=(const RegistrationMapUniqueBase& a_rhs) -> RegistrationMapUniqueBase&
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
		auto EventFilterUnique<Filter>::RegistrationMapUniqueBase::operator=(RegistrationMapUniqueBase&& a_rhs) noexcept -> RegistrationMapUniqueBase&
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
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Register(RE::TESForm* a_form, const Filter& a_filter, bool a_matchFilter)
		{
			assert(a_form);
			const auto formID = ReferenceID(a_form);
			return formID != 0 && Register(a_form, formID, { a_filter, a_matchFilter }, static_cast<RE::VMTypeID>(a_form->GetFormType()));
		}

		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Register(RE::ActiveEffect* a_activeEffect, const Filter& a_filter, bool a_matchFilter)
		{
			assert(a_activeEffect);
			const auto formID = TargetID(a_activeEffect);
			return formID != 0 && Register(a_activeEffect, formID, { a_filter, a_matchFilter }, RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
		}

		/**
		 * Registers the alias's script under the actor it holds, for a_filter: false when it holds no actor.
		 */
		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Register(RE::BGSRefAlias* a_alias, const Filter& a_filter, bool a_matchFilter)
		{
			assert(a_alias);
			const auto formID = AliasActorID(a_alias);
			return formID != 0 && Register(a_alias, formID, { a_filter, a_matchFilter }, RE::BGSRefAlias::TYPE_ID);
		}

		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Unregister(RE::TESForm* a_form, const Filter& a_filter, bool a_matchFilter)
		{
			assert(a_form);
			const auto formID = ReferenceID(a_form);
			return formID != 0 && Unregister(a_form, formID, { a_filter, a_matchFilter }, static_cast<RE::VMTypeID>(a_form->GetFormType()));
		}

		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Unregister(RE::ActiveEffect* a_activeEffect, const Filter& a_filter, bool a_matchFilter)
		{
			assert(a_activeEffect);
			const auto formID = TargetID(a_activeEffect);
			return formID != 0 && Unregister(a_activeEffect, formID, { a_filter, a_matchFilter }, RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
		}

		/**
		 * Unregisters the alias's script for a_filter from the actor it holds now: false when it holds no actor.
		 */
		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Unregister(RE::BGSRefAlias* a_alias, const Filter& a_filter, bool a_matchFilter)
		{
			assert(a_alias);
			const auto formID = AliasActorID(a_alias);
			return formID != 0 && Unregister(a_alias, formID, { a_filter, a_matchFilter }, RE::BGSRefAlias::TYPE_ID);
		}

		template <class Filter>
		void EventFilterUnique<Filter>::RegistrationMapUniqueBase::UnregisterAll(const RE::TESForm* a_form)
		{
			assert(a_form);
			if (const auto formID = ReferenceID(a_form); formID != 0) {
				UnregisterAll(a_form, formID, static_cast<RE::VMTypeID>(a_form->GetFormType()));
			}
		}

		template <class Filter>
		void EventFilterUnique<Filter>::RegistrationMapUniqueBase::UnregisterAll(RE::ActiveEffect* a_activeEffect)
		{
			assert(a_activeEffect);
			if (const auto formID = TargetID(a_activeEffect); formID != 0) {
				UnregisterAll(a_activeEffect, formID, RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
			}
		}

		/**
		 * Unregisters the alias's script for every filter, from the actor it holds now.
		 */
		template <class Filter>
		void EventFilterUnique<Filter>::RegistrationMapUniqueBase::UnregisterAll(RE::BGSRefAlias* a_alias)
		{
			assert(a_alias);
			if (const auto formID = AliasActorID(a_alias); formID != 0) {
				UnregisterAll(a_alias, formID, RE::BGSRefAlias::TYPE_ID);
			}
		}

		/**
		 * Removes one handle from every reference and filter it is registered under.
		 */
		template <class Filter>
		void EventFilterUnique<Filter>::RegistrationMapUniqueBase::UnregisterAll(RE::VMHandle a_handle)
		{
			const auto vm = GetVM();
			if (!vm) {
				log::error("failed to get the VM"sv);
				return;
			}

			Locker locker(_lock);
			for (auto& [formID, filters] : _regs) {
				for (auto& [filter, handles] : filters) {
					if (handles.erase(a_handle) != 0) {
						vm->GetObjectHandlePolicy().ReleaseHandle(a_handle);
					}
				}
			}
		}

		/**
		 * Removes every registration for the reference of a_uniqueID.
		 */
		template <class Filter>
		void EventFilterUnique<Filter>::RegistrationMapUniqueBase::UnregisterAll(RE::TESFormID a_uniqueID)
		{
			const auto vm = GetVM();
			if (!vm) {
				log::error("failed to get the VM"sv);
				return;
			}

			Locker     locker(_lock);
			const auto it = _regs.find(a_uniqueID);
			if (it == _regs.end()) {
				return;
			}
			for (const auto& [filter, handles] : it->second) {
				for (const auto handle : handles) {
					vm->GetObjectHandlePolicy().ReleaseHandle(handle);
				}
			}
			_regs.erase(it);
		}

		template <class Filter>
		void EventFilterUnique<Filter>::RegistrationMapUniqueBase::Clear()
		{
			Locker locker(_lock);
			PersistAll(false);
			_regs.clear();
		}

		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Save(const SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version)
		{
			assert(a_intfc);
			if (!a_intfc->OpenRecord(a_type, a_version)) {
				log::error("failed to open record"sv);
				return false;
			}
			return Save(a_intfc);
		}

		/**
		 * Writes the reference count, then per reference its form ID and filter count, and per filter the filter (its
		 * own Save), the match flag, the handle count and the handles: libxse's record.
		 */
		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Save(const SerializationInterface* a_intfc)
		{
			assert(a_intfc);
			Locker            locker(_lock);
			const std::size_t numRegs = _regs.size();
			if (!a_intfc->WriteRecordData(numRegs)) {
				log::error("failed to save the reference count ({})"sv, numRegs);
				return false;
			}
			for (const auto& [formID, filters] : _regs) {
				const std::size_t numFilters = filters.size();
				if (!a_intfc->WriteRecordData(formID) || !a_intfc->WriteRecordData(numFilters)) {
					log::error("failed to save the registrations of {:08X}"sv, formID);
					return false;
				}
				for (const auto& [key, handles] : filters) {
					const std::size_t numHandles = handles.size();
					if (!key.first.Save(a_intfc) || !a_intfc->WriteRecordData(key.second) || !a_intfc->WriteRecordData(numHandles)) {
						log::error("failed to save a filter of {:08X}"sv, formID);
						return false;
					}
					for (const auto handle : handles) {
						if (!a_intfc->WriteRecordData(handle)) {
							log::error("failed to save handle ({})"sv, handle);
							return false;
						}
					}
				}
			}
			return true;
		}

		/**
		 * Reads what Save wrote, keeping what F4SE maps to this session. Like RegistrationSetBase::Load, it leaves the
		 * VM's persist counts to the save.
		 */
		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Load(const SerializationInterface* a_intfc)
		{
			assert(a_intfc);
			std::size_t numRegs = 0;
			a_intfc->ReadRecordData(numRegs);

			Locker locker(_lock);
			_regs.clear();
			RE::TESFormID formID = 0;
			std::size_t   numFilters = 0;
			std::size_t   numHandles = 0;
			RE::VMHandle  handle = 0;
			for (std::size_t i = 0; i < numRegs; ++i) {
				a_intfc->ReadRecordData(formID);
				const auto resolvedFormID = a_intfc->ResolveFormID(formID);
				a_intfc->ReadRecordData(numFilters);
				for (std::size_t j = 0; j < numFilters; ++j) {
					Filter     filter{};
					bool       match = false;
					const bool loaded = filter.Load(a_intfc);
					a_intfc->ReadRecordData(match);
					a_intfc->ReadRecordData(numHandles);
					for (std::size_t k = 0; k < numHandles; ++k) {
						a_intfc->ReadRecordData(handle);
						if (const auto resolved = a_intfc->ResolveHandle(handle); resolved && resolvedFormID && loaded) {
							_regs[*resolvedFormID][{ filter, match }].insert(*resolved);
						}
					}
				}
			}
			return true;
		}

		template <class Filter>
		void EventFilterUnique<Filter>::RegistrationMapUniqueBase::Revert(const SerializationInterface*)
		{
			Clear();
		}

		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Register(const void* a_object, RE::TESFormID a_formID, EventFilter a_filter, RE::VMTypeID a_typeID)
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
				added = _regs[a_formID][std::move(a_filter)].insert(handle).second;
			}
			if (added) {
				policy.PersistHandle(handle);
			}
			return added;
		}

		template <class Filter>
		bool EventFilterUnique<Filter>::RegistrationMapUniqueBase::Unregister(const void* a_object, RE::TESFormID a_formID, EventFilter a_filter, RE::VMTypeID a_typeID)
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
			const auto formIt = _regs.find(a_formID);
			if (formIt == _regs.end()) {
				return false;
			}
			const auto keyIt = formIt->second.find(a_filter);
			if (keyIt == formIt->second.end() || keyIt->second.erase(handle) == 0) {
				return false;
			}
			policy.ReleaseHandle(handle);
			return true;
		}

		/**
		 * Removes the object's handle from every filter of the reference of a_formID.
		 */
		template <class Filter>
		void EventFilterUnique<Filter>::RegistrationMapUniqueBase::UnregisterAll(const void* a_object, RE::TESFormID a_formID, RE::VMTypeID a_typeID)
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

			Locker     locker(_lock);
			const auto it = _regs.find(a_formID);
			if (it == _regs.end()) {
				return;
			}
			for (auto& [filter, handles] : it->second) {
				if (handles.erase(handle) != 0) {
					policy.ReleaseHandle(handle);
				}
			}
		}

		template <class Filter>
		void EventFilterUnique<Filter>::RegistrationMapUniqueBase::PersistAll(bool a_persist) const
		{
			if (const auto vm = GetVM()) {
				auto& policy = vm->GetObjectHandlePolicy();
				for (const auto& [formID, filters] : _regs) {
					for (const auto& [filter, handles] : filters) {
						for (const auto handle : handles) {
							a_persist ? policy.PersistHandle(handle) : policy.ReleaseHandle(handle);
						}
					}
				}
			}
		}
	}

	template <class Filter, class... Args>
	using RegistrationMapUnique = typename Impl::EventFilterUnique<Filter>::template RegistrationMapUnique<void, Args...>;
}
