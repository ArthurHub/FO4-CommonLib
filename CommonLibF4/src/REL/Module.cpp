#include "REL/Module.h"

#include "REX/W32/KERNEL32.h"

// CMake defines it from the project version; other builds fall back.
#ifndef COMMONLIB_VERSION
#	define COMMONLIB_VERSION "unknown"
#endif

namespace REL
{
	namespace
	{
		/**
		 * The license notice carried by every binary that links this library, found with `strings` or a disassembler.
		 * The constructor passes it to OutputDebugStringA: referenced code keeps it, where /OPT:REF would strip an unused constant.
		 */
		constexpr auto LICENSE_NOTICE = "CommonLibF4 " COMMONLIB_VERSION " (statically linked) is licensed under GPL-3.0-or-later with a Modding Exception.";
	}

	Module::Module()
	{
		REX::W32::OutputDebugStringA(LICENSE_NOTICE);

		if (NO_GAME) {
			// larger than the game's image, and only reserved: every address in it faults when it is used
			constexpr std::size_t size = 0x10000000;
			_version = no_game_version();
			_runtime = runtime_of(_version);
			_filename = RUNTIMES[_runtime == Runtime::VR ? 0 : 1];
			_filePath = _filename;
			_base = reinterpret_cast<std::uintptr_t>(REX::W32::VirtualAlloc(nullptr, size, REX::W32::MEM_RESERVE, REX::W32::PAGE_NOACCESS));
			_natvis = _base;
			return;
		}

		const auto getFilename = [&]() {
			return REX::W32::GetEnvironmentVariableW(
				ENVIRONMENT.data(),
				_filename.data(),
				static_cast<std::uint32_t>(_filename.size()));
		};

		auto  sz = _filename.size();
		void* handle = nullptr;
		_filename.resize(getFilename());
		if (_filename.empty() || _filename.size() != sz) {
			for (auto& runtime : RUNTIMES) {
				_filename = runtime;
				handle = REX::W32::GetModuleHandleW(_filename.c_str());
				if (handle) {
					break;
				}
			}
		}
		_filePath = _filename;
		if (!handle) {
			stl::report_and_fail(
				std::format(
					"Failed to obtain module handle for: \"{0}\"."
					"You have likely renamed the executable to something unexpected. "
					"Renaming the executable back to \"{0}\" may resolve the issue."sv,
					stl::utf16_to_utf8(_filename).value_or("<unicode conversion error>"s)));
		}

		_base = reinterpret_cast<std::uintptr_t>(handle);
		_natvis = _base;

		load_version();
		load_segments();
	}

	/**
	 * The runtime a game of this version is.
	 */
	Module::Runtime Module::runtime_of(const Version& a_version) noexcept
	{
		switch (a_version[1]) {
		case 2:  // search for 2 in 1.2.72.0
			return Runtime::VR;
		case 11:  // 1.11.x
			return Runtime::AE;
		default:
			return (a_version[2] > 163) ? Runtime::NG : Runtime::F4;
		}
	}

	/**
	 * The version a process with no game pretends to be, see NO_GAME. One the build has no runtime for ends the process
	 * with a line on stderr: its tests would run as another game than the one they were started for.
	 */
	Version Module::no_game_version()
	{
		constexpr auto                   variable = "COMMONLIB_NO_GAME_VERSION";
		constexpr std::array<Runtime, 4> built{
#ifdef ENABLE_FALLOUT_VR
			Runtime::VR,
#endif
#ifdef ENABLE_FALLOUT_F4
			Runtime::F4,
#endif
#ifdef ENABLE_FALLOUT_NG
			Runtime::NG,
#endif
#ifdef ENABLE_FALLOUT_AE
			Runtime::AE,
#endif
		};

		std::array<char, 32> text{};
		const auto           length = REX::W32::GetEnvironmentVariableA(variable, text.data(), static_cast<std::uint32_t>(text.size()));
		if (length == 0) {
			switch (built.front()) {
			case Runtime::VR:
				return Version{ 1, 2, 72 };
			case Runtime::F4:
				return Version{ 1, 10, 163 };
			default:
				return Version{ 1, 10, 984 };
			}
		}

		if (length < text.size()) {
			try {
				const Version version{ std::string_view{ text.data(), length } };
				if (std::ranges::contains(built, runtime_of(version))) {
					return version;
				}
			} catch (const std::invalid_argument&) {  // not a version: the message below
			}
		}
		std::fprintf(stderr, "%s is \"%s\", which is no game version this build supports\n", variable, text.data());
		std::_Exit(EXIT_FAILURE);
	}

	void Module::load_version()
	{
		const auto version = GetFileVersion(_filename);
		if (version) {
			_version = *version;
			_runtime = runtime_of(_version);
			return;
		}
		stl::report_and_error(
			std::format(
				"Failed to obtain file version info for: {}\n"
				"Please contact the author of this script extender plugin for further assistance."sv,
				stl::utf16_to_utf8(_filename).value_or("<unicode conversion error>"s)));
	}

	void Module::load_segments()
	{
		const auto dosHeader = reinterpret_cast<const REX::W32::IMAGE_DOS_HEADER*>(_base);
		const auto ntHeader = stl::adjust_pointer<REX::W32::IMAGE_NT_HEADERS64>(dosHeader, dosHeader->lfanew);
		const auto sections = REX::W32::IMAGE_FIRST_SECTION(ntHeader);
		const auto size = std::min<std::size_t>(ntHeader->fileHeader.sectionCount, _segments.size());
		for (std::size_t i = 0; i < size; ++i) {
			const auto& section = sections[i];
			const auto  it = std::find_if(SEGMENTS.begin(), SEGMENTS.end(), [&](auto&& a_elem) {
                constexpr auto size = std::extent_v<decltype(section.name)>;
                const auto     len = std::min(a_elem.size(), size);
                return std::memcmp(a_elem.data(), section.name, len) == 0;
            });
			if (it != SEGMENTS.end()) {
				const auto idx = static_cast<std::size_t>(std::distance(SEGMENTS.begin(), it));
				_segments[idx] = Segment{ _base, _base + section.virtualAddress, section.virtualSize };
			}
		}
	}
}
