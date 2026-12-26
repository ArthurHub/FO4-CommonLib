#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSScript.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace GameScript::Internal
	{
		/**
		 * A script's registration for a line of sight event, one of LOSEventHandler::losEvents.
		 */
		class __declspec(novtable) LOSEventData :
			public BSIntrusiveRefCounted  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Internal__LOSEventData };
			static constexpr auto VTABLE{ VTABLE::GameScript__Internal__LOSEventData };

			enum class EventType : std::uint32_t
			{
				kGain = 0,
				kLost = 1
			};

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
			BSTSmartPointer<BSScript::Object> object;     // 10 - who hears the event
			std::size_t                       viewer;     // 18 - the VM's handle of the reference that looks
			std::size_t                       target;     // 20 - the VM's handle of the reference it looks at
			EventType                         eventType;  // 28
		};
		static_assert(sizeof(LOSEventData) == 0x30);
	}

	namespace GameScript::Internal
	{
		/**
		 * A registration by detection: an actor's own line of sight. It adds no fields to LOSEventData.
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
		 * A registration for a straight line between two references, or two of their nodes.
		 */
		class __declspec(novtable) LOSDirectEventData :
			public GameScript::Internal::LOSEventData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Internal__LOSDirectEventData };
			static constexpr auto VTABLE{ VTABLE::GameScript__Internal__LOSDirectEventData };

			// members
			BSFixedString viewerNode;  // 30 - empty for the reference itself
			BSFixedString targetNode;  // 38 - empty for the reference itself
		};
		static_assert(sizeof(LOSDirectEventData) == 0x40);
	}
}
