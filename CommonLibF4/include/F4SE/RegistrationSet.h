#pragma once

#include "F4SE/API.h"
#include "F4SE/Impl/RegistrationTraits.h"
#include "F4SE/Interfaces.h"

namespace F4SE
{
	namespace Impl
	{
		/**
		 * The scripts registered for one Papyrus event, by VM handle, without the arguments: RegistrationSet<Args...> adds
		 * them. A registered handle is persisted in the VM, so its object stays loaded until it is unregistered.
		 */
		class RegistrationSetBase
		{
		public:
			RegistrationSetBase() = delete;
			RegistrationSetBase(const std::string_view& a_eventName);
			RegistrationSetBase(const RegistrationSetBase& a_rhs);
			RegistrationSetBase(RegistrationSetBase&& a_rhs);
			~RegistrationSetBase();

			RegistrationSetBase& operator=(const RegistrationSetBase& a_rhs);
			RegistrationSetBase& operator=(RegistrationSetBase&& a_rhs);

			bool Register(const RE::TESForm* a_form);
			bool Register(const RE::BGSBaseAlias* a_alias);
			bool Register(const RE::ActiveEffect* a_effect);
			bool Unregister(const RE::TESForm* a_form);
			bool Unregister(const RE::BGSBaseAlias* a_alias);
			bool Unregister(const RE::ActiveEffect* a_effect);
			bool Unregister(RE::VMHandle a_handle);
			void Clear();
			bool Save(const SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version);
			bool Save(const SerializationInterface* a_intfc);
			bool Load(const SerializationInterface* a_intfc);
			void Revert(const SerializationInterface*);

		protected:
			using Lock = std::recursive_mutex;
			using Locker = std::lock_guard<Lock>;

			bool Register(const void* a_object, RE::VMTypeID a_typeID);
			bool Unregister(const void* a_object, RE::VMTypeID a_typeID);

			std::set<RE::VMHandle> _handles;
			std::string            _eventName;
			mutable Lock           _lock;
		};

		template <class, class... Args>
		class RegistrationSet;

		template <class... Args>
			requires(RE::BSScript::detail::valid_parameter<Args> && ...)
		class RegistrationSet<void, Args...> :
			public RegistrationSetBase
		{
		private:
			using super = RegistrationSetBase;

		public:
			RegistrationSet() = delete;
			RegistrationSet(const RegistrationSet&) = default;
			RegistrationSet(RegistrationSet&&) = default;

			inline RegistrationSet(const std::string_view& a_eventName) :
				super(a_eventName)
			{}

			~RegistrationSet() = default;

			RegistrationSet& operator=(const RegistrationSet&) = default;
			RegistrationSet& operator=(RegistrationSet&&) = default;

			/**
			 * Sends the event now to every registered script, with these arguments. Game thread only.
			 */
			inline void SendEvent(Args... a_args)
			{
				const auto vm = GetVM();
				if (!vm) {
					return;
				}
				const RE::BSFixedString eventName(this->_eventName);
				const auto              packed = RE::BSScript::detail::PackVariables(a_args...);
				Locker                  locker(this->_lock);
				for (auto& handle : this->_handles) {
					SendPackedEvent(*vm, handle, eventName, packed);
				}
			}

			/**
			 * Sends the event from F4SE's task queue, on the game thread: from any thread. The set must outlive the task.
			 */
			inline void QueueEvent(Args... a_args)
			{
				std::tuple args(VMArg(std::forward<Args>(a_args))...);
				if (const auto task = GetTaskInterface()) {
					task->AddTask([args, this]() mutable {
						SendEvent_Tuple(std::move(args), index_sequence_for_tuple<decltype(args)>{});
					});
				}
			}

		private:
			template <class Tuple, std::size_t... I>
			inline void SendEvent_Tuple(Tuple&& a_tuple, std::index_sequence<I...>)
			{
				SendEvent(std::get<I>(std::forward<Tuple>(a_tuple)).Unpack()...);
			}
		};

		template <>
		class RegistrationSet<void> :
			public RegistrationSetBase
		{
		private:
			using super = RegistrationSetBase;

		public:
			RegistrationSet() = delete;
			RegistrationSet(const RegistrationSet&) = default;
			RegistrationSet(RegistrationSet&&) = default;

			inline RegistrationSet(const std::string_view& a_eventName) :
				super(a_eventName)
			{}

			~RegistrationSet() = default;

			RegistrationSet& operator=(const RegistrationSet&) = default;
			RegistrationSet& operator=(RegistrationSet&&) = default;

			/**
			 * Sends the event now, without arguments, to every registered script. Game thread only.
			 */
			inline void SendEvent()
			{
				const auto vm = GetVM();
				if (!vm) {
					return;
				}
				const RE::BSFixedString                        eventName(this->_eventName);
				const RE::BSScrapArray<RE::BSScript::Variable> none;
				Locker                                         locker(this->_lock);
				for (auto& handle : this->_handles) {
					SendPackedEvent(*vm, handle, eventName, none);
				}
			}

			/**
			 * Sends the event from F4SE's task queue, on the game thread. The set must outlive the task.
			 */
			inline void QueueEvent()
			{
				if (const auto task = GetTaskInterface()) {
					task->AddTask([this]() { SendEvent(); });
				}
			}
		};
	}

	template <class... Args>
	using RegistrationSet = Impl::RegistrationSet<void, Args...>;
}
