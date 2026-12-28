#pragma once

#include "RE/Scaleform/Render/Render_Containers.h"
#include "RE/Scaleform/Render/Render_Context.h"
#include "RE/Scaleform/Render/Render_Matrix2x4.h"

namespace RE::Scaleform::Render
{
	class TreeContainer;
	class TreeNode;
	class TreeRoot;
	class Viewport;

	class TreeNode :
		public Context::Entry  // 00
	{
	public:
		/**
		 * Whether the node's state bag has the state that turns batching off for it, set.
		 */
		[[nodiscard]] bool IsBatchingDisabled() const
		{
			using func_t = decltype(&TreeNode::IsBatchingDisabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(368430, 2290667) };  // VR: checked
			return func(this);
		}

		void SetMatrix(const Matrix2F& a_matrix)
		{
			using func_t = decltype(&TreeNode::SetMatrix);
			static REL::Relocation<func_t> func{ REL::RelocationID(296525, 2290678) };  // VR: checked
			return func(this, a_matrix);
		}

		/**
		 * Shows or hides the node in its render tree: a change of its writable data, which the renderer takes at the
		 * context's next capture.
		 */
		void SetVisible(bool a_visible)
		{
			using func_t = decltype(&TreeNode::SetVisible);
			static REL::Relocation<func_t> func{ REL::RelocationID(812077, 2290686) };  // VR: tested
			return func(this, a_visible);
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

		/**
		 * Takes a_count children, from child a_index on, out of the container, releasing them; nothing for 0.
		 */
		void Remove(std::size_t a_index, std::size_t a_count)
		{
			using func_t = decltype(&TreeContainer::Remove);
			static REL::Relocation<func_t> func{ REL::RelocationID(126985, 2290671) };  // VR: checked
			return func(this, a_index, a_count);
		}

		/**
		 * How many children the container has.
		 */
		[[nodiscard]] std::uint64_t GetSize() const
		{
			using func_t = decltype(&TreeContainer::GetSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(1224152, 2286005) };  // VR: checked
			return func(this);
		}
	};
	static_assert(sizeof(TreeContainer) == 0x38);

	class TreeRoot :
		public TreeContainer
	{
	public:
		/**
		 * Sets the viewport the tree is drawn in.
		 */
		void SetViewport(const Viewport& a_viewport)
		{
			using func_t = decltype(&TreeRoot::SetViewport);
			static REL::Relocation<func_t> func{ REL::RelocationID(1530610, 2290685) };  // VR: checked
			return func(this, a_viewport);
		}
	};
	static_assert(sizeof(TreeRoot) == 0x38);
}
