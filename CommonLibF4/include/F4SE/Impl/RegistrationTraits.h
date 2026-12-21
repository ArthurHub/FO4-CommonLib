#pragma once

#include "RE/Bethesda/ActiveEffect.h"
#include "RE/Bethesda/BGSBaseAliases.h"
#include "RE/Bethesda/BSScript/ENUM_TYPE_ID.h"
#include "RE/Bethesda/BSScriptUtil.h"
#include "RE/Bethesda/GameScript.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiSmartPointer.h"

#include "F4SE/Logger.h"

namespace F4SE
{
	namespace Impl
	{
		template <class T>
		using is_object_pointer = std::is_convertible<std::decay_t<T>, RE::TESObjectREFR*>;

		template <class T>
		inline constexpr bool is_object_pointer_v = is_object_pointer<T>::value;

		template <class T>
		using is_not_object_pointer = std::negation<is_object_pointer<T>>;

		template <class T>
		inline constexpr bool is_not_object_pointer_v = is_not_object_pointer<T>::value;

		template <class T>
		using is_form_pointer = std::is_convertible<std::decay_t<T>, RE::TESForm*>;

		template <class T>
		inline constexpr bool is_form_pointer_v = is_form_pointer<T>::value;

		template <class T>
		using is_not_form_pointer = std::negation<is_form_pointer<T>>;

		template <class T>
		inline constexpr bool is_not_form_pointer_v = is_not_form_pointer<T>::value;

		template <class T>
		struct index_sequence_for_tuple :
			std::make_index_sequence<std::tuple_size_v<std::decay_t<T>>>
		{};

		/**
		 * An event argument kept for a queued event (QueueEvent): a value as it is. A form or a reference has its own
		 * specialisations below, which keep what stays valid until the task runs.
		 */
		template <class T, class = void>
		class VMArg
		{
		public:
			using value_type = std::decay_t<T>;

			VMArg() :
				_arg{}
			{}

			template <class U, std::enable_if_t<std::is_same_v<std::decay_t<U>, value_type>, int> = 0>
			VMArg(U&& a_arg) :
				_arg{ std::forward<U>(a_arg) }
			{}

			template <class U, std::enable_if_t<std::is_same_v<std::decay_t<U>, value_type>, int> = 0>
			void Pack(U&& a_arg)
			{
				_arg = std::forward<U>(a_arg);
			}

			value_type Unpack() { return value_type{ std::move(_arg) }; }

		private:
			value_type _arg;
		};

		/**
		 * A form that isn't a reference, kept by form ID: Unpack looks it up again, null when it is gone by then.
		 */
		template <class T>
		class VMArg<T, std::enable_if_t<std::conjunction_v<is_form_pointer<T>, is_not_object_pointer<T>>>>
		{
		public:
			using value_type = std::decay_t<T>;

			VMArg() = default;

			template <class U, std::enable_if_t<std::is_same_v<std::decay_t<U>, value_type>, int> = 0>
			VMArg(U&& a_arg)
			{
				Pack(std::forward<U>(a_arg));
			}

			template <class U, std::enable_if_t<std::is_same_v<std::decay_t<U>, value_type>, int> = 0>
			void Pack(U&& a_arg)
			{
				_formID = a_arg ? a_arg->GetFormID() : 0;
			}

			value_type Unpack() { return static_cast<value_type>(RE::TESForm::GetFormByID(_formID)); }

		private:
			RE::TESFormID _formID{ 0 };
		};

		/**
		 * A reference, held by a counted pointer so it stays alive until the queued event is sent.
		 */
		template <class T>
		class VMArg<T, std::enable_if_t<is_object_pointer_v<T>>>
		{
		public:
			using value_type = std::decay_t<T>;

			VMArg() = default;

			template <class U, std::enable_if_t<std::is_same_v<std::decay_t<U>, value_type>, int> = 0>
			VMArg(U&& a_arg)
			{
				Pack(std::forward<U>(a_arg));
			}

			template <class U, std::enable_if_t<std::is_same_v<std::decay_t<U>, value_type>, int> = 0>
			void Pack(U&& a_arg)
			{
				_object.reset(a_arg);
			}

			value_type Unpack() { return _object.get(); }

		private:
			RE::NiPointer<std::remove_cv_t<std::remove_pointer_t<value_type>>> _object;
		};

		template <class T>
		VMArg(T&&) -> VMArg<T>;

		/**
		 * The game's script VM, null before it exists.
		 */
		[[nodiscard]] inline RE::BSTSmartPointer<RE::BSScript::IVirtualMachine> GetVM()
		{
			const auto game = RE::GameVM::GetSingleton();
			return game ? game->GetVM() : nullptr;
		}

		/**
		 * The VM type of an alias, from its QType() ("Ref", "Loc", "RefColl" as the game names them): what the VM takes
		 * with the alias to make its handle.
		 */
		[[nodiscard]] inline RE::VMTypeID GetAliasVMTypeID(const RE::BGSBaseAlias& a_alias)
		{
			using RE::BSScript::ENUM_TYPE_ID;
			const std::string_view type = a_alias.QType().c_str();
			if (type == "Ref"sv) {
				return ENUM_TYPE_ID::kReferenceAlias;
			} else if (type == "Loc"sv) {
				return ENUM_TYPE_ID::kLocationAlias;
			} else if (type == "RefColl"sv) {
				return ENUM_TYPE_ID::kRefCollectionAlias;
			}
			return ENUM_TYPE_ID::kAlias;
		}

		/**
		 * Sends a Papyrus event to the script objects bound to a_handle, with the arguments packed (PackVariables): the
		 * common end of every registration's SendEvent.
		 */
		inline void SendPackedEvent(RE::BSScript::IVirtualMachine& a_vm, RE::VMHandle a_handle, const RE::BSFixedString& a_eventName, const RE::BSScrapArray<RE::BSScript::Variable>& a_args)
		{
			a_vm.SendEventPacked(a_handle, a_eventName, a_args, nullptr);
		}
	}
}
