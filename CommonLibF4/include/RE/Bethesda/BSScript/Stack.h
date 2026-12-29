#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSScript/IMemoryPagePolicy.h"
#include "RE/Bethesda/BSScript/IProfilePolicy.h"
#include "RE/Bethesda/BSScript/IStackCallbackFunctor.h"
#include "RE/Bethesda/BSScript/Object.h"
#include "RE/Bethesda/BSScript/StackFrame.h"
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
		class ErrorLogger;
		class IFunction;
		class IProfilePolicy;
		class IStackCallbackFunctor;
		class MemoryPage;
		class Object;
		class ObjectTypeInfo;
		class StackFrame;
		class Variable;

		struct IMemoryPagePolicy;
		struct IVMObjectBindInterface;

		namespace Internal
		{
			class CodeTasklet;
		}

		namespace UnlinkedTypes
		{
			struct Object;  // stub
		}

		class Stack :
			public BSIntrusiveRefCounted  // 00
		{
		public:
			F4_HEAP_REDEFINE_NEW(Stack);

			// What a stack was made for: to run a call, to set an object's properties, or its OnInit.
			enum class StackType
			{
				kNormal = 0,
				kPropertyInit = 1,
				kInitEvent = 2,
			};

			enum class FreezeState
			{
				kUnfrozen,
				kFreezing,
				kFrozen
			};

			enum class State
			{
				kRunning,
				kFinished,
				kWaitingOnMemory,
				kWaitingOnLatentFunction,
				kWaitingInOtherStackForCall,
				kWaitingInOtherStackForReturn,
				kWaitingInOtherStackForReturnNoPop,
				kRetryReturnNoPop,
				kRetryCall
			};

			struct MemoryPageData
			{
			public:
				// members
				BSTAutoPointer<MemoryPage> page;                    // 00
				std::uint32_t              availableMemoryInBytes;  // 08
			};
			static_assert(sizeof(MemoryPageData) == 0x10);

			Stack() = default;
			Stack(const Stack&) = delete;

			~Stack();

			Stack& operator=(const Stack&) = delete;

			[[nodiscard]] std::uint32_t GetPageForFrame(const StackFrame* a_frame) const
			{
				using func_t = decltype(&Stack::GetPageForFrame);
				static REL::Relocation<func_t> func{ REL::RelocationID(1429302, 2314680) };
				return func(this, a_frame);
			}

			[[nodiscard]] Variable& GetStackFrameVariable(const StackFrame* a_frame, std::uint32_t a_index, std::uint32_t a_pageHint)
			{
				using func_t = decltype(&Stack::GetStackFrameVariable);
				static REL::Relocation<func_t> func{ REL::RelocationID(897539, 2314681) };
				return func(this, a_frame, a_index, a_pageHint);
			}

			/**
			 * Logs the stack: its state, then each frame with its function, script, line and variables.
			 */
			void DumpDebugInfo(ErrorLogger& a_logger)
			{
				using func_t = decltype(&Stack::DumpDebugInfo);
				static REL::Relocation<func_t> func{ REL::RelocationID(225054, 2314689) };  // VR: tested
				return func(this, a_logger);
			}

			/**
			 * Writes what a stack is to a log, without its frames: the number, the counts, the state, the type, the return value, whether it
			 * has a callback and an object to unbind, and the heading of the frames.
			 */
			void DumpBaseDebugInfo(BSScript::ErrorLogger& a_logger)
			{
				using func_t = decltype(&Stack::DumpBaseDebugInfo);
				static REL::Relocation<func_t> func{ REL::RelocationID(1441781, 2314695) };  // VR: checked
				return func(this, a_logger);
			}

			/**
			 * Destroys the variables of the frame on top and makes the one below it the top. False without a frame.
			 */
			bool PopFrame()
			{
				using func_t = decltype(&Stack::PopFrame);
				static REL::Relocation<func_t> func{ REL::RelocationID(872902, 2314677) };  // VR: tested
				return func(this);
			}

			/**
			 * Puts a frame for a_function on the stack, with room for its variables, and moves the arguments into it.
			 */
			[[nodiscard]] IMemoryPagePolicy::AllocationStatus PushFrame(const BSTSmartPointer<IFunction>& a_function, const BSTSmartPointer<ObjectTypeInfo>& a_objectType, Variable& a_self, BSScrapArray<Variable>& a_arguments)
			{
				using func_t = decltype(&Stack::PushFrame);
				static REL::Relocation<func_t> func{ REL::RelocationID(845514, 2314678) };  // VR: tested
				return func(this, a_function, a_objectType, a_self, a_arguments);
			}

			/**
			 * Sets the state. kFinished also hands the result to the callback and unbinds objToUnbind.
			 */
			void SetState(State a_state, IVMObjectBindInterface& a_bindInterface)
			{
				using func_t = decltype(&Stack::SetState);
				static REL::Relocation<func_t> func{ REL::RelocationID(738806, 2314679) };  // VR: tested
				return func(this, a_state, a_bindInterface);
			}

			// members
			IMemoryPagePolicy*                      policy;         // 08
			IProfilePolicy*                         profilePolicy;  // 10
			BSTSmallArray<MemoryPageData, 3>        pages;          // 18
			std::uint32_t                           frames;         // 58
			StackFrame*                             top;            // 60
			REX::EnumSet<State, std::int32_t>       state;          // 68
			REX::EnumSet<FreezeState, std::int32_t> freezeState;    // 6C
			Variable                                returnValue;    // 70
			std::uint32_t                           stackID;        // 80
			REX::EnumSet<StackType, std::int32_t>   stackType;      // 84
			BSTSmartPointer<Internal::CodeTasklet>  owningTasklet;  // 88
			BSTSmartPointer<IStackCallbackFunctor>  callback;       // 90
			BSTSmartPointer<Object>                 objToUnbind;    // 98
			BSTSmartPointer<Stack>                  nextStack;      // A0

		private:
			void dtor()
			{
				using func_t = decltype(&Stack::dtor);
				static REL::Relocation<func_t> func{ REL::RelocationID(1325300, 2314676) };  // VR: checked
				return func(this);
			}
		};
		static_assert(sizeof(Stack) == 0xA8);
	}
}
