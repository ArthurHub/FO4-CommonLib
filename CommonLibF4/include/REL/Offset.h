#pragma once

#include "REL/Module.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <span>
#include <string_view>

namespace REL
{
	class Offset
	{
	public:
		constexpr Offset() noexcept = default;

		explicit constexpr Offset(std::size_t a_offset) noexcept :
			_offset(a_offset)
		{}

		constexpr Offset& operator=(std::size_t a_offset) noexcept
		{
			_offset = a_offset;
			return *this;
		}

		[[nodiscard]] std::uintptr_t        address() const { return base() + offset(); }
		[[nodiscard]] constexpr std::size_t offset() const noexcept { return _offset; }

	private:
		[[nodiscard]] static std::uintptr_t base() { return Module::get().base(); }

		std::size_t _offset{ 0 };
	};

	/**
	 * An offset in each runtime. On 1.11.x (AE) it is the NG offset unless the fourth argument gives its own.
	 */
	class VariantOffset
	{
	public:
		constexpr VariantOffset() noexcept = default;

		explicit constexpr VariantOffset(
			std::size_t a_f4Offset,
			std::size_t a_ngOffset,
			std::size_t a_vrOffset) noexcept :
			VariantOffset(a_f4Offset, a_ngOffset, a_vrOffset, a_ngOffset)
		{}

		explicit constexpr VariantOffset(
			[[maybe_unused]] std::size_t a_f4Offset,
			[[maybe_unused]] std::size_t a_ngOffset,
			[[maybe_unused]] std::size_t a_vrOffset,
			[[maybe_unused]] std::size_t a_aeOffset) noexcept
		{
#ifdef ENABLE_FALLOUT_F4
			_f4Offset = a_f4Offset;
#endif
#ifdef ENABLE_FALLOUT_NG
			_ngOffset = a_ngOffset;
#endif
#ifdef ENABLE_FALLOUT_AE
			_aeOffset = a_aeOffset;
#endif
#ifdef ENABLE_FALLOUT_VR
			_vrOffset = a_vrOffset;
#endif
		}

		[[nodiscard]] std::uintptr_t address() const
		{
			auto thisOffset = offset();
			return thisOffset ? base() + thisOffset : 0;
		}

		[[nodiscard]] FALLOUT_REL std::size_t offset() const noexcept
		{
			switch (Module::GetRuntime()) {
#ifdef ENABLE_FALLOUT_NG
			case Module::Runtime::NG:
				return _ngOffset;
#endif
#ifdef ENABLE_FALLOUT_AE
			case Module::Runtime::AE:
				return _aeOffset;
#endif
#ifdef ENABLE_FALLOUT_F4
			case Module::Runtime::F4:
				return _f4Offset;
#endif
#ifdef ENABLE_FALLOUT_VR
			case Module::Runtime::VR:
				return _vrOffset;
#endif
			default:
				return 0;
			}
		}

		[[nodiscard]] FALLOUT_REL explicit operator Offset() const noexcept { return Offset(offset()); }

	private:
		[[nodiscard]] static std::uintptr_t base() { return Module::get().base(); }

#ifdef ENABLE_FALLOUT_F4
		std::size_t _f4Offset{ 0 };
#endif
#ifdef ENABLE_FALLOUT_NG
		std::size_t _ngOffset{ 0 };
#endif
#ifdef ENABLE_FALLOUT_AE
		std::size_t _aeOffset{ 0 };
#endif
#ifdef ENABLE_FALLOUT_VR
		std::size_t _vrOffset{ 0 };
#endif
	};

	/**
	 * The bytes a site holds on each runtime, written as hex text ("84 C0 74 1E"): the builds differ in rip-relative
	 * displacements, registers and jump sizes, so each runtime has its own, and their counts can differ. On 1.11.x (AE)
	 * they are 1.10.984's unless the fourth argument gives their own. Empty where the runtime has no site. Text that
	 * isn't bytes, or is more than MAX_SIZE of them, stops the build. It is a range of the running game's bytes, so it
	 * converts to a std::span of them, which lives as long as it does.
	 */
	class VariantBytes
	{
	public:
		static constexpr std::size_t MAX_SIZE = 64;

		constexpr VariantBytes() noexcept = default;

		consteval VariantBytes(std::string_view a_f4, std::string_view a_ng, std::string_view a_vr) :
			VariantBytes(a_f4, a_ng, a_vr, a_ng)
		{}

		consteval VariantBytes(
			[[maybe_unused]] std::string_view a_f4,
			[[maybe_unused]] std::string_view a_ng,
			[[maybe_unused]] std::string_view a_vr,
			[[maybe_unused]] std::string_view a_ae)
		{
			if (!IsBytes(a_f4) || !IsBytes(a_ng) || !IsBytes(a_vr) || !IsBytes(a_ae)) {
				NotBytes();
			}
#ifdef ENABLE_FALLOUT_F4
			_f4 = Bytes(a_f4);
#endif
#ifdef ENABLE_FALLOUT_NG
			_ng = Bytes(a_ng);
#endif
#ifdef ENABLE_FALLOUT_AE
			_ae = Bytes(a_ae);
#endif
#ifdef ENABLE_FALLOUT_VR
			_vr = Bytes(a_vr);
#endif
		}

		/**
		 * The same bytes on every runtime. More than MAX_SIZE of them stop the build, or the plugin when it is made as
		 * the plugin runs. It has no text().
		 */
		explicit constexpr VariantBytes([[maybe_unused]] std::span<const std::uint8_t> a_everywhere)
		{
			if (a_everywhere.size() > MAX_SIZE) {
				stl::report_and_fail("REL::VariantBytes takes 64 bytes at most"sv);
			}
#ifdef ENABLE_FALLOUT_F4
			_f4 = Bytes(a_everywhere);
#endif
#ifdef ENABLE_FALLOUT_NG
			_ng = Bytes(a_everywhere);
#endif
#ifdef ENABLE_FALLOUT_AE
			_ae = Bytes(a_everywhere);
#endif
#ifdef ENABLE_FALLOUT_VR
			_vr = Bytes(a_everywhere);
#endif
		}

		/**
		 * The running game's bytes as hex text; empty where it has no site.
		 */
		[[nodiscard]] std::string_view text() const noexcept { return here().text; }

		[[nodiscard]] std::size_t         size() const noexcept { return here().size; }
		[[nodiscard]] bool                empty() const noexcept { return size() == 0; }
		[[nodiscard]] const std::uint8_t* data() const noexcept { return here().values.data(); }
		[[nodiscard]] const std::uint8_t* begin() const noexcept { return data(); }
		[[nodiscard]] const std::uint8_t* end() const noexcept { return data() + size(); }

		/**
		 * The running game's byte at a_index (below size()).
		 */
		[[nodiscard]] std::uint8_t operator[](std::size_t a_index) const noexcept { return data()[a_index]; }

		/**
		 * Whether the size() bytes at a_address are these: false where the runtime has none.
		 */
		[[nodiscard]] bool Matches(std::uintptr_t a_address) const noexcept
		{
			return a_address && !empty() && std::memcmp(reinterpret_cast<const void*>(a_address), data(), size()) == 0;  // NOLINT(performance-no-int-to-ptr)
		}

	private:
		static constexpr std::uint8_t Nibble(char a_digit) noexcept
		{
			return static_cast<std::uint8_t>(a_digit <= '9' ? a_digit - '0' : (a_digit | 0x20) - 'a' + 10);
		}

		/**
		 * One runtime's bytes. The text is only there when they were written as text.
		 */
		struct Bytes
		{
			constexpr Bytes() noexcept = default;

			explicit constexpr Bytes(std::string_view a_text) noexcept :
				size((a_text.size() + 1) / 3), text(a_text)
			{
				for (std::size_t i = 0; i < size; ++i) {
					values[i] = static_cast<std::uint8_t>(Nibble(a_text[i * 3]) << 4 | Nibble(a_text[i * 3 + 1]));
				}
			}

			explicit constexpr Bytes(std::span<const std::uint8_t> a_bytes) noexcept :
				size(a_bytes.size())
			{
				std::ranges::copy(a_bytes, values.begin());
			}

			// members
			std::array<std::uint8_t, MAX_SIZE> values{};
			std::size_t                        size{ 0 };
			std::string_view                   text;
		};

		/**
		 * The running game's bytes.
		 */
		[[nodiscard]] const Bytes& here() const noexcept
		{
			static constexpr Bytes none;
			switch (Module::GetRuntime()) {
#ifdef ENABLE_FALLOUT_NG
			case Module::Runtime::NG:
				return _ng;
#endif
#ifdef ENABLE_FALLOUT_AE
			case Module::Runtime::AE:
				return _ae;
#endif
#ifdef ENABLE_FALLOUT_F4
			case Module::Runtime::F4:
				return _f4;
#endif
#ifdef ENABLE_FALLOUT_VR
			case Module::Runtime::VR:
				return _vr;
#endif
			default:
				return none;
			}
		}

		static constexpr bool IsDigit(char a_char) noexcept
		{
			return (a_char >= '0' && a_char <= '9') || (a_char >= 'A' && a_char <= 'F') || (a_char >= 'a' && a_char <= 'f');
		}

		/**
		 * Empty, or two hex digits per byte with one space between bytes, for at most MAX_SIZE bytes.
		 */
		static constexpr bool IsBytes(std::string_view a_text) noexcept
		{
			if (a_text.empty()) {
				return true;
			}
			if (a_text.size() % 3 != 2 || a_text.size() >= MAX_SIZE * 3) {
				return false;
			}
			for (std::size_t i = 0; i < a_text.size(); ++i) {
				if (i % 3 == 2 ? a_text[i] != ' ' : !IsDigit(a_text[i])) {
					return false;
				}
			}
			return true;
		}

		/**
		 * Not constexpr: reached only by text IsBytes refuses, where it makes the constant evaluation fail.
		 */
		static void NotBytes() noexcept {}

#ifdef ENABLE_FALLOUT_F4
		Bytes _f4;
#endif
#ifdef ENABLE_FALLOUT_NG
		Bytes _ng;
#endif
#ifdef ENABLE_FALLOUT_AE
		Bytes _ae;
#endif
#ifdef ENABLE_FALLOUT_VR
		Bytes _vr;
#endif
	};
}
