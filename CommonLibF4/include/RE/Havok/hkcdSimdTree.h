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

		class IParallelBuild;

		class BuildContext;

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

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkcdSimdTree::BuildContext
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdSimdTree__BuildContext };
		static constexpr auto VTABLE{ VTABLE::hkcdSimdTree__BuildContext };

		// add
		virtual ~BuildContext();                                                                                        // 00
		virtual void onBuildHierarchy(bool a_multithreaded, std::int32_t a_numBranches, std::int32_t a_reservedNodes);  // 01

		// members
		std::uint8_t unk08[0x28];  // 08
	};
	static_assert(sizeof(hkcdSimdTree::BuildContext) == 0x30);

	/**
	 * Only what is nested in it is declared.
	 */
	class hkcdSimdTree::IParallelBuild
	{
	public:
		class IRunnable;
	};

	/**
	 * A class of the engine's. It has no fields.
	 */
	class __declspec(novtable) hkcdSimdTree::IParallelBuild::IRunnable
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdSimdTree__IParallelBuild__IRunnable };
		static constexpr auto VTABLE{ VTABLE::hkcdSimdTree__IParallelBuild__IRunnable };

		// add
		virtual ~IRunnable();    // 00
		virtual void run() = 0;  // 01
	};
	static_assert(sizeof(hkcdSimdTree::IParallelBuild::IRunnable) == 0x8);

	/**
	 * A BuildContext of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpExternMeshShapeBuildContext :
		public hkcdSimdTree::BuildContext  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpExternMeshShapeBuildContext };
		static constexpr auto VTABLE{ VTABLE::hknpExternMeshShapeBuildContext };

		// members
		std::uint8_t unk30[0x28];  // 30
	};
	static_assert(sizeof(hknpExternMeshShapeBuildContext) == 0x58);
}
