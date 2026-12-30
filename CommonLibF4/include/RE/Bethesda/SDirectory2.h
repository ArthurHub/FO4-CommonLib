#pragma once

#include "RE/Bethesda/Archive2.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSResource/Location.h"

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
		static REL::Relocation<func_t> func{ REL::RelocationID(116713, 2269306) };  // VR: tested
		return func();
	}

	/**
	 * A cursor on the archives' directory, with its write lock.
	 */
	[[nodiscard]] inline Writer GetWriter()
	{
		using func_t = decltype(&GetWriter);
		static REL::Relocation<func_t> func{ REL::RelocationID(728637, 2269307) };  // VR: tested
		return func();
	}

	/**
	 * Moves a_cursor to the file a_id names (ID::GenerateFromPath); false when no archive has it. Loose files aren't
	 * in the directory.
	 */
	[[nodiscard]] inline bool Exists(Cursor& a_cursor, const ID& a_id)
	{
		using func_t = decltype(&Exists);
		static REL::Relocation<func_t> func{ REL::RelocationID(6135, 2269317) };  // VR: tested
		return func(a_cursor, a_id);
	}

	/**
	 * Opens the file a_cursor is on (after Exists) for reading.
	 */
	inline bool Retrieve(Cursor& a_cursor, BSTSmartPointer<Stream>& a_stream)
	{
		using func_t = bool (*)(Cursor&, BSTSmartPointer<Stream>&);
		static REL::Relocation<func_t> func{ REL::RelocationID(1298455, 2269311) };  // VR: tested
		return func(a_cursor, a_stream);
	}

	/**
	 * The same as an AsyncStream. It crashes for a file of an archive the game keeps in memory (the INI's
	 * SResourceArchiveMemoryCacheList: Misc, Shaders, Interface and Materials): those have no async stream.
	 */
	inline bool Retrieve(Cursor& a_cursor, BSTSmartPointer<AsyncStream>& a_stream)
	{
		using func_t = bool (*)(Cursor&, BSTSmartPointer<AsyncStream>&);
		static REL::Relocation<func_t> func{ REL::RelocationID(788223, 2269323) };  // VR: tested
		return func(a_cursor, a_stream);
	}

	/**
	 * Moves a_cursor to a_id, or to the first file after it when no archive has it: the start of a walk with Next. The files of
	 * a folder follow each other. True when an archive has a_id itself.
	 */
	inline bool Goto(Cursor& a_cursor, const ID& a_id)
	{
		using func_t = decltype(&Goto);
		static REL::Relocation<func_t> func{ REL::RelocationID(1164067, 2269314) };  // VR: tested
		return func(a_cursor, a_id);
	}

	/**
	 * Moves a_cursor to the next file, puts its ID into a_id and opens it. False at the end of the directory.
	 */
	[[nodiscard]] inline bool Next(Cursor& a_cursor, ID& a_id, BSTSmartPointer<Stream>& a_stream)
	{
		using func_t = decltype(&Next);
		static REL::Relocation<func_t> func{ REL::RelocationID(365910, 2269316) };  // VR: tested
		return func(a_cursor, a_id, a_stream);
	}

	/**
	 * Lists the files the archives have in a_from's folder in a_to's folder too, with a_extensionOnly those of one extension.
	 * Only the IDs' folders count. Takes the locks itself, so hold no cursor.
	 */
	inline void ReplicateDirTo(const ID& a_from, const ID& a_to, bool a_extensionOnly, std::uint32_t a_extension)
	{
		using func_t = decltype(&ReplicateDirTo);
		static REL::Relocation<func_t> func{ REL::RelocationID(338420, 2269319) };  // VR: tested
		return func(a_from, a_to, a_extensionOnly, a_extension);
	}

	/**
	 * Lists the file a_writer is on under a_id too. a_writer stands on the new entry then.
	 */
	inline void ReplicateTo(const Writer& a_writer, const ID& a_id)
	{
		using func_t = decltype(&ReplicateTo);
		static REL::Relocation<func_t> func{ REL::RelocationID(873417, 2269310) };  // VR: checked
		return func(a_writer, a_id);
	}

	/**
	 * The size in bytes of the file a_cursor is on, unpacked; a loose file's is asked of its location. 0 past the
	 * end.
	 */
	[[nodiscard]] inline std::uint32_t QSize(Cursor& a_cursor)
	{
		using func_t = decltype(&QSize);
		static REL::Relocation<func_t> func{ REL::VariantID(963665, 2269318, 0x1BF14E0) };  // VR: checked
		return func(a_cursor);
	}

	/**
	 * Lists a loose file in the archives' directory, or puts it in the place of an archive's: a_location opens it
	 * by a_name.
	 */
	inline void Register(const Writer& a_writer, const ID& a_id, const BSFixedString& a_name, Location* a_location)
	{
		using func_t = decltype(&Register);
		static REL::Relocation<func_t> func{ REL::VariantID(1325822, 2269309, 0x1BF0CD0) };  // VR: checked
		return func(a_writer, a_id, a_name, a_location);
	}
}
