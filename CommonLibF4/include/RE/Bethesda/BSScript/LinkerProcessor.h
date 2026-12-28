#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSScript/IObjectProcessor.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace BSScript
	{
		class ErrorLogger;

		namespace Internal
		{
			class VirtualMachine;
		}

		class __declspec(novtable) LinkerProcessor :
			public IObjectProcessor
		{
		public:
			static constexpr auto RTTI{ RTTI::BSScript__LinkerProcessor };
			static constexpr auto VTABLE{ VTABLE::BSScript__LinkerProcessor };

			virtual ~LinkerProcessor();  // 00

			// override (IObjectProcessor)
			virtual IObjectProcessor* Clone() override;                                    // 01
			virtual void              SetLoader(ILoader* a_loader) override;               // 02 - { loader = a_loader; }
			virtual bool              Process(const BSFixedString& a_className) override;  // 03

			/**
			 * The type a compiled script names as a_name ("int", a script, a struct, each also as an array). False when there is none,
			 * or when that script failed to link.
			 */
			bool ConvertVariableType(const BSFixedString& a_name, TypeInfo& a_type)
			{
				using func_t = decltype(&LinkerProcessor::ConvertVariableType);
				static REL::Relocation<func_t> func{ REL::RelocationID(1067614, 2316087) };  // VR: checked
				return func(this, a_name, a_type);
			}

			// members
			Internal::VirtualMachine* virtualMachine;  // 08  //size 0x8
			ErrorLogger*              errorLogger;     // 10  //size 0x8
			ILoader*                  loader;          // 18  //size 0x8
			std::uint64_t             unk20;           // 20
			// RENAMED and RETYPED: was unk28, a char*. The flag is its low byte; pad29 to pad2C are the rest.
			bool                        forceReload;         // 28 - IVirtualMachine::ReloadType sets it; Process passes it to LoadAndLinkClass
			std::uint8_t                pad29;               // 29
			std::uint16_t               pad2A;               // 2A
			std::uint32_t               pad2C;               // 2C
			BSScrapArray<BSFixedString> loadedParents;       // 30 //size 0x20
			BSScrapArray<BSFixedString> objectsToTypecheck;  // 50 //size 0x20
			BSScrapArray<BSFixedString> processQueue;        // 70 //size 0x20

			BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo>>* objectTypeInfoMap;  // 90 //size 0x8
			BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo>>* structTypeInfoMap;  // 98 //size 0x8
		};
		static_assert(sizeof(LinkerProcessor) == 0xA0);
	}
}
