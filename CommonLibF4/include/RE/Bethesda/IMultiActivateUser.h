#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) IMultiActivateUser :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IMultiActivateUser };
		static constexpr auto VTABLE{ VTABLE::IMultiActivateUser };

		// add
		virtual ~IMultiActivateUser();                                         // 00
		virtual void UpdatePickRef(PickRefUpdateEvent& a_pickRefUpdateEvent);  // 01
		virtual void PopulateData();                                           // 02 - PDB: ActivateChoiceListener::PopulateData(MultiActivateManager::BUTTON_INDEX,MultiActivateManager::ButtonInfo&)
		virtual void OnButtonRelease();                                        // 03 - PDB: CompanionListener::OnButtonRelease(MultiActivateManager::BUTTON_INDEX)

		// members
		std::uint8_t unk0C[0x4];  // 0C
	};
	static_assert(sizeof(IMultiActivateUser) == 0x10);

	/**
	 * A IMultiActivateUser of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ActivateChoiceListener :
		public IMultiActivateUser  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ActivateChoiceListener };
		static constexpr auto VTABLE{ VTABLE::ActivateChoiceListener };

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(ActivateChoiceListener) == 0x48);

	/**
	 * A IMultiActivateUser of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CompanionListener :
		public IMultiActivateUser  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CompanionListener };
		static constexpr auto VTABLE{ VTABLE::CompanionListener };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(CompanionListener) == 0x30);
}
