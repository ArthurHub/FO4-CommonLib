#pragma once

#include "REL/IDDB.h"
#include "REL/Module.h"

namespace REL
{
	class ID
	{
	public:
		constexpr ID() noexcept = default;

		explicit constexpr ID(std::uint64_t a_id) noexcept :
			_id(a_id)
		{}

		constexpr ID& operator=(std::uint64_t a_id) noexcept
		{
			_id = a_id;
			return *this;
		}

		[[nodiscard]] std::uintptr_t          address() const { return base() + offset(); }
		[[nodiscard]] constexpr std::uint64_t id() const noexcept { return _id; }
		[[nodiscard]] std::size_t             offset() const { return IDDB::get().id2offset(_id); }

	private:
		[[nodiscard]] static std::uintptr_t base() { return Module::get().base(); }

		std::uint64_t _id{ static_cast<std::uint64_t>(-1) };
	};

	/**
	 * An address by its Address Library ID in each runtime. 1.11.x (AE) keeps most of 1.10.980's IDs, so its ID is the
	 * NG one unless the fourth argument gives the ID 1.11.x moved the address to.
	 */
	class RelocationID
	{
	public:
		constexpr RelocationID() noexcept = default;

		explicit constexpr RelocationID(
			[[maybe_unused]] std::uint64_t a_f4ID,
			[[maybe_unused]] std::uint64_t a_ngID) noexcept
		{
#ifdef ENABLE_FALLOUT_F4
			_f4ID = a_f4ID;
#endif
#ifdef ENABLE_FALLOUT_NG
			_ngID = a_ngID;
#endif
#ifdef ENABLE_FALLOUT_AE
			_aeID = a_ngID;
#endif
#ifdef ENABLE_FALLOUT_VR
			_vrID = a_f4ID;
#endif
		}

		explicit constexpr RelocationID(
			std::uint64_t a_f4ID,
			std::uint64_t a_ngID,
			std::uint64_t a_vrID) noexcept :
			RelocationID(a_f4ID, a_ngID, a_vrID, a_ngID)
		{}

		explicit constexpr RelocationID(
			[[maybe_unused]] std::uint64_t a_f4ID,
			[[maybe_unused]] std::uint64_t a_ngID,
			[[maybe_unused]] std::uint64_t a_vrID,
			[[maybe_unused]] std::uint64_t a_aeID) noexcept
		{
#ifdef ENABLE_FALLOUT_F4
			_f4ID = a_f4ID;
#endif
#ifdef ENABLE_FALLOUT_NG
			_ngID = a_ngID;
#endif
#ifdef ENABLE_FALLOUT_AE
			_aeID = a_aeID;
#endif
#ifdef ENABLE_FALLOUT_VR
			_vrID = a_vrID;
#endif
		}

		[[nodiscard]] std::uintptr_t address() const
		{
			auto thisOffset = offset();
			return thisOffset ? base() + offset() : 0;
		}

		[[nodiscard]] std::size_t offset() const
		{
			auto thisID = id();
			if (!thisID && !NO_GAME && !Module::IsVR()) {
				// flat: 0 is no ID of this runtime, and its address 0 would be called or read
				failNoID();
			}
			return thisID ? IDDB::get().id2offset(thisID) : 0;
		}

		[[nodiscard]] FALLOUT_REL std::uint64_t id() const noexcept
		{
			switch (Module::GetRuntime()) {
#ifdef ENABLE_FALLOUT_NG
			case Module::Runtime::NG:
				return _ngID;
#endif
#ifdef ENABLE_FALLOUT_AE
			case Module::Runtime::AE:
				return _aeID;
#endif
#ifdef ENABLE_FALLOUT_F4
			case Module::Runtime::F4:
				return _f4ID;
#endif
#ifdef ENABLE_FALLOUT_VR
			case Module::Runtime::VR:
				return _vrID;
#endif
			default:
				return 0;
			}
		}

		[[nodiscard]] FALLOUT_REL explicit operator ID() const noexcept
		{
			return ID(id());
		}

	private:
		[[nodiscard]] static std::uintptr_t base() { return Module::get().base(); }

		// Stops the plugin, naming the ID it has on 1.10.163, when the running game has none: called in place of the
		// address 0, which would crash with no word of why.
		[[noreturn]] void failNoID() const
		{
			std::uint64_t f4ID = 0;
#ifdef ENABLE_FALLOUT_F4
			f4ID = _f4ID;
#endif
			stl::report_and_fail(std::format(
				"An address this plugin uses has no address library id for this version of the game (its 1.10.163 id is {}).\n"
				"This means this script extender plugin does not support this version of the game yet.\n"
				"Game version: {}"sv,
				f4ID, Module::get().version().string()));
		}

#ifdef ENABLE_FALLOUT_F4
		std::uint64_t _f4ID{ 0 };
#endif
#ifdef ENABLE_FALLOUT_NG
		std::uint64_t _ngID{ 0 };
#endif
#ifdef ENABLE_FALLOUT_AE
		std::uint64_t _aeID{ 0 };
#endif
#ifdef ENABLE_FALLOUT_VR
		std::uint64_t _vrID{ 0 };
#endif
	};

	/**
	 * An address by its Address Library ID on flat and its offset in VR. On 1.11.x (AE) it is the NG ID unless the
	 * fourth argument gives the ID 1.11.x moved the address to.
	 */
	class VariantID
	{
	public:
		constexpr VariantID() noexcept = default;

		explicit constexpr VariantID(
			std::uint64_t a_f4ID,
			std::uint64_t a_ngID,
			std::uint64_t a_vrOffset) noexcept :
			VariantID(a_f4ID, a_ngID, a_vrOffset, a_ngID)
		{}

		explicit constexpr VariantID(
			[[maybe_unused]] std::uint64_t a_f4ID,
			[[maybe_unused]] std::uint64_t a_ngID,
			[[maybe_unused]] std::uint64_t a_vrOffset,
			[[maybe_unused]] std::uint64_t a_aeID) noexcept
		{
#ifdef ENABLE_FALLOUT_F4
			_f4ID = a_f4ID;
#endif
#ifdef ENABLE_FALLOUT_NG
			_ngID = a_ngID;
#endif
#ifdef ENABLE_FALLOUT_AE
			_aeID = a_aeID;
#endif
#ifdef ENABLE_FALLOUT_VR
			_vrOffset = a_vrOffset;
#endif
		}

		[[nodiscard]] std::uintptr_t address() const
		{
			auto thisOffset = offset();
			return thisOffset ? base() + offset() : 0;
		}

		[[nodiscard]] std::size_t offset() const
		{
#ifdef ENABLE_FALLOUT_VR
			if (Module::IsVR()) {
				return _vrOffset;
			}
#endif
			const auto thisID = id();
			return thisID ? IDDB::get().id2offset(thisID) : 0;
		}

		/**
		 * The running flat game's ID, 0 where it has none. Always 0 on VR, which has an offset instead.
		 */
		[[nodiscard]] FALLOUT_REL std::uint64_t id() const noexcept
		{
			switch (Module::GetRuntime()) {
#ifdef ENABLE_FALLOUT_NG
			case Module::Runtime::NG:
				return _ngID;
#endif
#ifdef ENABLE_FALLOUT_AE
			case Module::Runtime::AE:
				return _aeID;
#endif
#ifdef ENABLE_FALLOUT_F4
			case Module::Runtime::F4:
				return _f4ID;
#endif
			default:
				return 0;
			}
		}

	private:
		[[nodiscard]] static std::uintptr_t base() { return Module::get().base(); }

#ifdef ENABLE_FALLOUT_F4
		std::uint64_t _f4ID{ 0 };
#endif
#ifdef ENABLE_FALLOUT_NG
		std::uint64_t _ngID{ 0 };
#endif
#ifdef ENABLE_FALLOUT_AE
		std::uint64_t _aeID{ 0 };
#endif
#ifdef ENABLE_FALLOUT_VR
		std::uint64_t _vrOffset{ 0 };
#endif
	};
}
