#pragma once

#include "RE/Bethesda/BSResource/AsyncStream.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSResource/Entry.h"
#include "RE/Bethesda/BSResource/GlobalLocations.h"
#include "RE/Bethesda/BSResource/GlobalPaths.h"
#include "RE/Bethesda/BSResource/Location.h"
#include "RE/Bethesda/BSResource/LooseFileStreamBase.h"
#include "RE/Bethesda/BSResource/Stream.h"
#include "RE/Bethesda/BSResource/StreamBase.h"

namespace RE::BSResource
{
	[[nodiscard]] ErrorCode GetOrCreateStream(const char* a_fileName, BSTSmartPointer<Stream>& a_result, bool a_writable = false, Location* a_optionalStart = nullptr);

	inline void RegisterLocation(Location* a_location, std::uint32_t a_priority)
	{
		using func_t = decltype(&RegisterLocation);
		static REL::Relocation<func_t> func{ REL::RelocationID(918408, 2269481) };
		return func(a_location, a_priority);
	}

	/**
	 * Makes a_location answer for one file, whatever other locations have it: later reads of a_path go there.
	 */
	inline void RegisterStreamAt(const char* a_path, Location* a_location)
	{
		using func_t = decltype(&RegisterStreamAt);
		static REL::Relocation<func_t> func{ REL::RelocationID(210839, 2269497) };  // VR: checked
		return func(a_path, a_location);
	}

	/**
	 * True when a_path (relative to Data) is in a registered location, loose or in an archive: the search starts at
	 * a_start, or at the root location for null.
	 */
	[[nodiscard]] inline bool Exists(const char* a_path, Location* a_start = nullptr)
	{
		using func_t = decltype(&Exists);
		static REL::Relocation<func_t> func{ REL::VariantID(1381517, 2269495, 0x1BFCA60) };  // VR: tested
		return func(a_path, a_start);
	}

	/**
	 * a_name from a_prefix's folder ("MESHES\") on: the place in a_name itself where it has that folder, else a_prefix
	 * and a_name, written to a_buffer (a_size bytes).
	 */
	inline const char* PrepareName(char* a_buffer, std::uint32_t a_size, const char* a_name, const char* a_prefix)
	{
		using func_t = decltype(&PrepareName);
		static REL::Relocation<func_t> func{ REL::RelocationID(1053009, 2269474) };  // VR: tested
		return func(a_buffer, a_size, a_name, a_prefix);
	}

	/**
	 * The separator BSResource's paths use: a backslash.
	 */
	[[nodiscard]] inline char QPathSeparator()
	{
		using func_t = decltype(&QPathSeparator);
		static REL::Relocation<func_t> func{ REL::RelocationID(354840, 2269666) };  // VR: tested
		return func();
	}

	/**
	 * Copies the folder of the game's executable, with its trailing backslash, into a_buffer of a_size bytes (the
	 * engine keeps it per thread after the first call).
	 */
	inline void GetModulePath(char* a_buffer, std::uint32_t a_size)
	{
		using func_t = decltype(&GetModulePath);
		static REL::Relocation<func_t> func{ REL::RelocationID(102761, 2269665) };  // VR: tested
		return func(a_buffer, a_size);
	}

	/**
	 * A file's info (size, times) and the location that has it, for a_path relative to Data; the search starts at
	 * a_start, or at the root for null. Returns kNone when found. It searches the location tree only: a file that
	 * is only in an archive (BA2) isn't found, unlike Exists, which asks the archive directory first.
	 */
	[[nodiscard]] inline ErrorCode GetInfoAndLocation(const char* a_path, Info& a_info, Location*& a_location, Location* a_start = nullptr)
	{
		using func_t = decltype(&GetInfoAndLocation);
		static REL::Relocation<func_t> func{ REL::RelocationID(1049953, 2269493) };  // VR: tested
		return func(a_path, a_info, a_location, a_start);
	}

	/**
	 * Opens the file an ID names (ID::GenerateFromPath) through the archive index, for reading. Returns kNone
	 * when a_result holds a stream; loose files aren't looked at.
	 */
	[[nodiscard]] inline ErrorCode GetStream(const ID& a_id, BSTSmartPointer<Stream>& a_result)
	{
		using func_t = decltype(&GetStream);
		static REL::Relocation<func_t> func{ REL::RelocationID(531897, 2269489) };  // VR: tested
		return func(a_id, a_result);
	}
}
