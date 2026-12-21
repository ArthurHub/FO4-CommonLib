#include "F4SE/RegistrationSet.h"

namespace F4SE
{
	namespace Impl
	{
		namespace
		{
			/**
			 * Persists or releases each handle in the VM: a set holds one persist count per handle it keeps.
			 */
			template <class Handles>
			void ForEachHandle(const Handles& a_handles, bool a_persist)
			{
				if (const auto vm = GetVM()) {
					auto& policy = vm->GetObjectHandlePolicy();
					for (const auto handle : a_handles) {
						a_persist ? policy.PersistHandle(handle) : policy.ReleaseHandle(handle);
					}
				}
			}
		}

		RegistrationSetBase::RegistrationSetBase(const std::string_view& a_eventName) :
			_handles(),
			_eventName(a_eventName),
			_lock()
		{}

		RegistrationSetBase::RegistrationSetBase(const RegistrationSetBase& a_rhs) :
			_handles(),
			_eventName(a_rhs._eventName),
			_lock()
		{
			{
				Locker locker(a_rhs._lock);
				_handles = a_rhs._handles;
			}
			ForEachHandle(_handles, true);
		}

		RegistrationSetBase::RegistrationSetBase(RegistrationSetBase&& a_rhs) :
			_handles(),
			_eventName(a_rhs._eventName),
			_lock()
		{
			Locker locker(a_rhs._lock);
			_handles = std::move(a_rhs._handles);
			a_rhs._handles.clear();
		}

		RegistrationSetBase::~RegistrationSetBase()
		{
			ForEachHandle(_handles, false);
		}

		RegistrationSetBase& RegistrationSetBase::operator=(const RegistrationSetBase& a_rhs)
		{
			if (this == &a_rhs) {
				return *this;
			}

			Locker locker(_lock);
			Clear();
			{
				Locker rhsLocker(a_rhs._lock);
				_handles = a_rhs._handles;
				_eventName = a_rhs._eventName;
			}
			ForEachHandle(_handles, true);
			return *this;
		}

		RegistrationSetBase& RegistrationSetBase::operator=(RegistrationSetBase&& a_rhs)
		{
			if (this == &a_rhs) {
				return *this;
			}

			Locker locker(_lock);
			Locker rhsLocker(a_rhs._lock);
			Clear();
			_eventName = a_rhs._eventName;
			_handles = std::move(a_rhs._handles);
			a_rhs._handles.clear();
			return *this;
		}

		bool RegistrationSetBase::Register(const RE::TESForm* a_form)
		{
			assert(a_form);
			return Register(a_form, static_cast<RE::VMTypeID>(a_form->GetFormType()));
		}

		bool RegistrationSetBase::Register(const RE::BGSBaseAlias* a_alias)
		{
			assert(a_alias);
			return Register(a_alias, GetAliasVMTypeID(*a_alias));
		}

		bool RegistrationSetBase::Register(const RE::ActiveEffect* a_effect)
		{
			assert(a_effect);
			return Register(a_effect, RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
		}

		bool RegistrationSetBase::Unregister(const RE::TESForm* a_form)
		{
			assert(a_form);
			return Unregister(a_form, static_cast<RE::VMTypeID>(a_form->GetFormType()));
		}

		bool RegistrationSetBase::Unregister(const RE::BGSBaseAlias* a_alias)
		{
			assert(a_alias);
			return Unregister(a_alias, GetAliasVMTypeID(*a_alias));
		}

		bool RegistrationSetBase::Unregister(const RE::ActiveEffect* a_effect)
		{
			assert(a_effect);
			return Unregister(a_effect, RE::BSScript::ENUM_TYPE_ID::kActiveMagicEffect);
		}

		bool RegistrationSetBase::Unregister(RE::VMHandle a_handle)
		{
			const auto vm = GetVM();
			if (!vm) {
				log::error("failed to get the VM"sv);
				return false;
			}

			Locker     locker(_lock);
			const auto it = _handles.find(a_handle);
			if (it == _handles.end()) {
				return false;
			}
			vm->GetObjectHandlePolicy().ReleaseHandle(*it);
			_handles.erase(it);
			return true;
		}

		void RegistrationSetBase::Clear()
		{
			Locker locker(_lock);
			ForEachHandle(_handles, false);
			_handles.clear();
		}

		bool RegistrationSetBase::Save(const SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version)
		{
			assert(a_intfc);
			if (!a_intfc->OpenRecord(a_type, a_version)) {
				log::error("failed to open record"sv);
				return false;
			}
			return Save(a_intfc);
		}

		/**
		 * Writes the handle count, then each handle: the same record as libxse's, so a cosave reads with either.
		 */
		bool RegistrationSetBase::Save(const SerializationInterface* a_intfc)
		{
			assert(a_intfc);
			Locker            locker(_lock);
			const std::size_t numRegs = _handles.size();
			if (!a_intfc->WriteRecordData(numRegs)) {
				log::error("failed to save the registration count ({})"sv, numRegs);
				return false;
			}
			for (const auto handle : _handles) {
				if (!a_intfc->WriteRecordData(handle)) {
					log::error("failed to save handle ({})"sv, handle);
					return false;
				}
			}
			return true;
		}

		/**
		 * Reads what Save wrote, keeping the handles F4SE can map to this session's. It doesn't persist them again: the
		 * save restores the VM's persist counts itself, and Revert, which F4SE calls before a load, released the old ones.
		 */
		bool RegistrationSetBase::Load(const SerializationInterface* a_intfc)
		{
			assert(a_intfc);
			std::size_t numRegs = 0;
			a_intfc->ReadRecordData(numRegs);

			Locker locker(_lock);
			_handles.clear();
			RE::VMHandle handle = 0;
			for (std::size_t i = 0; i < numRegs; ++i) {
				a_intfc->ReadRecordData(handle);
				if (const auto resolved = a_intfc->ResolveHandle(handle)) {
					_handles.insert(*resolved);
				}
			}
			return true;
		}

		void RegistrationSetBase::Revert(const SerializationInterface*)
		{
			Clear();
		}

		/**
		 * Adds the object's VM handle and persists it once: false when it was registered already or has no handle.
		 */
		bool RegistrationSetBase::Register(const void* a_object, RE::VMTypeID a_typeID)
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
				added = _handles.insert(handle).second;
			}
			if (added) {
				policy.PersistHandle(handle);
			}
			return added;
		}

		bool RegistrationSetBase::Unregister(const void* a_object, RE::VMTypeID a_typeID)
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

			Locker locker(_lock);
			if (_handles.erase(handle) == 0) {
				return false;
			}
			policy.ReleaseHandle(handle);
			return true;
		}
	}
}
