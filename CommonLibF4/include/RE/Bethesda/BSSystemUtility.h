#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSResource/Location.h"
#include "RE/Bethesda/BSTArray.h"

namespace RE
{
	class __declspec(novtable) BSAwardsSystemUtility
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAwardsSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSAwardsSystemUtility };

		virtual ~BSAwardsSystemUtility() {}  // 00

		[[nodiscard]] static BSAwardsSystemUtility& GetSingleton()
		{
			using func_t = decltype(&BSAwardsSystemUtility::GetSingleton);
			static REL::Relocation<func_t> func{ REL::RelocationID(1569384, 2255115) };
			return func();
		}

		// add
		virtual void DoInitialize() { return; }                                     // 01
		virtual void DoClearAward([[maybe_unused]] std::int32_t a_id) { return; }   // 02
		virtual void DoDestroy() { return; }                                        // 03
		virtual void DoRegister() { return; }                                       // 04
		virtual void DoUnlockAward([[maybe_unused]] std::int32_t a_id) { return; }  // 05
		virtual bool DoGetUltimateAwardEarned() const { return false; }             // 06
	};
	static_assert(sizeof(BSAwardsSystemUtility) == 0x8);

	class __declspec(novtable) BSSteamAwardsSystemUtility :
		public BSAwardsSystemUtility  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSteamAwardsSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSSteamAwardsSystemUtility };

		virtual ~BSSteamAwardsSystemUtility() {}  // 00
	};
	static_assert(sizeof(BSSteamAwardsSystemUtility) == 0x8);

	/**
	 * A class of the engine's. It is 0x700 bytes on 1.11. The declared size is the smaller one.
	 */
	class __declspec(novtable) BSGameDataSystemUtility
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGameDataSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSGameDataSystemUtility };

		// add
		virtual ~BSGameDataSystemUtility();                         // 00
		virtual void Unk_01();                                      // 01
		virtual void Unk_02();                                      // 02
		virtual void EnumerateDLCPackages(bool a_warnAboutNewDLC);  // 03
		virtual void Unk_04();                                      // 04
		virtual void Unk_05();                                      // 05
		virtual void Unk_06();                                      // 06
		virtual void Unk_07();                                      // 07
		virtual void Unk_08();                                      // 08

		using DLCAppFound_t = void(const char*);

		/**
		 * The Steam app IDs of the DLC that Steam has installed, as text. Null before 1.11, which has no such list.
		 */
		[[nodiscard]] BSTArray<BSFixedString>* GetInstalledDLCApps() noexcept
		{
			return REL::Module::IsAE() ? &REL::RelocateMember<BSTArray<BSFixedString>>(this, 0x6E0) : nullptr;
		}

		/**
		 * Called with each app ID that is new in GetInstalledDLCApps. Null before 1.11.
		 */
		[[nodiscard]] DLCAppFound_t** GetDLCAppFoundCallback() noexcept
		{
			return REL::Module::IsAE() ? &REL::RelocateMember<DLCAppFound_t*>(this, 0x6F8) : nullptr;
		}

		/**
		 * The one object, made on the first call.
		 */
		[[nodiscard]] static BSGameDataSystemUtility* QInstance()
		{
			using func_t = decltype(&BSGameDataSystemUtility::QInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(737157, 2320314, 737157, 4506436) };  // VR: checked
			return func();
		}

		// members
		bool                           bootCheck;                     // 08
		bool                           isActive;                      // 09
		bool                           newGameData;                   // 0A
		std::int32_t                   gameDataStatus;                // 0C
		char                           gameDataDirectory[0x420];      // 10
		std::uint32_t                  totalModSpaceKB;               // 430
		std::uint32_t                  errorNeededSizeKB;             // 434
		const char*                    cacheDrivePartitionPrefixes;   // 438
		std::uint32_t                  numCacheDrivePartitions;       // 440
		std::uint32_t                  appType;                       // 444
		std::uint32_t                  attributes;                    // 448
		char                           modsStagingDirectory[0x104];   // 44C
		char                           tempDownloadDirectory[0x104];  // 550
		BSTArray<BSFixedString>        unk658;                        // 658
		bool                           patchBoot;                     // 670
		bool                           dlcNewlyInstalled;             // 671
		std::uint32_t                  unreservedDLCLocationsIndex;   // 674
		BSResource::LooseFileLocation* dlcLocations[7];               // 678
		BSTArray<BSFixedString>        unk6B0;                        // 6B0
		BSTArray<BSFixedString>        dlcPackages;                   // 6C8
	};
	static_assert(sizeof(BSGameDataSystemUtility) == 0x6E0);

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSysInfoSystemUtility
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSysInfoSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSSysInfoSystemUtility };

		// add
		virtual ~BSSysInfoSystemUtility();  // 00
		virtual void Unk_01();              // 01
		virtual void Unk_02();              // 02

		// members
		std::uint8_t unk08[0x48];  // 08
	};
	static_assert(sizeof(BSSysInfoSystemUtility) == 0x50);

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSystemUtilitiesStrings
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSystemUtilitiesStrings };
		static constexpr auto VTABLE{ VTABLE::BSSystemUtilitiesStrings };

		// add
		virtual ~BSSystemUtilitiesStrings();  // 00
		virtual void Unk_01();                // 01
		virtual void Unk_02();                // 02

		// members
		std::uint8_t unk08[0x80];  // 08
	};
	static_assert(sizeof(BSSystemUtilitiesStrings) == 0x88);

	/**
	 * What the game asks of the platform it runs on: users, saves, achievements. It is 0x110
	 * bytes on 1.10.984. It is 0x118 bytes on 1.11. The declared size is the smaller one.
	 */
	class __declspec(novtable) BSSystemUtility
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSSystemUtility };

		// add
		virtual void                                                                               Unk_00();                                                           // 00
		virtual void                                                                               Unk_01();                                                           // 01
		virtual void                                                                               Unk_02();                                                           // 02
		virtual void                                                                               Unk_03();                                                           // 03
		virtual void                                                                               Unk_04();                                                           // 04
		virtual void                                                                               Unk_05();                                                           // 05
		virtual void                                                                               Unk_06();                                                           // 06
		virtual void                                                                               Unk_07();                                                           // 07
		virtual void                                                                               Unk_08();                                                           // 08
		virtual void                                                                               Unk_09();                                                           // 09
		virtual void                                                                               Unk_0A();                                                           // 0A
		virtual void                                                                               Unk_0B();                                                           // 0B
		virtual void                                                                               Unk_0C();                                                           // 0C
		[[deprecated("another slot on 1.11.x: use GetAdditionalContentIsOwned")]] virtual bool     DoGetAdditionalContentIsOwned(std::uint32_t a_dlcIndex) const;      // 0D
		[[deprecated("another slot on 1.11.x: use GetAdditionalContentIsInstalled")]] virtual bool DoGetAdditionalContentIsInstalled(std::uint32_t a_dlcIndex) const;  // 0E
		virtual void                                                                               Unk_0F();                                                           // 0F
		virtual void                                                                               Unk_10();                                                           // 10
		virtual void                                                                               Unk_11();                                                           // 11
		virtual void                                                                               Unk_12();                                                           // 12
		virtual void                                                                               Unk_13();                                                           // 13
		virtual void                                                                               Unk_14();                                                           // 14
		virtual void                                                                               Unk_15();                                                           // 15
		virtual void                                                                               Unk_16();                                                           // 16

		/**
		 * The one object, made on the first call.
		 */
		[[nodiscard]] static BSSystemUtility* QInstance()
		{
			using func_t = decltype(&BSSystemUtility::QInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1157942, 2255102, 1157942, 4487665) };  // VR: tested
			return func();
		}

		/**
		 * Whether the game's window has lost the focus. At BC, on 1.11 at C4.
		 */
		[[nodiscard]] bool& GetLostFocus() noexcept
		{
			return REL::RelocateMember<bool>(this, REL::Module::IsAE() ? 0xC4 : 0xBC);
		}

		/**
		 * Set once the platform asks the game to quit: the main loop, the loading screen and
		 * IOManager::LoadQueuedPriority stop at it. At BD, on 1.11 at C5.
		 */
		[[nodiscard]] bool& GetQuitRequested() noexcept
		{
			return REL::RelocateMember<bool>(this, REL::Module::IsAE() ? 0xC5 : 0xBD);
		}

		/**
		 * Whether a user has started the game (the main menu's "press a button"); the pause menu clears it when the user signs
		 * out. At E4, on 1.10.984 at 108, on 1.11 at 110.
		 */
		[[nodiscard]] bool& GetUserEngaged() noexcept
		{
			return REL::RelocateMember<bool>(this, REL::Module::IsAE() ? 0x110 : REL::Module::IsNG() ? 0x108 :
																									   0xE4);
		}

		/**
		 * Whether the player owns a DLC. a_dlcIndex is its place in Steam's list of the game's DLCs; 0 stands for the game and always holds.
		 * The virtual function's slot differs on 1.11.x, where DoGetAdditionalContentIsOwned calls another one.
		 */
		[[nodiscard]] bool GetAdditionalContentIsOwned(std::uint32_t a_dlcIndex) const
		{
			using func_t = bool (BSSystemUtility::*)(std::uint32_t) const;
			return REL::RelocateVirtual<func_t>(REL::Module::IsAE() ? 0x0F : 0x0D, 0x0D, this, a_dlcIndex);
		}

		/**
		 * Whether a DLC is installed, by the same index. Its slot differs on 1.11.x too.
		 */
		[[nodiscard]] bool GetAdditionalContentIsInstalled(std::uint32_t a_dlcIndex) const
		{
			using func_t = bool (BSSystemUtility::*)(std::uint32_t) const;
			return REL::RelocateVirtual<func_t>(REL::Module::IsAE() ? 0x10 : 0x0E, 0x0E, this, a_dlcIndex);
		}

		// members
		char          titleName[0x80];         // 08 - empty: the game gives Initialize none
		const void*   titleNetworkID;          // 88
		const void*   titleNetworkSignature;   // 90
		void*         eventCallback;           // 98 - called with the notification
		std::uint64_t unkA0;                   // A0
		void*         authenticationCallback;  // A8 - called with a byte once the platform answered a request for the user's ticket
		std::uint8_t  unkB0[0x38];             // B0 - in another order on 1.10.984 and later: use the getters
	};
	static_assert(sizeof(BSSystemUtility) == 0xE8);

	/**
	 * BSSystemUtility::QInstance's object on Steam: the overlay, the add-ons that are installed and the ticket of the
	 * user. Its fields are not mapped. It is 0x1F8 bytes on 1.10.984. It is 0x200 bytes on 1.11. The declared size is the
	 * smaller one.
	 */
	class __declspec(novtable) BSSteamSystemUtility :
		public BSSystemUtility  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSteamSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSSteamSystemUtility };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unkE8[0xC8];  // E8
#else
		std::uint8_t unkE8[0x70];  // E8
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSSteamSystemUtility) == 0x1B0);
#else
	static_assert(sizeof(BSSteamSystemUtility) == 0x158);
#endif

	/**
	 * A BSGameDataSystemUtility of the engine's. It adds no fields. It is 0x700 bytes on 1.11. The declared size is the
	 * smaller one.
	 */
	class __declspec(novtable) BSWin32GameDataSystemUtility :
		public BSGameDataSystemUtility  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSWin32GameDataSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSWin32GameDataSystemUtility };
	};
	static_assert(sizeof(BSWin32GameDataSystemUtility) == 0x6E0);
}
