#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/TESCondition.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	class TESFile;
	class TESForm;

	namespace BGSCharacterTint
	{
		enum BlendOp : std::uint32_t
		{
			kDefault = 0,
			kMultiply = 1,
			kOverlay = 2,
			kSoftLight = 3,
			kHardLight = 4,
			kTotal = 5
		};

		enum EntryType : std::uint32_t
		{
			kMask = 0x0,
			kPalette = 0x1,
			kTexture = 0x2,
			kUnknown = 0x3
		};

		enum class EntrySlot
		{
			kForeheadMask,
			kEyesMask,
			kNoseMask,
			kEarsMask,
			kCheeksMask,
			kMouthMask,
			kNeckMask,
			kLipColor,
			kCheekColor,
			kEyeliner,
			kEyeSocketUpper,
			kEyeSocketLower,
			kSkinTone,
			kPaint,
			kLaughLines,
			kCheekColorLower,
			kNose,
			kChin,
			kNeck,
			kForehead,
			kDirt,
			kScars,
			kFaceDetail,
			kBrow,
			kWrinkles,
			kBeard
		};

		namespace Template
		{
			class __declspec(novtable) Entry
			{
			public:
				static constexpr auto RTTI{ RTTI::BGSCharacterTint__Template__Entry };
				static constexpr auto VTABLE{ VTABLE::BGSCharacterTint__Template__Entry };

				enum Flags : std::uint32_t
				{
					kOnOffOnly = 0x1,
					kIsChargenDetaul = 0x2,
					kTakesSkinTone = 0x4
				};

				virtual ~Entry();  // 00

				// add
				virtual float GetDefaultValue() { return 0.0F; }                    // 01
				virtual void  InitItem(TESForm* a_owner);                           // 02
				virtual void  CopyData(BGSCharacterTint::Template::Entry* a_copy);  // 03
				virtual void  LoadImpl(TESFile* a_file) = 0;                        // 04

				// members
				BGSLocalizedString                                      name;               // 08
				TESCondition                                            chargenConditions;  // 10
				REX::EnumSet<BGSCharacterTint::EntrySlot, std::int32_t> slot;               // 18
				const std::uint16_t                                     uniqueID{ 0 };      // 1C
				std::int8_t                                             flags;              // 1E
			};
			static_assert(sizeof(Entry) == 0x20);

			class __declspec(novtable) Palette :
				public BGSCharacterTint::Template::Entry
			{
			public:
				static constexpr auto RTTI{ RTTI::BGSCharacterTint__Template__Palette };
				static constexpr auto VTABLE{ VTABLE::BGSCharacterTint__Template__Palette };

				struct ColorValue
				{
					BGSColorForm*             color;     // 00
					float                     value;     // 08
					BGSCharacterTint::BlendOp blendOp;   // 0C
					std::uint16_t             swatchID;  // 01
				};
				static_assert(sizeof(ColorValue) == 0x18);

				// Members
				BSFixedString                                             maskTextureName;
				std::uint32_t                                             defaultIndex;
				BSTArray<BGSCharacterTint::Template::Palette::ColorValue> colorValues;

				/**
				 * The color of the palette's default entry, white without one.
				 */
				[[nodiscard]] std::uint32_t GetDefaultColor() const
				{
					using func_t = decltype(&Palette::GetDefaultColor);
					static REL::Relocation<func_t> func{ REL::RelocationID(1121706, 2196548) };  // VR: tested
					return func(this);
				}
			};
			static_assert(sizeof(Palette) == 0x48);

			class Group
			{
			public:
				// members
				BGSLocalizedString                           name;          // 00
				std::uint32_t                                id;            // 08
				std::uint32_t                                chargenIndex;  // 0C
				BSTArray<BGSCharacterTint::Template::Entry*> entries;       // 10
			};
			static_assert(sizeof(Group) == 0x28);

			class Groups
			{
			public:
				/**
				 * The first template entry of any group that is for a_slot, null without one.
				 */
				[[nodiscard]] Entry* GetFirstEntryForSlot(EntrySlot a_slot)
				{
					using func_t = decltype(&Groups::GetFirstEntryForSlot);
					static REL::Relocation<func_t> func{ REL::RelocationID(672616, 2196538) };  // VR: tested
					return func(this, a_slot);
				}

				// members
				BSTArray<Group*> groups;  // 00
			};
			static_assert(sizeof(Groups) == 0x18);
		}

		class __declspec(novtable) Entry
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCharacterTint__Entry };
			static constexpr auto VTABLE{ VTABLE::BGSCharacterTint__Entry };

			virtual ~Entry();  // 00

			virtual bool GetIsIdentical(const Entry* entry);  // 08
			/**
			 * Copies a_entry into this entry: a palette entry takes a palette source's value, color and swatch, and only
			 * the tinting value of another kind of entry.
			 */
			virtual void                        CopyData(const Entry* a_entry);                                             // 10
			virtual void                        SetFromTemplateDefault(const BGSCharacterTint::Template::Entry* a_entry);   // 18
			virtual bool                        GetMatchesTemplateDefault(const BGSCharacterTint::Template::Entry* entry);  // 20
			virtual BGSCharacterTint::EntryType GetType();                                                                  // 28

			/**
			 * Makes an entry of a_type (kMask, kPalette or kTexture; null for another) for the template entry a_templateID,
			 * on the game's heap. A palette entry starts with color 0xFFFFFFFF and swatch 0xFFFF.
			 */
			[[nodiscard]] static Entry* Create(EntryType a_type, std::uint16_t a_templateID)
			{
				using func_t = Entry* (*)(std::uint32_t);
				static REL::Relocation<func_t> func{ REL::VariantID(1539229, 2196524, 0x28BAD0) };  // VR: tested
				return func((static_cast<std::uint32_t>(a_templateID) << 16) | (static_cast<std::uint32_t>(a_type) & 0xFFFF));
			}

			// Members
			BGSCharacterTint::Template::Entry* templateEntry;  // 08
			const std::uint16_t                idLink;         // 10
			std::uint8_t                       tingingValue;   // 12
		};
		static_assert(sizeof(Entry) == 0x18);

		class __declspec(novtable) MaskEntry :
			public BGSCharacterTint::Entry
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCharacterTint__MaskEntry };
			static constexpr auto VTABLE{ VTABLE::BGSCharacterTint__MaskEntry };
		};
		static_assert(sizeof(MaskEntry) == 0x18);

		class __declspec(novtable) PaletteEntry :
			public BGSCharacterTint::MaskEntry
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCharacterTint__PaletteEntry };
			static constexpr auto VTABLE{ VTABLE::BGSCharacterTint__PaletteEntry };

			// members
			std::uint32_t tintingColor;  // 18
			std::uint16_t swatchID;      // 1C
		};
		static_assert(sizeof(PaletteEntry) == 0x20);

		class __declspec(novtable) TextureSetEntry :
			public BGSCharacterTint::Entry
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCharacterTint__TextureSetEntry };
			static constexpr auto VTABLE{ VTABLE::BGSCharacterTint__TextureSetEntry };
		};
		static_assert(sizeof(TextureSetEntry) == 0x18);

		class Entries
		{
		public:
			/**
			 * Empties this list and copies each of a_src's entries into it.
			 */
			void CopyFrom(const Entries& a_src)
			{
				using func_t = decltype(&Entries::CopyFrom);
				static REL::Relocation<func_t> func{ REL::RelocationID(1120072, 2196507) };  // VR: tested
				return func(this, a_src);
			}

			/**
			 * Deletes the entries and empties the list.
			 */
			void Clear()
			{
				using func_t = decltype(&Entries::Clear);
				static REL::Relocation<func_t> func{ REL::RelocationID(1146439, 2196606) };  // VR: tested
				return func(this);
			}

			/**
			* Fills this list from a_groups' template entries (f4se calls it FillTintTemplates); nothing when a_groups
			* is null.
			*/
			void MakeContiguous(Template::Groups* a_groups)
			{
				using func_t = decltype(&Entries::MakeContiguous);
				static REL::Relocation<func_t> func{ REL::RelocationID(1452043, 2196510) };  // VR: tested
				return func(this, a_groups);
			}

			/**
			 * The entry of the template entry a_templateID, null when the list has none.
			 */
			[[nodiscard]] Entry* GetEntryByID(std::uint16_t a_templateID)
			{
				using func_t = decltype(&Entries::GetEntryByID);
				static REL::Relocation<func_t> func{ REL::RelocationID(1292903, 2196508) };  // VR: tested
				return func(this, a_templateID);
			}

			/**
			 * Sets the strength (0 to 1, kept in hundredths) and the color of the tint entry with a template ID, which is added
			 * when it isn't there. An entry that comes out as the template's default isn't kept: it is taken out, or not added.
			 * A mask that is only on or off gets the full strength for any above 0.
			 */
			void SetEntryData(BGSCharacterTint::Template::Groups& a_groups, std::uint16_t a_id, float a_value, std::uint32_t a_color)
			{
				using func_t = decltype(&Entries::SetEntryData);
				static REL::Relocation<func_t> func{ REL::RelocationID(1092649, 2196512) };  // VR: checked
				return func(this, a_groups, a_id, a_value, a_color);
			}

			// members
			BSTArray<BGSCharacterTint::Entry*> entriesA;
		};
		static_assert(sizeof(Entries) == 0x18);

		/**
		 * The kind of entry a_slot takes: kMask for the seven masks, kTexture from kScars on, else kPalette.
		 */
		[[nodiscard]] inline EntryType GetEntryType(EntrySlot a_slot)
		{
			using func_t = decltype(&GetEntryType);
			static REL::Relocation<func_t> func{ REL::RelocationID(615828, 2196504) };  // VR: tested
			return func(a_slot);
		}
	}

	namespace BGSCharacterTint::Template
	{
		/**
		 * A BGSCharacterTint::Template::Entry of the engine's.
		 */
		class __declspec(novtable) Mask :
			public BGSCharacterTint::Template::Entry  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCharacterTint__Template__Mask };
			static constexpr auto VTABLE{ VTABLE::BGSCharacterTint__Template__Mask };

			// members
			BSFixedString maskTexture;  // 20
			std::uint32_t blendOp;      // 28
		};
		static_assert(sizeof(Mask) == 0x30);
	}

	namespace BGSCharacterTint::Template
	{
		/**
		 * A BGSCharacterTint::Template::Entry of the engine's.
		 */
		class __declspec(novtable) TextureSet :
			public BGSCharacterTint::Template::Entry  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCharacterTint__Template__TextureSet };
			static constexpr auto VTABLE{ VTABLE::BGSCharacterTint__Template__TextureSet };

			// members
			BSFixedString diffuseTexture;   // 20
			BSFixedString normalTexture;    // 28
			BSFixedString specularTexture;  // 30
			std::uint32_t blendOp;          // 38
			float         defaultValue;     // 3C
		};
		static_assert(sizeof(TextureSet) == 0x40);
	}
}
