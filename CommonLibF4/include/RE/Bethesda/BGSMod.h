#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	struct INSTANCE_FILTER;
}

namespace RE::BGSMod
{
	namespace Attachment
	{
		class Mod;

		struct Instance;
	}

	namespace Property
	{
		enum class OP : std::uint32_t
		{
			kSet = 0,
			kMul = 1,
			kAnd = 1,
			kRem = 1,
			kAdd = 2,
			kOr = 2
		};

		enum class TYPE : std::uint32_t
		{
			kInt,
			kFloat,
			kBool,
			kString,
			kForm,
			kEnum,
			kPair
		};

		// The blocks of a Container's buffer.
		enum class BLOCKIDS : std::uint32_t
		{
			kOMOD = 0,  // Attachment::Instance
			kPMOD = 1   // Property::Mod
		};

		class Mod  // id == 1
		{
		public:
			union FLOATINT
			{
			public:
				// members
				std::int32_t i;
				float        f;
			};
			static_assert(sizeof(FLOATINT) == 0x4);

			struct MinMax
			{
			public:
				// members
				FLOATINT min;  // 0
				FLOATINT max;  // 4
			};
			static_assert(sizeof(MinMax) == 0x8);

			struct FormValuePair
			{
			public:
				// members
				TESFormID formID;  // 0
				float     value;   // 4
			};
			static_assert(sizeof(FormValuePair) == 0x8);

			union DATATYPE
			{
			public:
				DATATYPE() noexcept :
					form(nullptr)
				{}

				~DATATYPE() noexcept {}

				// members
				BSFixedString str;
				TESForm*      form;
				MinMax        mm;
				FormValuePair fv;
			};
			static_assert(sizeof(DATATYPE) == 0x8);

			/**
			 * Frees the text of a property that has one, and zeroes its value.
			 */
			void ClearData()
			{
				using func_t = decltype(&Mod::ClearData);
				static REL::Relocation<func_t> func{ REL::RelocationID(122164, 2197643) };  // VR: checked
				return func(this);
			}

			// members
			DATATYPE      data;        // 00
			std::uint32_t target: 11;  // 08:00
			OP            op: 2;       // 08:11
			TYPE          type: 3;     // 08:13
			std::int16_t  step;        // 0C
		};
		static_assert(sizeof(Mod) == 0x10);
	}

	class Container :
		public BSTDataBuffer<2>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMod__Container };

		struct Data
		{
		public:
			// members
			Attachment::Instance* attachments;       // 00
			Property::Mod*        propertyMods;      // 08
			std::uint32_t         attachmentCount;   // 10
			std::uint32_t         propertyModCount;  // 14
		};
		static_assert(sizeof(Data) == 0x18);

		// Frees the container's mods and leaves it empty.
		void FreeBuffer()
		{
			using func_t = decltype(&Container::FreeBuffer);
			static REL::Relocation<func_t> func{ REL::RelocationID(752713, 2197550) };  // VR: tested
			return func(this);
		}

		// Points a_data at the container's own mods, null and 0 for a kind it has none of, and returns it.
		Data& GetData(Data& a_data) const
		{
			using func_t = decltype(&Container::GetData);
			static REL::Relocation<func_t> func{ REL::RelocationID(659507, 2189206) };  // VR: tested
			return func(this, a_data);
		}

		// Copies a_data's mods, without the empty ones. It does nothing to a container that has mods: FreeBuffer first.
		void Set(const Data& a_data)
		{
			using func_t = decltype(&Container::Set);
			static REL::Relocation<func_t> func{ REL::RelocationID(33420, 2189188) };  // VR: tested
			return func(this, a_data);
		}
	};
	static_assert(sizeof(Container) == 0x10);

	struct ObjectIndexData
	{
	public:
		std::uint32_t objectID;  // 0
		std::uint8_t  index;     // 4
		std::uint8_t  rank;      // 5
		std::uint8_t  disabled;  // 6
	};
	static_assert(sizeof(ObjectIndexData) == 0x8);

	namespace Attachment
	{
		// The game's maps by object mod: each ID is the map's address plus 8, as Mod::GetLooseMod and
		// Mod::GetModAssociationArray read them. 1.10.984's IDs found by those reads in its binary, and the same on 1.11.240.
		[[nodiscard]] inline BSTHashMap<const Mod*, TESObjectMISC*>& GetAllLooseMods()
		{
			static REL::Relocation<BSTHashMap<const Mod*, TESObjectMISC*>*> mods{ REL::RelocationID(1108112, 2661617), -0x8 };  // VR: tested
			return *mods;
		}

		// Each mod's target keywords (its record's MNAM, the Mod Association keywords an item needs every one of to take
		// it), which the game keeps here and not on the mod: Mod::CanBeUsedOnForm, the workbench's test, reads them. A mod
		// with no entry has none.
		[[nodiscard]] inline BSTHashMap<const Mod*, BGSTypedKeywordValueArray<KeywordType::kModAssociation>*>& GetAllModAssociations()
		{
			static REL::Relocation<BSTHashMap<const Mod*, BGSTypedKeywordValueArray<KeywordType::kModAssociation>*>*> map{ REL::RelocationID(1373922, 2661611), -0x8 };  // VR: tested
			return *map;
		}

		class __declspec(novtable) Mod :
			public TESForm,               // 00
			public TESFullName,           // 20
			public TESDescription,        // 30
			public BGSModelMaterialSwap,  // 48
			public Container              // 88
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSMod__Attachment__Mod };
			static constexpr auto VTABLE{ VTABLE::BGSMod__Attachment__Mod };
			static constexpr auto FORM_ID{ ENUM_FORM_ID::kOMOD };

			struct Data :
				public Container::Data  // 00
			{
			public:
				// members
				REX::EnumSet<ENUM_FORM_ID, std::uint8_t> targetFormType;           // 18
				std::int8_t                              maxRank;                  // 19
				std::int8_t                              lvlsPerTierScaledOffset;  // 1A
				bool                                     optional;                 // 1B
				bool                                     childrenExclusive;        // 1C
			};
			static_assert(sizeof(Data) == 0x20);

			static void FindModsForLooseMod(TESObjectMISC* a_looseMod, BSScrapArray<BGSMod::Attachment::Mod*>& a_result)
			{
				using func_t = decltype(&Mod::FindModsForLooseMod);
				static REL::Relocation<func_t> func{ REL::VariantID(410363, 2197524, 0x2D8890) };
				return func(a_looseMod, a_result);
			}

			/**
			 * Fills a_data with the mod's target, rank and flags and its own mods, as the game's 1.10.163 33658 does.
			 * Written here: 1.10.984 and 1.11.x inline it and have no function to call.
			 */
			void GetData(Data& a_data) const
			{
				a_data.targetFormType = targetFormType;
				a_data.maxRank = static_cast<std::int8_t>(maxRank);
				a_data.lvlsPerTierScaledOffset = static_cast<std::int8_t>(lvlsPerTierScaledOffset);
				a_data.optional = optional;
				a_data.childrenExclusive = childrenExclusive;
				Container::GetData(a_data);
			}

			TESObjectMISC* GetLooseMod()
			{
				using func_t = decltype(&Mod::GetLooseMod);
				static REL::Relocation<func_t> func{ REL::RelocationID(1359613, 2197514) };  // VR: checked
				return func(this);
			}

			/**
			 * Loads the mod's model, scaled as the reference a_root belongs to, swaps its materials for a_instanceData (may be
			 * null) and connects it to a_root's connect points. a_nodeSuffix is the GetNodeSuffix part of the names; "" for none.
			 */
			bool TryAttach3DRecurse(NiNode* a_root, const char* a_nodeSuffix, TBO_InstanceData* a_instanceData)
			{
				using func_t = decltype(&Mod::TryAttach3DRecurse);
				static REL::Relocation<func_t> func{ REL::RelocationID(832528, 2197531) };  // VR: tested
				return func(this, a_root, a_nodeSuffix, a_instanceData);
			}

			/**
			 * Makes misc the item this mod is as a loose one (GetAllLooseMods' entry for it); null removes the entry.
			 */
			void SetLooseMod(TESObjectMISC* misc)
			{
				using func_t = decltype(&Mod::SetLooseMod);
				static REL::Relocation<func_t> func{ REL::RelocationID(123132, 2197515) };  // VR: checked
				return func(this, misc);
			}

			/**
			 * Whether the mod can go on the item, as the workbench asks: its form type, the target keywords (GetAllModAssociations) and
			 * an attach point of the item or of a mod on it. a_extra is the item's.
			 */
			[[nodiscard]] bool CanBeUsedOnForm(TESForm* a_form, ExtraDataList& a_extra)
			{
				using func_t = decltype(&Mod::CanBeUsedOnForm);
				static REL::Relocation<func_t> func{ REL::RelocationID(509890, 2197512) };  // VR: tested
				return func(this, a_form, a_extra);
			}

			[[nodiscard]] static std::uint8_t CalculateModRank(TESForm* a_object, Mod& a_mod, const INSTANCE_FILTER& a_filter, bool a_epic)
			{
				using func_t = decltype(&Mod::CalculateModRank);
				static REL::Relocation<func_t> func{ REL::RelocationID(1021923, 2197525) };  // VR: checked
				return func(a_object, a_mod, a_filter, a_epic);
			}

			/**
			 * The keywords an item needs one of to take this mod, null when the mod asks for none.
			 */
			[[nodiscard]] BGSTypedKeywordValueArray<KeywordType::kModAssociation>* GetModAssociationArray()
			{
				using func_t = decltype(&Mod::GetModAssociationArray);
				static REL::Relocation<func_t> func{ REL::RelocationID(698469, 2197534) };  // VR: checked
				return func(this);
			}

			// members
			BGSAttachParentArray                                         attachParents;            // 98
			BGSTypedKeywordValueArray<KeywordType::kInstantiationFilter> filterKeywords;           // B0
			BGSTypedKeywordValue<KeywordType::kAttachPoint>              attachPoint;              // C0
			REX::EnumSet<ENUM_FORM_ID, std::uint8_t>                     targetFormType;           // C2
			std::uint8_t                                                 maxRank;                  // C3
			std::uint8_t                                                 lvlsPerTierScaledOffset;  // C4
			std::int8_t                                                  priority;                 // C5
			bool                                                         optional: 1;              // C6:0
			bool                                                         childrenExclusive: 1;     // C6:1
		};
		static_assert(sizeof(Mod) == 0xC8);

		struct Instance  // id == 0
		{
		public:
			// members
			Mod*         mod;                   // 00
			std::uint8_t index;                 // 08
			bool         optional: 1;           // 09:0
			bool         childrenExclusive: 1;  // 09:1
		};
		static_assert(sizeof(Instance) == 0x10);
	}

	namespace Template
	{
		class __declspec(novtable) Item :
			public TESFullName,       // 00
			public BGSMod::Container  // 10
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSMod__Template__Item };
			static constexpr auto VTABLE{ VTABLE::BGSMod__Template__Item };

			/**
			 * Whether the template or one it stands on names a_keyword.
			 */
			[[nodiscard]] bool HasNameKeyword(BGSKeyword* a_keyword)
			{
				using func_t = decltype(&Item::HasNameKeyword);
				static REL::Relocation<func_t> func{ REL::RelocationID(1070582, 2189258) };  // VR: tested
				return func(this, a_keyword);
			}

			// members
			BGSMod::Template::Items* parentTemplate;         // 20
			BGSKeyword**             nameKeywordA;           // 28
			std::uint16_t            parent;                 // 30
			std::int8_t              levelMin;               // 32
			std::int8_t              levelMax;               // 33
			std::int8_t              keywords;               // 34
			std::int8_t              tierStartLevel;         // 35
			std::int8_t              altLevelsPerTier;       // 36
			bool                     isDefault: 1;           // 37:1
			bool                     fullNameEditorOnly: 1;  // 37:2
		};
		static_assert(sizeof(Item) == 0x38);

		class __declspec(novtable) Items :
			public BaseFormComponent  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSMod__Template__Items };
			static constexpr auto VTABLE{ VTABLE::BGSMod__Template__Items };

			/**
			 * Gives a_extra the mods of one of a_object's templates that passes a_filter, and their instance data. Returns
			 * whether it added the mods; false when a_extra has some already or no template passes.
			 */
			static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& a_object, ExtraDataList& a_extra, const INSTANCE_FILTER* a_filter, bool a_useDefault)
			{
				using func_t = decltype(&Items::CreateInstanceDataForObjectAndExtra);
				static REL::Relocation<func_t> func{ REL::RelocationID(147297, 2189244) };  // VR: checked
				return func(a_object, a_extra, a_filter, a_useDefault);
			}

			/**
			 * Reads the object templates (OBTE to STOP) of a_file's current record into items. A form's Load calls it.
			 */
			void Load(TESFile* a_file)
			{
				using func_t = decltype(&Items::Load);
				static REL::Relocation<func_t> func{ REL::RelocationID(1159322, 2189241) };  // VR: checked
				return func(this, a_file);
			}

			// override (BaseFormComponent)
			std::uint32_t GetFormComponentType() const override { return 'TJBO'; }  // 01
			void          InitializeDataComponent() override { return; }            // 02
			void          ClearDataComponent() override;                            // 03
			void          InitComponent(TESForm* a_owner) override;                 // 04
			void          CopyComponent(BaseFormComponent*) override { return; }    // 06
			void          CopyComponent(BaseFormComponent*, TESForm*) override;     // 05

			/**
			 * CreateInstanceDataForObjectAndExtra for a placed object: its own base and extra data; marks a_ref changed when mods were
			 * added. Whether they were.
			 */
			static bool CreateInstanceDataForReference(TESObjectREFR* a_ref, const INSTANCE_FILTER* a_filter, bool a_useDefault)
			{
				using func_t = decltype(&Items::CreateInstanceDataForReference);
				static REL::Relocation<func_t> func{ REL::RelocationID(67834, 2189243) };  // VR: checked
				return func(a_ref, a_filter, a_useDefault);
			}

			// members
			BSTArray<Item*> items;  // 08
		};
		static_assert(sizeof(Items) == 0x20);
	}
}
