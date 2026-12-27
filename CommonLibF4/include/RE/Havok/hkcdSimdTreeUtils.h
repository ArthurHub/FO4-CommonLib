#pragma once

#include "RE/Havok/hkcdSimdTree.h"

namespace RE
{
	namespace hkcdSimdTreeUtils::Build
	{
		/**
		 * A class of the engine's.
		 */
		struct __declspec(novtable) IRefit
		{
		public:
			static constexpr auto RTTI{ RTTI::hkcdSimdTreeUtils__Build__IRefit };
			static constexpr auto VTABLE{ VTABLE::hkcdSimdTreeUtils__Build__IRefit };

			// add
			virtual void Unk_00();  // 00
			virtual void Unk_01();  // 01
			virtual void Unk_02();  // 02
		};
		static_assert(sizeof(IRefit) == 0x8);
	}

	namespace hkcdSimdTreeUtils::Build
	{
		/**
		 * An IRunnable of the engine's. It adds no fields.
		 */
		class __declspec(novtable) EmptyRunnable :
			public hkcdSimdTree::IParallelBuild::IRunnable  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkcdSimdTreeUtils__Build__EmptyRunnable };
			static constexpr auto VTABLE{ VTABLE::hkcdSimdTreeUtils__Build__EmptyRunnable };
		};
		static_assert(sizeof(EmptyRunnable) == 0x8);

		/**
		 * A job that builds branches of a tree.
		 */
		class __declspec(novtable) Task :
			public hkcdSimdTree::IParallelBuild::IRunnable  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkcdSimdTreeUtils__Build__Task };
			static constexpr auto VTABLE{ VTABLE::hkcdSimdTreeUtils__Build__Task };

			// members
			const void*                 refit;                  // 08
			hkcdSimdTree::BuildContext* context;                // 10
			void*                       treeNodes;              // 18 - the nodes, hkcdSimdTree::Node
			void*                       branchNodesBase;        // 20 - the first node of the branches
			const void*                 ranges;                 // 28
			std::int32_t                nodeCapacityPerBranch;  // 30
			std::uint32_t*              nextBranchIndex;        // 38
		};
		static_assert(sizeof(Task) == 0x40);
	}
}
