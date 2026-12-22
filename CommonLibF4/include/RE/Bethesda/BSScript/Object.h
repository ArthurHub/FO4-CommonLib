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
	namespace BSScript
	{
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
