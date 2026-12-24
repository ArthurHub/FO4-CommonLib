#pragma once

#include "RE/Bethesda/Archive2.h"

namespace RE::BSResource::SDirectory2
{
	class Cursor :
		public Archive2::Index::CursorWithEntry  // 000
	{
	public:
		/**
		 * The index the cursor reads, on every runtime: 1.11.x's CursorWithEntry is 8 bytes longer, so it keeps the
		 * pointer at 0x178 and the member below is right on 1.10.x and VR only.
		 */
		[[nodiscard]] Archive2::Index*& GetIndex() noexcept { return REL::RelocateMemberIf<Archive2::Index*>(REL::Module::IsAE(), this, 0x178, 0x170); }

		// members
		Archive2::Index* index;  // 170 (1.10.x and VR; 1.11.x 178)
	};
	static_assert(sizeof(Cursor) == 0x178);

	// What SDirectory2's index cursors are given back with.
	class HandlePolicy
	{
	public:
		/**
		 * Clears a_cursor's tree path and releases the read lock it holds on its index; a null cursor does nothing.
		 */
		static void ReleaseReader(Cursor* a_cursor)
		{
			using func_t = decltype(&HandlePolicy::ReleaseReader);
			static REL::Relocation<func_t> func{ REL::RelocationID(130524, 2269302) };  // VR: checked
			return func(a_cursor);
		}

		/**
		 * Clears a_cursor's tree path and releases the write lock it holds on its index; a null cursor does nothing.
		 */
		static void ReleaseWriter(Cursor* a_cursor)
		{
			using func_t = decltype(&HandlePolicy::ReleaseWriter);
			static REL::Relocation<func_t> func{ REL::RelocationID(1180816, 2269303) };  // VR: checked
			return func(a_cursor);
		}
	};
	static_assert(std::is_empty_v<HandlePolicy>);
}
