#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseObject.h"
#include "RE/Havok/hkcdFourAabb.h"

namespace RE
{
	/**
	 * A hkBaseObject of the engine's.
	 */
	struct __declspec(novtable) hkcdSimdTree :
		public hkBaseObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdSimdTree };
		static constexpr auto VTABLE{ VTABLE::hkcdSimdTree };

		struct Node :
			public hkcdFourAabb  // 00
		{
		public:
			enum class Flags : std::uint32_t
			{
				kInternals = 1u << 0,
				kLeaves = 1u << 1,
				kNulls = 1u << 2
			};

			// members
			std::uint32_t data[4];  // 60
		};
		static_assert(sizeof(Node) == 0x70);

		struct LeafCollector;

		// add
		virtual void CheckIntegrity();  // 02 - PDB: hkcdSimdTree::checkIntegrity(void)

		// members
		hkArray<Node> nodes;  // 08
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
