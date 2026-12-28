#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSScript/ErrorLogger.h"
#include "RE/Bethesda/BSScript/ILoader.h"
#include "RE/Bethesda/BSScript/Internal/ReadableStringTable.h"
#include "RE/Bethesda/BSScript/Object.h"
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
		class IStore;  // stub
		class Object;

		struct ILoader;

		namespace Internal
		{
			class ReadableStringTable;

		}
		namespace UnlinkedTypes
		{
			struct Object;  // stub
		}

		class __declspec(novtable) CompiledScriptLoader :
			public ILoader  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSScript__CompiledScriptLoader };
			static constexpr auto VTABLE{ VTABLE::BSScript__CompiledScriptLoader };

			// override (ILoader)
			ILoader* Clone() const override;                                                         // 01
			void     SetScriptStore(const BSTSmartPointer<IStore>& a_newStore) override;             // 02
			bool     GetClass(const char* a_name, UnlinkedTypes::Object& a_unlinkedClass) override;  // 03

			// members
			ErrorLogger*                  errorHandler;      // 08
			BSTSmartPointer<IStore>       scriptStore;       // 10
			Internal::ReadableStringTable stringTable;       // 18
			std::int8_t                   fileMajorVersion;  // 30
			std::int8_t                   fileMinorVersion;  // 31
			std::int8_t                   loadFlags;         // 32
		};
		static_assert(sizeof(CompiledScriptLoader) == 0x38);
	}

	namespace BSScript::UnlinkedTypes
	{
		/**
		 * Only what is nested in it is declared.
		 */
		class InstructionStream
		{
		public:
			class InstructionFunctor;

			// members
			ScrapHeap*                     scrapHeap;           // 00
			std::uint32_t                  numInstructions;     // 08
			std::uint32_t                  numArguments;        // 0C
			std::uint32_t                  localVarBitCount;    // 10
			std::uint32_t                  memberVarBitCount;   // 14
			MemoryManager::AutoScrapBuffer scrapBuffer;         // 18
			void*                          baseInstruction;     // 20
			void*                          currentInstruction;  // 28
			void*                          headArguments;       // 30 - the blocks the arguments are in: the first, the one being filled, the last
			void*                          currentArguments;    // 38
			void*                          tailArguments;       // 40
		};

		/**
		 * A class of the engine's. It has no fields.
		 */
		class __declspec(novtable) InstructionStream::InstructionFunctor
		{
		public:
			static constexpr auto RTTI{ RTTI::BSScript__UnlinkedTypes__InstructionStream__InstructionFunctor };
			static constexpr auto VTABLE{ VTABLE::BSScript__UnlinkedTypes__InstructionStream__InstructionFunctor };

			// add
			virtual ~InstructionFunctor();  // 00
			virtual void Unk_01() = 0;      // 01
			virtual void Unk_02() = 0;      // 02
		};
		static_assert(sizeof(InstructionStream::InstructionFunctor) == 0x8);
	}
}
