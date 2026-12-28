#pragma once

#include "REL/Segment.h"
#include "REL/Version.h"

namespace REL
{
	/**
	 * Whether the process runs with no game in it: Module then has a base that is only reserved address space
	 * and IDDB has every ID at offset 0. An ID or offset resolves, and using its address is an access violation; a
	 * RelocationID, or a VariantID on flat, has address 0, and using it ends the process with a line on stderr.
	 * It is false in src/REL/NoGame.cpp, alone in that file so the linker takes it from the library only when the
	 * executable does not define it. An executable of unit tests defines it true in one of its own sources.
	 *
	 * Such a process pretends to be the game version its environment names in COMMONLIB_NO_GAME_VERSION ("1.11.240"),
	 * one of a runtime the build has, for as long as it runs. Without the variable it is VR where the build has it, else
	 * the oldest flat game it has, whose offsets the members are declared at.
	 */
	extern const bool NO_GAME;

	class Module
	{
	public:
		Module(const Module&) = delete;
		Module(Module&&) = delete;

		Module& operator=(const Module&) = delete;
		Module& operator=(Module&&) = delete;

		/**
		 * Identifies a FALLOUT runtime.
		 */
		enum class Runtime : uint8_t
		{
			Unknown = 0,

			/**
			 * The FALLOUT runtime is a post-Next Generation Update FALLOUT release (version 1.10.980 and later).
			 */
			NG = 1 << 0,

			/**
			 * The FALLOUT runtime is a pre-Next Generation Update FALLOUT release (version 1.10.163 and prior).
			 */
			F4 = 1 << 1,

			/**
			 * The FALLOUT runtime is FALLOUT VR.
			 */
			VR = 1 << 2,

			/**
			 * The FALLOUT runtime is a 1.11.x FALLOUT release (Anniversary Edition, 1.11.137 and later). It is a Next
			 * Generation runtime too: IsNG() is true on it, and an address takes its NG ID unless it gives one for AE.
			 */
			AE = 1 << 3
		};
		[[nodiscard]] static Module& get()
		{
			static Module singleton;
			return singleton;
		}

		[[nodiscard]] constexpr std::uintptr_t base() const noexcept { return _base; }
		[[nodiscard]] stl::zwstring            filename() const noexcept { return _filename; }
		[[nodiscard]] stl::zwstring            filePath() const noexcept { return _filePath; }
		[[nodiscard]] constexpr Segment        segment(Segment::Name a_segment) const noexcept { return _segments[a_segment]; }
		[[nodiscard]] constexpr Version        version() const noexcept { return _version; }

		[[nodiscard]] REX::W32::HMODULE pointer() const noexcept { return reinterpret_cast<REX::W32::HMODULE>(base()); }

		template <class T>
		[[nodiscard]] T* pointer() const noexcept
		{
			return static_cast<T*>(pointer());
		}

		/**
         * Get the type of runtime the currently-loaded FALLOUT module is.
         */
		[[nodiscard]] static FALLOUT_REL Runtime GetRuntime() noexcept
		{
#if (!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_VR))
			return Runtime::F4;
#elif (!defined(ENABLE_FALLOUT_F4) && !defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_AE))
			return Runtime::NG;
#elif (!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4))
			return Runtime::VR;
#else
			return get()._runtime;
#endif
		}

		/**
		 * Returns whether the current FALLOUT runtime is a post-Nextgen Update Fallout release: 1.10.980 and later,
		 * 1.11.x among them.
		 */
		[[nodiscard]] static FALLOUT_REL bool IsNG() noexcept
		{
			return GetRuntime() == Runtime::NG || GetRuntime() == Runtime::AE;
		}

		/**
		 * Returns whether the current FALLOUT runtime is a 1.11.x Fallout release, for the few places that differ
		 * from 1.10.980 and later.
		 */
		[[nodiscard]] static FALLOUT_REL bool IsAE() noexcept
		{
			return GetRuntime() == Runtime::AE;
		}

		/**
         * Returns whether the current FALLOUT runtime is a pre-Nextgen Update Fallout release.
         */
		[[nodiscard]] static FALLOUT_REL bool IsF4() noexcept
		{
			return GetRuntime() == Runtime::F4;
		}

		/**
         * Returns whether the current FALLOUT runtime is a FALLOUT VR release.
         */
		[[nodiscard]] static FALLOUT_REL_VR bool IsVR() noexcept
		{
#if !defined(ENABLE_FALLOUT_VR)
			return false;
#elif !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
			return true;
#else
			return GetRuntime() == Runtime::VR;
#endif
		}

	private:
		Module();
		~Module() noexcept = default;

		[[nodiscard]] static Runtime runtime_of(const Version& a_version) noexcept;
		[[nodiscard]] static Version no_game_version();

		void load_segments();
		void load_version();

		static constexpr auto ENVIRONMENT = L"F4SE_RUNTIME"sv;

		static constexpr std::array<std::wstring_view, 2> RUNTIMES{ { L"Fallout4VR.exe",
			L"Fallout4.exe" } };

		void clear();

		static constexpr std::array SEGMENTS{
			".text"sv,
			".interpr"sv,
			".idata"sv,
			".rdata"sv,
			".data"sv,
			".pdata"sv,
			".tls"sv
		};

		static inline std::uintptr_t _natvis{ 0 };

		std::wstring                        _filename;
		std::wstring                        _filePath;
		std::array<Segment, Segment::total> _segments;
		Version                             _version;
		std::uintptr_t                      _base{ 0 };
		Runtime                             _runtime{ Runtime::NG };
	};
}
