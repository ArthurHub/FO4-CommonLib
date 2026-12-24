#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace GameScript::Internal
	{
		/**
		 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) LOSEventData :
			public BSIntrusiveRefCounted  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Internal__LOSEventData };
			static constexpr auto VTABLE{ VTABLE::GameScript__Internal__LOSEventData };

			// add
			virtual ~LOSEventData();                                                                                                                                                                                                    // 00
			virtual void Update();                                                                                                                                                                                                      // 01 - PDB: GameScript::Internal::LOSDetectionEventData::Update(bool&,BSScript::IObjectHandlePolicy&,BSTThreadScrapFunction<void_(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>&,bool,TESObjectREFR*,TESObjectREFR*)>&)
			virtual void Unk_02();                                                                                                                                                                                                      // 02
			virtual void PreSave();                                                                                                                                                                                                     // 03 - PDB: GameScript::Internal::LOSDirectEventData::PreSave(BSScript::IVMSaveLoadInterface&)
			virtual void Save();                                                                                                                                                                                                        // 04 - PDB: GameScript::Internal::LOSEventData::Save(BSStorage&,BSScript::IVMSaveLoadInterface&,BSScript::IHandleReaderWriter&)
			virtual void ConvertToLogMessage();                                                                                                                                                                                         // 05 - PDB: GameScript::Internal::LOSDetectionEventData::ConvertToLogMessage(BSFixedString&,BSScript::IObjectHandlePolicy&)
			virtual void DumpToLogIfMatches();                                                                                                                                                                                          // 06 - PDB: GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches(char*,unsigned___int64,BSFixedString&,BSScript::IObjectHandlePolicy&,BSScript::ErrorLogger&)
			virtual bool Load(BSStorage& a_storage, BSScript::IVMSaveLoadInterface& a_ivmSaveLoadInterface, BSScript::IHandleReaderWriter& a_handleReaderWriter, std::uint16_t a_number, BSScript::IVirtualMachine& a_virtualMachine);  // 07

			// members
			std::uint8_t unk0C[0x24];  // 0C
		};
		static_assert(sizeof(LOSEventData) == 0x30);
	}

	namespace GameScript::Internal
	{
		/**
		 * A GameScript::Internal::LOSEventData of the engine's. It adds no fields to GameScript::Internal::LOSEventData.
		 */
		class __declspec(novtable) LOSDetectionEventData :
			public GameScript::Internal::LOSEventData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Internal__LOSDetectionEventData };
			static constexpr auto VTABLE{ VTABLE::GameScript__Internal__LOSDetectionEventData };
		};
		static_assert(sizeof(LOSDetectionEventData) == 0x30);
	}

	namespace GameScript::Internal
	{
		/**
		 * A GameScript::Internal::LOSEventData of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) LOSDirectEventData :
			public GameScript::Internal::LOSEventData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Internal__LOSDirectEventData };
			static constexpr auto VTABLE{ VTABLE::GameScript__Internal__LOSDirectEventData };

			// members
			std::uint8_t unk30[0x10];  // 30
		};
		static_assert(sizeof(LOSDirectEventData) == 0x40);
	}
}
