#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's.
	 */
	class __declspec(novtable) IPromptMenuRequest :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IPromptMenuRequest };
		static constexpr auto VTABLE{ VTABLE::IPromptMenuRequest };

		// add
		virtual ~IPromptMenuRequest();   // 00
		virtual void OnPromptPressed();  // 01 - PDB: nsWorkshopMenu::WorkshopMenuPromptRequest::onPromptPressed(void)
		virtual bool Continue();         // 02 - PDB: nsWorkshopMenu::WorkshopMenuPromptRequest::Continue(void)

		// members
		BSFixedString   promptInput;   // 10 - the user event whose button is shown
		BSFixedStringCS message;       // 18
		float           duration;      // 20 - in seconds
		bool            useHeldInput;  // 24
	};
	static_assert(sizeof(IPromptMenuRequest) == 0x28);

	namespace nsLevelUpMenu
	{
		/**
		 * A IPromptMenuRequest of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) LevelUpPromptRequest :
			public IPromptMenuRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsLevelUpMenu__LevelUpPromptRequest };
			static constexpr auto VTABLE{ VTABLE::nsLevelUpMenu__LevelUpPromptRequest };

			// members
			std::uint8_t unk28[0x8];  // 28
		};
		static_assert(sizeof(LevelUpPromptRequest) == 0x30);

		/**
		 * What the engine runs once the level-up message has shown: unless one of four menus is open it goes on to the
		 * level-up prompt. F4SE (1.10.138) calls it to show the prompt.
		 */
		inline void OnLevelUpMessageDisplayed()
		{
			using func_t = decltype(&OnLevelUpMessageDisplayed);
			static REL::Relocation<func_t> func{ REL::RelocationID(1516597, 2223319) };  // VR: checked
			return func();
		}
	}

	namespace nsWorkshopMenu
	{
		/**
		 * A IPromptMenuRequest of the workshop menu. It adds no fields. Fallout 4 VR has no such class: its RTTI and
		 * VTABLE entries are 0 there.
		 */
		class __declspec(novtable) WorkshopMenuPromptRequest :
			public IPromptMenuRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsWorkshopMenu__WorkshopMenuPromptRequest };
			static constexpr auto VTABLE{ VTABLE::nsWorkshopMenu__WorkshopMenuPromptRequest };
		};
		static_assert(sizeof(WorkshopMenuPromptRequest) == 0x28);
	}
}
