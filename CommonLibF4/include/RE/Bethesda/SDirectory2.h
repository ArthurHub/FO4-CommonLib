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
			static REL::Relocation<func_t> func{ REL::RelocationID(130524, 2269302) };  // VR: tested
			return func(a_cursor);
		}

		/**
		 * Clears a_cursor's tree path and releases the write lock it holds on its index; a null cursor does nothing.
		 */
		static void ReleaseWriter(Cursor* a_cursor)
		{
			using func_t = decltype(&HandlePolicy::ReleaseWriter);
			static REL::Relocation<func_t> func{ REL::RelocationID(1180816, 2269303) };  // VR: tested
			return func(a_cursor);
		}
	};
	static_assert(std::is_empty_v<HandlePolicy>);

	/**
	 * An index cursor GetReader or GetWriter lent: it holds the archive directory's lock until it is destroyed. Copying
	 * would release it twice, so it only moves.
	 */
	template <void (*Release)(Cursor*)>
	class CursorPtr
	{
	public:
		CursorPtr() = default;
		CursorPtr(CursorPtr&& a_rhs) noexcept :
			cursor(std::exchange(a_rhs.cursor, nullptr))
		{}
		~CursorPtr() { Release(cursor); }

		CursorPtr& operator=(CursorPtr&& a_rhs) noexcept
		{
			std::swap(cursor, a_rhs.cursor);
			return *this;
		}

		[[nodiscard]] Cursor& operator*() const noexcept { return *cursor; }
		[[nodiscard]] Cursor* operator->() const noexcept { return cursor; }

		// members
		Cursor* cursor{ nullptr };  // 0
	};

	using Reader = CursorPtr<&HandlePolicy::ReleaseReader>;
	using Writer = CursorPtr<&HandlePolicy::ReleaseWriter>;
	static_assert(sizeof(Reader) == 0x8);

	/**
	 * A cursor on the archives' directory, with its read lock. Release it soon: loads on other threads wait.
	 */
	[[nodiscard]] inline Reader GetReader()
	{
		using func_t = decltype(&GetReader);
		static REL::Relocation<func_t> func{ REL::RelocationID(116713, 2269306) };  // VR: checked
		return func();
	}

	/**
	 * A cursor on the archives' directory, with its write lock.
	 */
	[[nodiscard]] inline Writer GetWriter()
	{
		using func_t = decltype(&GetWriter);
		static REL::Relocation<func_t> func{ REL::RelocationID(728637, 2269307) };  // VR: checked
		return func();
	}

	/**
	 * Moves a_cursor to the file a_id names (ID::GenerateFromPath); false when no archive has it. Loose files aren't
	 * in the directory.
	 */
	[[nodiscard]] inline bool Exists(Cursor& a_cursor, const ID& a_id)
	{
		using func_t = decltype(&Exists);
		static REL::Relocation<func_t> func{ REL::RelocationID(6135, 2269317) };  // VR: checked
		return func(a_cursor, a_id);
	}

	/**
	 * Opens the file a_cursor is on (after Exists) for reading.
	 */
	inline bool Retrieve(Cursor& a_cursor, BSTSmartPointer<Stream>& a_stream)
	{
		using func_t = bool (*)(Cursor&, BSTSmartPointer<Stream>&);
		static REL::Relocation<func_t> func{ REL::RelocationID(1298455, 2269311) };  // VR: checked
		return func(a_cursor, a_stream);
	}

	/**
	 * The same as an AsyncStream.
	 */
	inline bool Retrieve(Cursor& a_cursor, BSTSmartPointer<AsyncStream>& a_stream)
	{
		using func_t = bool (*)(Cursor&, BSTSmartPointer<AsyncStream>&);
		static REL::Relocation<func_t> func{ REL::RelocationID(788223, 2269323) };  // VR: checked
		return func(a_cursor, a_stream);
	}
}
