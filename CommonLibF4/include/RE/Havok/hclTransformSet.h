#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclTransformSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclTransformSet };
		static constexpr auto VTABLE{ VTABLE::hclTransformSet };

		// add
		virtual void NotifyBeginAccess();  // 04 - PDB: BSClothUtils::BSTransformSet::notifyBeginAccess(hclTransformSetUsage&)
		virtual void NotifyEndAccess();    // 05 - PDB: BSClothUtils::BSTransformSet::notifyEndAccess(void)
		virtual void Unk_06();             // 06

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hclTransformSet) == 0x30);

	namespace BSClothUtils
	{
		/**
		 * A hclTransformSet of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) BSTransformSet :
			public hclTransformSet  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSClothUtils__BSTransformSet };
			static constexpr auto VTABLE{ VTABLE::BSClothUtils__BSTransformSet };

			// members
			std::uint8_t unk30[0x190];  // 30
		};
		static_assert(sizeof(BSTransformSet) == 0x1C0);
	}
}
