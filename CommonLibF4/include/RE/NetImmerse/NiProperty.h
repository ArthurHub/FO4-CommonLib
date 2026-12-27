#pragma once

#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiObjectNET.h"

namespace RE
{
	class NiUpdateData;

	class __declspec(novtable) NiProperty :
		public NiObjectNET  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiProperty };
		static constexpr auto VTABLE{ VTABLE::NiProperty };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiProperty };

		// add
		std::int32_t Type()  // 28
		{
			return REL::RelocateVirtual<decltype(&NiProperty::Type)>(0x28, 0x2A, this);
		}

		void Update(NiUpdateData& a_updateData)  // 29
		{
			REL::RelocateVirtual<decltype(&NiProperty::Update)>(0x29, 0x2B, this, a_updateData);
		}
	};
	static_assert(sizeof(NiProperty) == 0x28);

	/**
	 * A NiProperty of the engine's.
	 */
	class __declspec(novtable) NiFogProperty :
		public NiProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFogProperty };
		static constexpr auto VTABLE{ VTABLE::NiFogProperty };

		// members
		std::uint16_t flags;      // 28
		float         depth;      // 2C
		NiColor       nearColor;  // 30
		NiColor       farColor;   // 3C
	};
	static_assert(sizeof(NiFogProperty) == 0x48);

	/**
	 * A NiFogProperty of the engine's.
	 */
	class __declspec(novtable) BSFogProperty :
		public NiFogProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFogProperty };
		static constexpr auto VTABLE{ VTABLE::BSFogProperty };

		// members
		float        startDistance;  // 48
		float        endDistance;    // 4C
		std::uint8_t unk50[0x2C];    // 50
		float        power;          // 7C
		float        maxFog;         // 80
	};
	static_assert(sizeof(BSFogProperty) == 0x88);
}
