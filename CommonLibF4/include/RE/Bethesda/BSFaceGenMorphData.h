#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped. Its virtuals are not declared: VR has two more in the
	 * middle.
	 */
	class __declspec(novtable) BSFaceGenMorphData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenMorphData };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenMorphData };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BSFaceGenMorphData) == 0x18);

	/**
	 * A BSFaceGenMorphData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSFaceGenMorphDataHair :
		public BSFaceGenMorphData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenMorphDataHair };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenMorphDataHair };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(BSFaceGenMorphDataHair) == 0x20);

	/**
	 * A BSFaceGenMorphData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSFaceGenMorphDataHead :
		public BSFaceGenMorphData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenMorphDataHead };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenMorphDataHead };

		// members
		std::uint8_t unk18[0x90];  // 18
	};
	static_assert(sizeof(BSFaceGenMorphDataHead) == 0xA8);
}
