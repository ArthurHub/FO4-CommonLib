#pragma once

#include "RE/Scaleform/Render/Render_Containers.h"
#include "RE/Scaleform/Render/Render_Context.h"
#include "RE/Scaleform/Render/Render_Matrix2x4.h"

namespace RE::Scaleform::Render
{
	class TreeContainer;
	class TreeNode;
	class TreeRoot;

	class TreeNode :
		public Context::Entry  // 00
	{
	public:
		void SetMatrix(const Matrix2F& a_matrix)
		{
			using func_t = decltype(&TreeNode::SetMatrix);
			static REL::Relocation<func_t> func{ REL::RelocationID(296525, 2290678) };  // VR: checked
			return func(this, a_matrix);
		}
	};
	static_assert(sizeof(TreeNode) == 0x38);

	class TreeContainer :
		public TreeNode  // 00
	{
	public:
		/**
		 * Inserts a_node as child a_index, taking a reference to it and becoming its parent; false when it couldn't.
		 */
		bool Insert(std::size_t a_index, TreeNode* a_node)
		{
			using func_t = decltype(&TreeContainer::Insert);
			static REL::Relocation<func_t> func{ REL::RelocationID(1366481, 2290665) };  // VR: checked
			return func(this, a_index, a_node);
		}
	};
	static_assert(sizeof(TreeContainer) == 0x38);

	class TreeRoot :
		public TreeContainer
	{
	public:
	};
	static_assert(sizeof(TreeRoot) == 0x38);
}
