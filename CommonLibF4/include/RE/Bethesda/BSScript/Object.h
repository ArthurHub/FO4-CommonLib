#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSScript/ObjectTypeInfo.h"
#include "RE/Bethesda/BSScript/Variable.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	class BSStorage;

	namespace BSScript
	{
		class ErrorLogger;
		class IVirtualMachine;
		class IVMSaveLoadInterface;
		class ObjectTypeInfo;
		class Stack;
		class Variable;

		class Object
		{
		public:
			~Object();

			ObjectTypeInfo*                     GetTypeInfo();
			[[nodiscard]] const ObjectTypeInfo* GetTypeInfo() const;
			[[nodiscard]] constexpr bool        IsConstructed() const noexcept { return static_cast<bool>(constructed); }
			[[nodiscard]] constexpr bool        IsInitialized() const noexcept { return static_cast<bool>(initialized); }
			[[nodiscard]] constexpr bool        IsValid() const noexcept { return static_cast<bool>(valid); }

			[[nodiscard]] void* Resolve(std::uint32_t a_typeID) const;

			[[nodiscard]] std::uint32_t DecRef() const
			{
				using func_t = decltype(&Object::DecRef);
				static REL::Relocation<func_t> func{ REL::RelocationID(541793, 2314437) };
				return func(this);
			}

			[[nodiscard]] std::size_t GetHandle() const
			{
				using func_t = decltype(&Object::GetHandle);
				static REL::Relocation<func_t> func{ REL::RelocationID(1452752, 2314431) };  // VR: tested
				return func(this);
			}

			void IncRef() const
			{
				using func_t = decltype(&Object::IncRef);
				static REL::Relocation<func_t> func{ REL::RelocationID(461710, 2314436) };
				return func(this);
			}

			/**
			 * Writes the object as Papyrus prints it into a_buffer (a_size bytes): "[<type> <handle>]", or the handle's
			 * text alone when a_handleOnly is set.
			 */
			void CastToString(char* a_buffer, std::uint32_t a_size, bool a_handleOnly) const
			{
				using func_t = decltype(&Object::CastToString);
				static REL::Relocation<func_t> func{ REL::RelocationID(495491, 2314430) };  // VR: tested
				return func(this, a_buffer, a_size, a_handleOnly);
			}

			/**
			 * Whether more than a_extraRefs + 1 references hold the object.
			 */
			[[nodiscard]] bool GetInUse(std::uint32_t a_extraRefs) const
			{
				using func_t = decltype(&Object::GetInUse);
				static REL::Relocation<func_t> func{ REL::RelocationID(621193, 2314438) };  // VR: tested
				return func(this, a_extraRefs);
			}

			/**
			 * Sets the object's handle under its handle lock. When others hold the object too (more than one
			 * reference), the VM's handle policy persists a_handle and releases the old one.
			 */
			void SetHandle(std::size_t a_handle)
			{
				using func_t = decltype(&Object::SetHandle);
				static REL::Relocation<func_t> func{ REL::RelocationID(883963, 2314451) };  // VR: tested
				return func(this, a_handle);
			}

			/**
			 * Takes the object's run lock for a_stack and adds a reference to the stack; true as well when a_stack
			 * holds the lock already, false when another stack does.
			 */
			bool TryLockForRunning(Stack* a_stack)
			{
				using func_t = decltype(&Object::TryLockForRunning);
				static REL::Relocation<func_t> func{ REL::RelocationID(1578197, 2314440) };  // VR: tested
				return func(this, a_stack);
			}

			/**
			 * Gives the run lock back when a_stack holds it, dropping the reference TryLockForRunning added.
			 */
			void UnlockForRunning(Stack* a_stack)
			{
				using func_t = decltype(&Object::UnlockForRunning);
				static REL::Relocation<func_t> func{ REL::RelocationID(1311966, 2314441) };  // VR: tested
				return func(this, a_stack);
			}

			/**
			 * Sets valid when every type in the object's chain is linked valid, takes the first type's initial state as
			 * currentState, and then builds the variables from the type's initial values (constructed set).
			 */
			void Construct()
			{
				using func_t = decltype(&Object::Construct);
				static REL::Relocation<func_t> func{ REL::RelocationID(952854, 2314444) };  // VR: tested
				return func(this);
			}

			/**
			 * How many references to the object at address a_object the variables hold, following objects, structs and
			 * arrays a_depth levels down; a_visited is the game's scrap set of what was walked (opaque here). 0 for an
			 * object that isn't constructed, a depth of 0, or another bound object than a_object.
			 */
			[[nodiscard]] std::uint32_t CountRefsToRef(std::uint64_t a_object, void* a_visited, std::uint32_t a_depth)
			{
				using func_t = decltype(&Object::CountRefsToRef);
				static REL::Relocation<func_t> func{ REL::RelocationID(47616, 2314447) };  // VR: tested
				return func(this, a_object, a_visited, a_depth);
			}

			/**
			 * Cleans up every variable of a constructed object (Variable::Cleanup) and clears constructed and initialized.
			 */
			void DestructVariables()
			{
				using func_t = decltype(&Object::DestructVariables);
				static REL::Relocation<func_t> func{ REL::VariantID(579919, 2314446, 0x26BBD10) };  // VR: tested
				return func(this);
			}

			/**
			 * Logs, through a_log, each variable that holds the object of handle a_handle (directly or inside an array or
			 * struct), with a_prefix.
			 */
			void DumpVarsPointingAtObjToLog(const char* a_prefix, std::uint64_t a_handle, ErrorLogger& a_log)
			{
				using func_t = decltype(&Object::DumpVarsPointingAtObjToLog);
				static REL::Relocation<func_t> func{ REL::RelocationID(552545, 2314450) };  // VR: tested
				return func(this, a_prefix, a_handle, a_log);
			}

			/**
			 * Sets the reset lock, bit 0 of lockStructure, atomically.
			 */
			void LockForReset()
			{
				using func_t = decltype(&Object::LockForReset);
				static REL::Relocation<func_t> func{ REL::VariantID(1485195, 2314442, 0x26BBAF0) };  // VR: tested
				return func(this);
			}

			/**
			 * The save's first pass over the object: adds its state's name to the save's string table, its type to the
			 * type table (WritableTypeTable::AddToTypeTable), and pre-saves each variable of a constructed object.
			 */
			void PreSave(IVMSaveLoadInterface& a_saveLoad)
			{
				using func_t = decltype(&Object::PreSave);
				static REL::Relocation<func_t> func{ REL::RelocationID(216040, 2314432) };  // VR: checked
				return func(this, a_saveLoad);
			}

			/**
			 * Rebuilds the variables from the type (DestructVariables, then Construct) and sets remainingPropsToInit to
			 * a_remainingProps.
			 */
			void Reset(std::uint32_t a_remainingProps)
			{
				using func_t = decltype(&Object::Reset);
				static REL::Relocation<func_t> func{ REL::RelocationID(234434, 2314445) };  // VR: tested
				return func(this, a_remainingProps);
			}

			/**
			 * Writes the object into a_storage: a flags byte (constructed, initialized, valid, locks), its state and
			 * variables. False when a write fails.
			 */
			bool SaveObject(BSStorage& a_storage, IVMSaveLoadInterface& a_saveLoad, IVirtualMachine& a_vm)
			{
				using func_t = decltype(&Object::SaveObject);
				static REL::Relocation<func_t> func{ REL::RelocationID(999940, 2314433) };  // VR: checked
				return func(this, a_storage, a_saveLoad, a_vm);
			}

			/**
			 * Clears the reset lock, bit 0 of lockStructure, atomically.
			 */
			void UnlockForReset()
			{
				using func_t = decltype(&Object::UnlockForReset);
				static REL::Relocation<func_t> func{ REL::RelocationID(1219094, 2314443) };  // VR: tested
				return func(this);
			}

			/**
			 * Reads an object SaveObject wrote from a_storage into a_object (null reads past it). False when a read fails.
			 * a_dataValid is cleared when
			 * the saved object doesn't fit its type, a_lockedToStackID gets the ID of the stack that had it locked, or 0.
			 */
			static bool LoadObject(Object* a_object, BSStorage& a_storage, IVMSaveLoadInterface& a_saveLoad, IVirtualMachine& a_vm, bool& a_dataValid, std::uint32_t& a_lockedToStackID)
			{
				using func_t = decltype(&Object::LoadObject);
				static REL::Relocation<func_t> func{ REL::RelocationID(745082, 2314435) };  // VR: checked
				return func(a_object, a_storage, a_saveLoad, a_vm, a_dataValid, a_lockedToStackID);
			}

			/**
			 * Writes an empty object into a_storage: a zero flags byte, the empty string and a zero count. False when a
			 * write fails. Only while a save runs: the empty string goes through the save's string table.
			 */
			static bool SaveEmptyObject(BSStorage& a_storage, IVMSaveLoadInterface& a_saveLoad)
			{
				using func_t = decltype(&Object::SaveEmptyObject);
				static REL::Relocation<func_t> func{ REL::RelocationID(240371, 2314434) };  // VR: tested
				return func(a_storage, a_saveLoad);
			}

			Variable*                     GetProperty(const BSFixedString& a_name);
			[[nodiscard]] const Variable* GetProperty(const BSFixedString& a_name) const;

			// the VM allocates objects on the game's heap, and a BSTSmartPointer that drops the last reference deletes one
			F4_HEAP_REDEFINE_NEW(Object);

			// members
			std::uint32_t                   constructed: 1;            // 00:00
			std::uint32_t                   initialized: 1;            // 00:01
			std::uint32_t                   valid: 1;                  // 00:02
			std::uint32_t                   remainingPropsToInit: 29;  // 00:03
			BSTSmartPointer<ObjectTypeInfo> type;                      // 08
			BSFixedString                   currentState;              // 10
			void*                           lockStructure;             // 18
			std::size_t                     handle;                    // 20
			std::uint32_t                   refCountAndHandleLock;     // 28
			Variable                        variables[0];              // 30
		};
		static_assert(sizeof(Object) == 0x30);
	}
}
