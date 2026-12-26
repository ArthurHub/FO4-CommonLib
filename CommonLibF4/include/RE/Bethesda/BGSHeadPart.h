#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESCondition.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	class NiAVObject;

	class __declspec(novtable) BGSHeadPart :
		public TESForm,              // 000
		public TESFullName,          // 020
		public BGSModelMaterialSwap  // 030
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSHeadPart };
		static constexpr auto VTABLE{ VTABLE::BGSHeadPart };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kHDPT };

		enum class Flag
		{
			kPlayable = 1u << 0,
			kCantBeFemale = 1u << 1,
			kCantBeMale = 1u << 2,
			kExtraPart = 1u << 3,
			kUseSolidTint = 1u << 4,
			kUseBodyTexture = 1u << 5
		};

		enum class HeadPartType
		{
			kMisc,
			kFace,
			kEyes,
			kHair,
			kFacialHair,
			kScar,
			kEyebrows,
			kMeatcaps,
			kTeeth,
			kHeadRear
		};

		// the index into morphs
		enum class MorphIndex
		{
			kRaceMorph = 0,
			kDefaultMorph = 1,
			kChargenMorph = 2
		};

		[[nodiscard]] bool IsExtraPart() const noexcept { return flags.all(Flag::kExtraPart); }

		/**
		 * Whether a face has one part of a_type only: true for all but kMisc, kScar and kMeatcaps.
		 */
		[[nodiscard]] static bool GetMustHeadPartBeUnique(HeadPartType a_type)
		{
			using func_t = decltype(&BGSHeadPart::GetMustHeadPartBeUnique);
			static REL::Relocation<func_t> func{ REL::RelocationID(781692, 2206355) };  // VR: checked
			return func(a_type);
		}

		// members
		REX::EnumSet<Flag, std::uint8_t>         flags;              // 070
		REX::EnumSet<HeadPartType, std::int32_t> type;               // 074
		BSTArray<BGSHeadPart*>                   extraParts;         // 078
		BGSTextureSet*                           textureSet;         // 090
		TESModel                                 ChargenModel;       // 098
		TESModelTri                              morphs[3];          // 0C8
		BGSColorForm*                            colorForm;          // 158
		BGSListForm*                             validRaces;         // 160
		TESCondition                             chargenConditions;  // 168
		BSFixedString                            formEditorID;       // 170
	};
	static_assert(sizeof(BGSHeadPart) == 0x178);

	namespace HeadPart
	{

		/**
		 * Hides or shows the part of a hair mesh that a biped slot covers: 0 the top (slot 30), 1 the long hair (31). A mesh
		 * without such a segment is hidden or shown whole.
		 */
		inline void HideShowHair(NiAVObject* a_hair, std::uint32_t a_slot, bool a_hide)
		{
			using func_t = decltype(&HideShowHair);
			static REL::Relocation<func_t> func{ REL::RelocationID(832800, 2207349) };  // VR: tested
			return func(a_hair, a_slot, a_hide);
		}
	}
}
