#pragma once

namespace RE
{
	class IProcedureTreeItem;
	class PackageLocation;
	class PackageTarget;
	class TESObjectWEAP;
	class TESTopic;

	class TESPackage;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) TESPackageData
	{
	public:
		static constexpr auto RTTI{ RTTI::TESPackageData };
		static constexpr auto VTABLE{ VTABLE::TESPackageData };

		// add
		virtual ~TESPackageData();                            // 00
		virtual void Copy();                                  // 01 - PDB: TESAmbushPackageData::Copy(TESPackageData*,TESForm*)
		virtual bool Compare(TESPackageData* a_packageData);  // 02
		virtual void InitItem();                              // 03 - PDB: TESCustomPackageData::InitItem(TESForm*)
		virtual void SaveGame();                              // 04 - PDB: TESAmbushPackageData::SaveGame(BGSSaveFormBuffer*)
		virtual void LoadGame();                              // 05 - PDB: TESAmbushPackageData::LoadGame(BGSLoadFormBuffer*)
	};
	static_assert(sizeof(TESPackageData) == 0x8);

	/**
	 * The data of a package made from a template, and of a template (packType kCustom and kTemplate).
	 */
	class __declspec(novtable) TESCustomPackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESCustomPackageData };
		static constexpr auto VTABLE{ VTABLE::TESCustomPackageData };

		/**
		 * The template the package is made from, null without one. An actor runs the package only when the template's
		 * packConditions hold too.
		 */
		[[nodiscard]] TESPackage* GetParentTemplate() const
		{
			return parentTemplate;
		}

		/**
		 * Builds the procedures of a package of the kind that warns a trespasser off.
		 */
		void BuildWarnToLeaveProcedureTree()
		{
			using func_t = decltype(&TESCustomPackageData::BuildWarnToLeaveProcedureTree);
			static REL::Relocation<func_t> func{ REL::RelocationID(399038, 2211790) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t        data[0x18];               // 08 - a BGSPackageDataList
		IProcedureTreeItem* procedureTree;            // 20
		void*               nameMap;                  // 28 - counted: a BGSPackageDataNameMap
		TESPackage*         parentTemplate;           // 30
		std::uint16_t       version;                  // 38
		bool                alwaysRecheckConditions;  // 3A
	};
	static_assert(offsetof(TESCustomPackageData, parentTemplate) == 0x30);
	static_assert(sizeof(TESCustomPackageData) == 0x40);

	/**
	 * A TESPackageData of the engine's.
	 */
	class __declspec(novtable) TESDialoguePackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESDialoguePackageData };
		static constexpr auto VTABLE{ VTABLE::TESDialoguePackageData };

		// members
		float            fov;                   // 08
		TESTopic*        topic;                 // 10
		PackageLocation* targetLocation;        // 18
		bool             noHeadtracking;        // 20
		bool             doNotControlTarget;    // 21
		bool             speakerMoveTalk;       // 22
		float            distanceStartTalking;  // 24
		bool             sayTo;                 // 28
		std::uint32_t    triggerType;           // 2C
	};
	static_assert(sizeof(TESDialoguePackageData) == 0x30);

	/**
	 * A TESPackageData of the engine's.
	 */
	class __declspec(novtable) TESEscortPackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESEscortPackageData };
		static constexpr auto VTABLE{ VTABLE::TESEscortPackageData };

		// members
		PackageLocation* searchLocation;    // 08
		std::int32_t     followPackRadius;  // 10
	};
	static_assert(sizeof(TESEscortPackageData) == 0x18);

	/**
	 * A TESPackageData of the engine's.
	 */
	class __declspec(novtable) TESFollowPackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESFollowPackageData };
		static constexpr auto VTABLE{ VTABLE::TESFollowPackageData };

		// members
		PackageLocation* startLocation;  // 08
		float            triggerRadius;  // 10
	};
	static_assert(sizeof(TESFollowPackageData) == 0x18);

	/**
	 * A TESPackageData of the engine's.
	 */
	class __declspec(novtable) TESPatrolPackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESPatrolPackageData };
		static constexpr auto VTABLE{ VTABLE::TESPatrolPackageData };

		// members
		bool repeatable;           // 08
		bool startAtNearestPoint;  // 09
	};
	static_assert(sizeof(TESPatrolPackageData) == 0x10);

	/**
	 * A TESPackageData of the engine's.
	 */
	class __declspec(novtable) TESUseWeaponPackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESUseWeaponPackageData };
		static constexpr auto VTABLE{ VTABLE::TESUseWeaponPackageData };

		// members
		PackageTarget*   attackTarget;    // 08
		PackageLocation* targetLocation;  // 10
		bool             alwaysHit;       // 18
		bool             doNoDamage;      // 19
		bool             crouch;          // 1A
		bool             holdFire;        // 1B
		bool             volleyFire;      // 1C
		bool             repeatFire;      // 1D
		std::uint16_t    burstCount;      // 1E
		std::uint16_t    volleyShotsMin;  // 20
		std::uint16_t    volleyShotsMax;  // 22
		float            volleyWaitMin;   // 24
		float            volleyWaitMax;   // 28
		TESObjectWEAP*   weapon;          // 30
	};
	static_assert(sizeof(TESUseWeaponPackageData) == 0x38);

	/**
	 * A TESPackageData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) GuardPackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GuardPackageData };
		static constexpr auto VTABLE{ VTABLE::GuardPackageData };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(GuardPackageData) == 0x18);

	/**
	 * A TESPackageData of the engine's.
	 */
	class __declspec(novtable) TESAmbushPackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESAmbushPackageData };
		static constexpr auto VTABLE{ VTABLE::TESAmbushPackageData };

		// members
		PackageLocation* ambushLocation;  // 08
	};
	static_assert(sizeof(TESAmbushPackageData) == 0x10);

	/**
	 * A TESPackageData of the engine's.
	 */
	class __declspec(novtable) TESEatPackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESEatPackageData };
		static constexpr auto VTABLE{ VTABLE::TESEatPackageData };

		// members
		PackageLocation* searchLocation;  // 08
	};
	static_assert(sizeof(TESEatPackageData) == 0x10);

	/**
	 * A TESPackageData of the engine's.
	 */
	class __declspec(novtable) TESUseItemPackageData :
		public TESPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESUseItemPackageData };
		static constexpr auto VTABLE{ VTABLE::TESUseItemPackageData };

		// members
		PackageLocation* searchLocation;  // 08
	};
	static_assert(sizeof(TESUseItemPackageData) == 0x10);
}
