#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSScript/ENUM_TYPE_ID.h"

namespace RE
{
	class TESBoundObject;
	class TESNPC;

	class Actor;
	class BGSKeyword;
	class BGSLocation;
	class BGSLocationRefType;
	class TESCondition;
	class TESFile;
	class TESForm;
	class TESObjectREFR;
	class TESQuest;

	class __declspec(novtable) BGSBaseAlias
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSBaseAlias };
		static constexpr auto VTABLE{ VTABLE::BGSBaseAlias };
		static constexpr auto TYPE_ID{ BSScript::ENUM_TYPE_ID::kAlias };

		enum class FLAGS : unsigned
		{
			kReserves = 1u << 0,
			kOptional = 1u << 1,
			kQuestObject = 1u << 2,
			kAllowReuse = 1u << 3,
			kAllowDead = 1u << 4,
			kLoadedOnly = 1u << 5,
			kEssential = 1u << 6,
			kAllowDisabled = 1u << 7,
			kStoreName = 1u << 8,
			kAllowReserved = 1u << 9,
			kProtected = 1u << 10,
			kForcedFromAlias = 1u << 11,
			kAllowDestroyed = 1u << 12,
			kFindPlayerClosest = 1u << 13,
			kUsesNames = 1u << 14,
			kInitiallyDisabled = 1u << 15,
			kAllowCleared = 1u << 16,
			kClearNameOnRemove = 1u << 17,
			kActorsOnly = 1u << 18,
			kTransient = 1u << 19,
			kExternalLink = 1u << 20,
			kNoPickPocket = 1u << 21,
			kDataAlias = 1u << 22,
			kSceneOptional = 1u << 24,
		};

		virtual ~BGSBaseAlias();  // 00

		// add
		virtual bool Load(TESFile* a_file) = 0;  // 01
		/**
		 * Slot 02: turns the form IDs the alias loaded into forms through a_owner's file; the quest that holds the
		 * alias passes itself.
		 */
		virtual void                               InitItem(TESForm* a_owner) = 0;       // 02
		[[nodiscard]] virtual const BSFixedString& QType() const = 0;                    // 03
		[[nodiscard]] virtual TESQuest*            QExternalQuest() const = 0;           // 04
		virtual void                               ClearExternalQuest() = 0;             // 05
		virtual void                               UpdateFromExternalAlias() const = 0;  // 06
		[[nodiscard]] virtual BGSBaseAlias*        GetLinkedAlias() const = 0;           // 07

		[[nodiscard]] VMTypeID GetVMTypeID() const;
		[[nodiscard]] bool     IsQuestObject() const noexcept { return flags.all(FLAGS::kQuestObject); }

		/**
		 * Appends this alias to a_alias's list in the engine's map of linked aliases (keyed by a_alias, its list made on
		 * first use), then runs UpdateFromExternalAlias (slot 06); nothing for a null a_alias.
		 */
		void LinkToAlias(BGSBaseAlias* a_alias)
		{
			using func_t = decltype(&BGSBaseAlias::LinkToAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(720914, 2207994) };  // VR: tested
			return func(this, a_alias);
		}

		/**
		* Runs UpdateFromExternalAlias (slot 06) on each alias linked to this one (LinkToAlias's map).
		*/
		void UpdateLinkedAliases()
		{
			using func_t = decltype(&BGSBaseAlias::UpdateLinkedAliases);
			static REL::Relocation<func_t> func{ REL::RelocationID(429977, 2208042) };  // VR: tested
			return func(this);
		}

		// mmebers
		BSFixedString                      aliasName;    // 08
		TESQuest*                          owningQuest;  // 10
		std::uint32_t                      aliasID;      // 18
		REX::EnumSet<FLAGS, std::uint32_t> flags;        // 1C
		std::uint16_t                      fillType;     // 20
	};
	static_assert(sizeof(BGSBaseAlias) == 0x28);

	class __declspec(novtable) BGSRefAlias :
		public BGSBaseAlias  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSRefAlias };
		static constexpr auto VTABLE{ VTABLE::BGSRefAlias };
		static constexpr auto TYPE{ "Ref"sv };
		static constexpr auto TYPE_ID{ BSScript::ENUM_TYPE_ID::kReferenceAlias };

		/**
		 * How the alias is filled. Loading the record (slot 01, at ALED) turns a kConditions alias without conditions into
		 * a kForced one with no reference.
		 */
		enum class FILL_TYPE
		{
			kConditions,
			kForced,
			kFromAlias,
			kFromEvent,
			kCreated,
			kFromExternal,
			kUniqueActor,
			kNearAlias,
		};

		struct ForcedFillData
		{
		public:
			// members
			ObjectRefHandle forcedRef;  // 00
		};

		struct FromAliasFillData
		{
		public:
			// members
			std::uint32_t       forcedFromAlias;  // 00 - an alias ID of the same quest
			BGSLocationRefType* forcedRefType;    // 08 - see QForcedRefType
		};

		struct FromEventFillData
		{
		public:
			// members
			std::uint32_t forcedFromEvent;  // 00 - the story event's place in BGSStoryEventManager
			std::uint32_t pad04;            // 04
			std::uint32_t forcedEventData;  // 08 - which of its members, FFFFFFFF for any
		};

		struct CreatedFillData
		{
		public:
			// members
			TESBoundObject* object;    // 00 - what is created
			std::uint32_t   alias;     // 08 - see QCreateAtAlias; the top bit is QCreateInFlag
			std::uint32_t   pad0C;     // 0C
			std::uint32_t   levelMod;  // 10 - see QCreateLevelMod
		};

		struct FromExternalFillData
		{
		public:
			// members
			TESQuest*     externalQuest;  // 00
			std::uint32_t externalAlias;  // 08 - an alias ID of that quest
		};

		struct UniqueActorFillData
		{
		public:
			// members
			TESNPC* uniqueActor;  // 00
		};

		struct NearAliasFillData
		{
		public:
			// members
			std::uint32_t nearAlias;     // 00 - an alias ID of the same quest
			std::uint32_t pad04;         // 04
			std::uint32_t nearFillType;  // 08 - the ALNT record's
		};

		/**
		 * What fills the alias: the member that goes with its fillType (FILL_TYPE).
		 */
		struct GenericFillData
		{
		public:
			GenericFillData() noexcept :
				data{}
			{}

			GenericFillData(const GenericFillData& a_rhs) noexcept :
				data{ a_rhs.data[0], a_rhs.data[1], a_rhs.data[2] }
			{}

			~GenericFillData() noexcept {}

			GenericFillData& operator=(const GenericFillData& a_rhs) noexcept
			{
				std::ranges::copy(a_rhs.data, data);
				return *this;
			}

			// members
			union
			{
				std::uint64_t        data[3];
				ForcedFillData       forced;        // kForced
				FromAliasFillData    fromAlias;     // kFromAlias
				FromEventFillData    fromEvent;     // kFromEvent
				CreatedFillData      created;       // kCreated
				FromExternalFillData fromExternal;  // kFromExternal
				UniqueActorFillData  uniqueActor;   // kUniqueActor
				NearAliasFillData    nearAlias;     // kNearAlias
			};                                      // 00
		};
		static_assert(sizeof(GenericFillData) == 0x18);

		[[nodiscard]] TESObjectREFR* GetReference() const;
		[[nodiscard]] Actor*         GetActorReference() const;

		/**
		 * Gives a reference what the alias adds to the one it holds, unless the reference is in the alias already;
		 * ReferenceAlias.ApplyToRef does this with a_recalc false. With a_recalc, an actor in no other quest's started alias
		 * gets more of it.
		 */
		void ApplyToRef(const BSPointerHandle<TESObjectREFR>& a_ref, bool a_recalc)
		{
			using func_t = decltype(&BGSRefAlias::ApplyToRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1380083, 2206685) };  // VR: tested
			return func(this, a_ref, a_recalc);
		}

		/**
		 * For a created alias (FILL_TYPE::kCreated), the ID of the alias whose reference it is created at or in
		 * (QCreateInFlag); 0xFFFFFFFF for another fill type.
		 */
		[[nodiscard]] std::uint32_t QCreateAtAlias() const
		{
			using func_t = decltype(&BGSRefAlias::QCreateAtAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1153109, 2208005) };  // VR: tested
			return func(this);
		}

		/**
		 * For a created alias, whether the reference is created in (true) rather than at its QCreateAtAlias alias's
		 * reference; false for another fill type.
		 */
		[[nodiscard]] bool QCreateInFlag() const
		{
			using func_t = decltype(&BGSRefAlias::QCreateInFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(63057, 2208006) };  // VR: tested
			return func(this);
		}

		/**
		 * For a created alias, its level modifier (0 easy to 3 very hard, 4 none); 0 for another fill type.
		 */
		[[nodiscard]] std::uint32_t QCreateLevelMod() const
		{
			using func_t = decltype(&BGSRefAlias::QCreateLevelMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(448168, 2208007) };  // VR: tested
			return func(this);
		}

		/**
		 * For an alias filled from another alias (FILL_TYPE::kFromAlias), the location ref type the fill gives its
		 * reference; null for another fill type.
		 */
		[[nodiscard]] BGSLocationRefType* QForcedRefType() const
		{
			using func_t = decltype(&BGSRefAlias::QForcedRefType);
			static REL::Relocation<func_t> func{ REL::RelocationID(408474, 2208012) };  // VR: tested
			return func(this);
		}

		// members
		GenericFillData fillData;    // 28
		TESCondition*   conditions;  // 40
	};
	static_assert(sizeof(BGSRefAlias) == 0x48);

	class __declspec(novtable) BGSLocAlias :
		public BGSBaseAlias  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSLocAlias };
		static constexpr auto VTABLE{ VTABLE::BGSLocAlias };
		static constexpr auto TYPE{ "Loc"sv };
		static constexpr auto TYPE_ID{ BSScript::ENUM_TYPE_ID::kLocationAlias };

		// members
		BGSLocation*  forcedLoc;              // 28
		BGSKeyword*   forcedFromAliasFilter;  // 30
		TESQuest*     externalQuest;          // 38 - QExternalQuest()
		TESCondition* conditions;             // 40
		std::uint32_t forcedFromAlias;        // 48 - the constructor sets 48 to 58 to -1
		std::uint32_t forcedFromEvent;        // 4C
		std::uint32_t forcedEventData;        // 50
		std::uint32_t externalAlias;          // 54
		std::uint32_t closestToAlias;         // 58
	};
	static_assert(sizeof(BGSLocAlias) == 0x60);

	class __declspec(novtable) BGSRefCollectionAlias :
		public BGSRefAlias  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSRefCollectionAlias };
		static constexpr auto VTABLE{ VTABLE::BGSRefCollectionAlias };
		static constexpr auto TYPE{ "RefColl"sv };
		static constexpr auto TYPE_ID{ BSScript::ENUM_TYPE_ID::kRefCollectionAlias };

		// members
		std::uint8_t maxInitialCount;  // 48 - 1 from the constructor
	};
	static_assert(sizeof(BGSRefCollectionAlias) == 0x50);
}
