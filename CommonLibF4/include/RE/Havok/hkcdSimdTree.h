#pragma once

#include "RE/Havok/hkBaseObject.h"

namespace RE
{
	/**
	 * A hkBaseObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkcdSimdTree :
		public hkBaseObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdSimdTree };
		static constexpr auto VTABLE{ VTABLE::hkcdSimdTree };

		struct LeafCollector;

		// add
		virtual void CheckIntegrity();  // 02 - PDB: hkcdSimdTree::checkIntegrity(void)

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(hkcdSimdTree) == 0x18);

	/**
	 * An interface of the engine's: what the tree's queries hand each leaf to.
	 */
	struct __declspec(novtable) hkcdSimdTree::LeafCollector
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdSimdTree__LeafCollector };
		static constexpr auto VTABLE{ VTABLE::hkcdSimdTree__LeafCollector };

		virtual ~LeafCollector();  // 00

		// add
		virtual void Unk_01() = 0;  // 01
	};
	static_assert(sizeof(hkcdSimdTree::LeafCollector) == 0x8);
}
