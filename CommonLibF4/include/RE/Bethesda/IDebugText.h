#pragma once

#include "RE/Bethesda/BSLock.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IDebugText
	{
	public:
		static constexpr auto RTTI{ RTTI::IDebugText };
		static constexpr auto VTABLE{ VTABLE::IDebugText };

		// add
		virtual ~IDebugText();                                                                           // 00
		virtual void        Reset();                                                                     // 01 - PDB: DebugText::Reset(void)
		virtual void        Unk_02();                                                                    // 02
		virtual void        PrintX();                                                                    // 03 - PDB: DebugText::PrintX(int,DEBUGTEXT_LOCATION,DEBUGTEXT_JUSTIFY,char*,...)
		virtual void        Unk_04();                                                                    // 04
		virtual void        VAPrintX();                                                                  // 05 - PDB: DebugText::VAPrintX(int,DEBUGTEXT_LOCATION,DEBUGTEXT_JUSTIFY,char*,char*,NiColorA*)
		virtual void        Unk_06();                                                                    // 06
		virtual void        VAPrintLine();                                                               // 07 - PDB: DebugText::VAPrintLine(DEBUGTEXT_LOCATION,DEBUGTEXT_JUSTIFY,char*,char*,NiColorA*)
		virtual void        PrintXC();                                                                   // 08 - PDB: DebugText::PrintXC(int,NiColorA&,DEBUGTEXT_LOCATION,DEBUGTEXT_JUSTIFY,char*,...)
		virtual void        Unk_09();                                                                    // 09
		virtual void        PrintLineC();                                                                // 0A - PDB: DebugText::PrintLineC(NiColorA&,DEBUGTEXT_LOCATION,DEBUGTEXT_JUSTIFY,char*,...)
		virtual void        Unk_0B();                                                                    // 0B
		virtual void        Unk_0C();                                                                    // 0C
		virtual void        Unk_0D();                                                                    // 0D
		virtual const char* GetText(std::int32_t a_location, std::int32_t a_justify, std::int32_t a_y);  // 0E
		virtual void        ClearText();                                                                 // 0F - PDB: DebugText::ClearText(int,int,DEBUGTEXT_JUSTIFY)
	};
	static_assert(sizeof(IDebugText) == 0x8);

	/**
	 * A IDebugText of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) DebugText :
		public IDebugText  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DebugText };
		static constexpr auto VTABLE{ VTABLE::DebugText };

		// members
		std::uint8_t unk08[0x30];  // 08
		BSSpinLock   unk38;        // 38
		std::uint8_t unk40[0x20];  // 40
	};
	static_assert(sizeof(DebugText) == 0x60);
}
