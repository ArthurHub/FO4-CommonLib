#include "REL/Relocation.h"

#include "REX/W32/KERNEL32.h"

namespace REL
{
	namespace
	{
		/**
		 * Ends the process with a message. One with no game (NO_GAME) has nobody to close a message box: it ends with the
		 * message on stderr.
		 */
		[[noreturn]] void stop(const std::string& a_message, const std::source_location& a_where) noexcept
		{
			if (NO_GAME) {
				std::fprintf(stderr, "%s(%u): %s\nNo game in this process (REL::NO_GAME): a RelocationID or a flat ID has no address in it.\n", a_where.file_name(), static_cast<unsigned>(a_where.line()), a_message.c_str());
				std::_Exit(EXIT_FAILURE);
			}
			stl::report_and_fail(a_message, a_where);
		}
	}

	namespace detail
	{
		/**
		 * The message of a use of an address the running game lacks: a_binding is the function that declares it, empty for
		 * one declared outside any.
		 */
		std::string no_address_message(std::string_view a_binding, std::string_view a_gameVersion)
		{
			return std::format(
				"This version of the game has no address for something this plugin uses{}.\n"
				"This means this script extender plugin does not support this version of the game yet.\n"
				"Game version: {}"sv,
				a_binding.empty() ? ""s : std::format(" ({})"sv, a_binding), a_gameVersion);
		}

		/**
		 * Stops the plugin at the use of an address the running game lacks, naming the binding declared at a_where.
		 */
		void fail_no_address(const std::source_location& a_where) noexcept
		{
			stop(no_address_message(a_where.function_name(), Module::get().version().string()), a_where);
		}

		/**
		 * Stops the plugin before it writes to a place in the first 64 KiB, which Windows never maps: the address of
		 * something the running game lacks (0), or an offset added to it.
		 */
		void check_destination(std::uintptr_t a_dst) noexcept
		{
			if (a_dst < 0x10000) [[unlikely]] {
				stop(
					std::format(
						"This version of the game has no address for something this plugin writes to (0x{:X}).\n"
						"This means this script extender plugin does not support this version of the game yet.\n"
						"Game version: {}"sv,
						a_dst, Module::get().version().string()),
					std::source_location::current());
			}
		}
	}

	void safe_write(std::uintptr_t a_dst, const void* a_src, std::size_t a_count)
	{
		if (a_count) {  // no bytes are no write: a patch site the game lacks has none
			detail::check_destination(a_dst);
		}

		std::uint32_t old{ 0 };
		bool          success = REX::W32::VirtualProtect(
            reinterpret_cast<void*>(a_dst), a_count, REX::W32::PAGE_EXECUTE_READWRITE, std::addressof(old));
		if (success) {
			std::memcpy(reinterpret_cast<void*>(a_dst), a_src, a_count);
			success = REX::W32::VirtualProtect(
				reinterpret_cast<void*>(a_dst), a_count, old, std::addressof(old));
		}

		assert(success);
	}

	void safe_fill(std::uintptr_t a_dst, std::uint8_t a_value, std::size_t a_count)
	{
		if (a_count) {  // no bytes are no write: a patch site the game lacks has none
			detail::check_destination(a_dst);
		}

		std::uint32_t old{ 0 };
		bool          success = REX::W32::VirtualProtect(
            reinterpret_cast<void*>(a_dst), a_count, REX::W32::PAGE_EXECUTE_READWRITE, std::addressof(old));
		if (success) {
			std::fill_n(reinterpret_cast<std::uint8_t*>(a_dst), a_count, a_value);
			success = REX::W32::VirtualProtect(
				reinterpret_cast<void*>(a_dst), a_count, old, std::addressof(old));
		}

		assert(success);
	}
}
