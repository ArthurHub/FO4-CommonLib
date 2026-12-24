#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclInstantiationUtil :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclInstantiationUtil };
		static constexpr auto VTABLE{ VTABLE::hclInstantiationUtil };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06 - hclInstantiationUtil::addDisplayBuffer
		virtual void Unk_07();  // 07 - hclInstantiationUtil::addStaticBuffer
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A - hclInstantiationUtil::handleBufferVerificationError
		virtual void Unk_0B();  // 0B - hclInstantiationUtil::handleBufferInstantiationError

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hclInstantiationUtil) == 0x20);

	namespace BSClothUtils
	{
		/**
		 * A hclInstantiationUtil of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) BSInstantiationUtil :
			public hclInstantiationUtil  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSClothUtils__BSInstantiationUtil };
			static constexpr auto VTABLE{ VTABLE::BSClothUtils__BSInstantiationUtil };

			// members
			std::uint8_t unk20[0x48];  // 20
		};
		static_assert(sizeof(BSInstantiationUtil) == 0x68);
	}
}
