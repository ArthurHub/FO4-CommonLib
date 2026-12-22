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
			virtual ~LOSEventData();  // 00
			virtual void Unk_01();    // 01
			virtual void Unk_02();    // 02
			virtual void Unk_03();    // 03
			virtual void Unk_04();    // 04 - GameScript::Internal::LOSEventData::Save
			virtual void Unk_05();    // 05
			virtual void Unk_06();    // 06
			virtual void Unk_07();    // 07 - GameScript::Internal::LOSEventData::Load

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
