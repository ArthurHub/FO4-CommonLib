#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSLimbIKModifierCastInfo
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLimbIKModifierCastInfo };
		static constexpr auto VTABLE{ VTABLE::BSLimbIKModifierCastInfo };

		// add
		virtual void Unk_00();  // 00
	};
	static_assert(sizeof(BSLimbIKModifierCastInfo) == 0x8);

	/**
	 * A BSLimbIKModifierCastInfo of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSLimbIKModifierUtilityCastInfo :
		public BSLimbIKModifierCastInfo  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLimbIKModifierUtilityCastInfo };
		static constexpr auto VTABLE{ VTABLE::BSLimbIKModifierUtilityCastInfo };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSLimbIKModifierUtilityCastInfo) == 0x18);
}
