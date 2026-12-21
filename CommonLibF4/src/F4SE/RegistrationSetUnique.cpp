#include "F4SE/RegistrationSetUnique.h"

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/FormUtil.h"

namespace F4SE
{
	namespace Impl
	{
		namespace
		{
			void PersistAll(const std::map<RE::TESFormID, std::set<RE::VMHandle>>& a_regs, bool a_persist)
			{
				if (const auto vm = GetVM()) {
					auto& policy = vm->GetObjectHandlePolicy();
					for (const auto& [formID, handles] : a_regs) {
						for (const auto handle : handles) {
							a_persist ? policy.PersistHandle(handle) : policy.ReleaseHandle(handle);
						}
					}
				}
			}

			/**
			 * The form ID a registration of a_form is grouped under: its own when it is a reference, else 0 (none).
			 */
			RE::TESFormID ReferenceID(RE::TESForm* a_form)
			{
				const auto reference = a_form->As<RE::TESObjectREFR>();
				return reference ? reference->GetFormID() : 0;
			}

			/**
			 * The form ID of the actor an effect is on, 0 when it isn't on an actor.
			 */
			RE::TESFormID TargetID(RE::ActiveEffect* a_effect)
			{
				const auto target = a_effect->target;
				return target && target->MagicTargetIsActor() ? static_cast<RE::Actor*>(target)->GetFormID() : 0;
			}

			/**
			 * The form ID of the actor an alias holds, 0 when it holds none.
			 */
			RE::TESFormID AliasActorID(const RE::BGSRefAlias* a_alias)
			{
				const auto actor = a_alias->GetActorReference();
				return actor ? actor->GetFormID() : 0;
			}
		}

		RegistrationSetUniqueBase::RegistrationSetUniqueBase(const std::string_view& a_eventName) :
			_regs(),
			_eventName(a_eventName),
			_lock()
		{}

		RegistrationSetUniqueBase::RegistrationSetUniqueBase(const RegistrationSetUniqueBase& a_rhs) :
			_regs(),
			_eventName(a_rhs._eventName),
			_lock()
		{
			{
				Locker locker(a_rhs._lock);
				_regs = a_rhs._regs;
			}
			PersistAll(_regs, true);
		}

		RegistrationSetUniqueBase::RegistrationSetUniqueBase(RegistrationSetUniqueBase&& a_rhs) :
			_regs(),
			_eventName(a_rhs._eventName),
			_lock()
		{
			Locker locker(a_rhs._lock);
			_regs = std::move(a_rhs._regs);
			a_rhs._regs.clear();
		}

		RegistrationSetUniqueBase::~RegistrationSetUniqueBase()
		{
			PersistAll(_regs, false);
		}

		RegistrationSetUniqueBase& RegistrationSetUniqueBase::operator=(const RegistrationSetUniqueBase& a_rhs)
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
			PersistAll(_regs, true);
			return *this;
		}

		RegistrationSetUniqueBase& RegistrationSetUniqueBase::operator=(RegistrationSetUniqueBase&& a_rhs)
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

		bool RegistrationSetUniqueBase::Register(RE::TESForm* a_form)
		{
			assert(a_form);
			const auto formID = ReferenceID(a_form);
			return formID != 0 && Register(a_form, formID, static_cast<RE::VMTypeID>(a_form->GetFormType()));
		}

		bool RegistrationSetUniqueBase::Register(RE::ActiveEffect* a_activeEffect)
		{
			assert(a_activeEffect);
			const auto formID = TargetID(a_activeEffect);
			return formID != 0 && Register(a_activeEffect, formID, RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
		}

		/**
		 * Registers the alias's script under the actor it holds: false when it holds no actor.
		 */
		bool RegistrationSetUniqueBase::Register(RE::BGSRefAlias* a_alias)
		{
			assert(a_alias);
			const auto formID = AliasActorID(a_alias);
			return formID != 0 && Register(a_alias, formID, RE::BGSRefAlias::TYPE_ID);
		}

		bool RegistrationSetUniqueBase::Unregister(RE::TESForm* a_form)
		{
			assert(a_form);
			const auto formID = ReferenceID(a_form);
			return formID != 0 && Unregister(a_form, formID, static_cast<RE::VMTypeID>(a_form->GetFormType()));
		}

		bool RegistrationSetUniqueBase::Unregister(RE::ActiveEffect* a_activeEffect)
		{
			assert(a_activeEffect);
			const auto formID = TargetID(a_activeEffect);
			return formID != 0 && Unregister(a_activeEffect, formID, RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
		}

		/**
		 * Unregisters the alias's script from the actor it holds now: false when it holds no actor.
		 */
		bool RegistrationSetUniqueBase::Unregister(RE::BGSRefAlias* a_alias)
		{
			assert(a_alias);
			const auto formID = AliasActorID(a_alias);
			return formID != 0 && Unregister(a_alias, formID, RE::BGSRefAlias::TYPE_ID);
		}

		/**
		 * Removes one handle from whichever reference's group holds it.
		 */
		bool RegistrationSetUniqueBase::Unregister(RE::VMHandle a_handle)
		{
			const auto vm = GetVM();
			if (!vm) {
				log::error("failed to get the VM"sv);
				return false;
			}

			Locker locker(_lock);
			for (auto& [formID, handles] : _regs) {
				if (handles.erase(a_handle) != 0) {
					vm->GetObjectHandlePolicy().ReleaseHandle(a_handle);
					return true;
				}
			}
			return false;
		}

		/**
		 * Removes every registration for the reference of a_uniqueID.
		 */
		bool RegistrationSetUniqueBase::Unregister(RE::TESFormID a_uniqueID)
		{
			const auto vm = GetVM();
			if (!vm) {
				log::error("failed to get the VM"sv);
				return false;
			}

			Locker     locker(_lock);
			const auto it = _regs.find(a_uniqueID);
			if (it == _regs.end()) {
				return false;
			}
			for (const auto handle : it->second) {
				vm->GetObjectHandlePolicy().ReleaseHandle(handle);
			}
			_regs.erase(it);
			return true;
		}

		void RegistrationSetUniqueBase::Clear()
		{
			Locker locker(_lock);
			PersistAll(_regs, false);
			_regs.clear();
		}

		bool RegistrationSetUniqueBase::Save(const SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version)
		{
			assert(a_intfc);
			if (!a_intfc->OpenRecord(a_type, a_version)) {
				log::error("failed to open record"sv);
				return false;
			}
			return Save(a_intfc);
		}

		/**
		 * Writes the reference count, then per reference its form ID, handle count and handles: libxse's record.
		 */
		bool RegistrationSetUniqueBase::Save(const SerializationInterface* a_intfc)
		{
			assert(a_intfc);
			Locker            locker(_lock);
			const std::size_t numUnique = _regs.size();
			if (!a_intfc->WriteRecordData(numUnique)) {
				log::error("failed to save the reference count ({})"sv, numUnique);
				return false;
			}
			for (const auto& [formID, handles] : _regs) {
				const std::size_t numHandles = handles.size();
				if (!a_intfc->WriteRecordData(formID) || !a_intfc->WriteRecordData(numHandles)) {
					log::error("failed to save the registrations of {:08X}"sv, formID);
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
		 * Reads what Save wrote, keeping what F4SE maps to this session: a reference whose plugin is gone drops its group.
		 * Like RegistrationSetBase::Load, it leaves the VM's persist counts to the save.
		 */
		bool RegistrationSetUniqueBase::Load(const SerializationInterface* a_intfc)
		{
			assert(a_intfc);
			std::size_t numUnique = 0;
			a_intfc->ReadRecordData(numUnique);

			Locker locker(_lock);
			_regs.clear();
			RE::TESFormID formID = 0;
			std::size_t   numHandles = 0;
			RE::VMHandle  handle = 0;
			for (std::size_t i = 0; i < numUnique; ++i) {
				a_intfc->ReadRecordData(formID);
				const auto resolvedFormID = a_intfc->ResolveFormID(formID);
				a_intfc->ReadRecordData(numHandles);
				for (std::size_t j = 0; j < numHandles; ++j) {
					a_intfc->ReadRecordData(handle);
					if (const auto resolved = a_intfc->ResolveHandle(handle); resolved && resolvedFormID) {
						_regs[*resolvedFormID].insert(*resolved);
					}
				}
			}
			return true;
		}

		void RegistrationSetUniqueBase::Revert(const SerializationInterface*)
		{
			Clear();
		}

		bool RegistrationSetUniqueBase::Register(const void* a_object, RE::TESFormID a_formID, RE::VMTypeID a_typeID)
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
				added = _regs[a_formID].insert(handle).second;
			}
			if (added) {
				policy.PersistHandle(handle);
			}
			return added;
		}

		bool RegistrationSetUniqueBase::Unregister(const void* a_object, RE::TESFormID a_formID, RE::VMTypeID a_typeID)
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
			const auto it = _regs.find(a_formID);
			if (it == _regs.end() || it->second.erase(handle) == 0) {
				return false;
			}
			policy.ReleaseHandle(handle);
			return true;
		}
	}
}
