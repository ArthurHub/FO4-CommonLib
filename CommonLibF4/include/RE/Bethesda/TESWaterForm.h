#pragma once

#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSMultiBoundAABB;
	class BSWaterShaderMaterial;
	class NiAVObject;
	class NiTexture;

	struct WaterShaderData
	{
	public:
		// members
		float         maxDepth;                // 00
		std::uint32_t shallowWaterColor;       // 04
		std::uint32_t deepWaterColor;          // 08
		float         shallowFogColorRange;    // 0C
		float         deepFogColorRange;       // 10
		float         shallowAlpha;            // 14
		float         deepAlpha;               // 18
		float         shallowFogAlphaRange;    // 1C
		float         deepFogAlphaRange;       // 20
		std::uint32_t underwaterFogColor;      // 24
		float         underwaterFogAmount;     // 28
		float         underwaterFogDistNear;   // 2C
		float         underwaterFogDistFar;    // 30
		float         normalMagnitude;         // 34
		float         normalFalloffShallow;    // 38
		float         normalFalloffDeep;       // 3C
		float         reflectionAmount;        // 40
		float         fresnelAmount;           // 44
		float         surfaceEffectFalloff;    // 48
		float         displacementForce;       // 4C
		float         displacementVelocity;    // 50
		float         displacementFalloff;     // 54
		float         displacementDampener;    // 58
		float         displacementSize;        // 5C
		std::uint32_t reflectionWaterColor;    // 60
		float         sunSpecularPower;        // 64
		float         sunSpecularMagnitude;    // 68
		float         sunSparklePower;         // 6C
		float         sunSparkleMagnitude;     // 70
		float         lightRadius;             // 74
		float         lightBrightness;         // 78
		float         shininess;               // 7C
		float         noiseWindDirections[3];  // 80
		float         noiseWindSpeeds[3];      // 8C
		float         amplitude[3];            // 98
		float         uvScales[3];             // A4
		float         noiseFalloff[3];         // B0
		float         siltAmount;              // BC
		std::uint32_t lightSiltColor;          // C0
		std::uint32_t darkSiltColor;           // C4
		bool          ssrEnabled;              // C8
	};
	static_assert(sizeof(WaterShaderData) == 0xCC);

	class __declspec(novtable) TESWaterForm :
		public TESForm,     // 000
		public TESFullName  // 020
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWaterForm };
		static constexpr auto VTABLE{ VTABLE::TESWaterForm };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kWATR };

		// members
		bool                    needUpdate;              // 030
		NiColorA                texScroll0;              // 034
		NiColorA                texScroll1;              // 044
		NiColorA                texScroll2;              // 054
		TESTexture              noiseTexture0;           // 068
		TESTexture              noiseTexture1;           // 078
		TESTexture              noiseTexture2;           // 088
		std::int8_t             alpha;                   // 098
		std::int8_t             flags;                   // 099
		BGSMaterialType*        materialType;            // 0A0
		BGSSoundDescriptorForm* waterSound;              // 0A8
		WaterShaderData         data;                    // 0B0
		TESWaterForm*           waterWeatherControl[3];  // 180
		std::int32_t            currentTextureSelect01;  // 198
		std::int32_t            currentTextureSelect02;  // 19C
		std::uint32_t           frequencyX;              // 1A0
		std::uint32_t           frequencyY;              // 1A4
		std::int32_t            octaves;                 // 1A8
		float                   amplitude;               // 1AC
		float                   lacunarity;              // 1B0
		float                   bias;                    // 1B4
		float                   gain;                    // 1B8
		SpellItem*              consumeSpell;            // 1C0
		SpellItem*              contactSpell;            // 1C8
		NiPointer<NiTexture>    niNoiseTexture0;         // 1D0
		NiPointer<NiTexture>    niNoiseTexture1;         // 1D8
		NiPointer<NiTexture>    niNoiseTexture2;         // 1E0
		TESObjectACTI*          placeableAutoWater;      // 1E8
		TESObjectACTI*          placeableLODWater;       // 1F0
		BSWaterShaderMaterial*  waterShaderMaterial;     // 1F8
		bool                    resetNoiseTextures;      // 200
		TESImageSpace*          imageSpace;              // 208
		NiPoint3                linearVelocity;          // 210
		NiPoint3                angularVelocity;         // 21C
	};
	static_assert(sizeof(TESWaterForm) == 0x228);

	/**
	 * The water in the loaded cells, their displacement and ripples. Its members aren't mapped.
	 */
	class TESWaterSystem
	{
	public:
		TESWaterSystem() = delete;
		TESWaterSystem(const TESWaterSystem&) = delete;
		TESWaterSystem& operator=(const TESWaterSystem&) = delete;

		[[nodiscard]] static TESWaterSystem* GetSingleton()
		{
			static REL::Relocation<TESWaterSystem**> singleton{ REL::RelocationID(1006049, 2689094, 1006049, 4796380) };  // VR: tested
			return *singleton;
		}

		/**
		 * Adds a ripple of the given strength to the water displacement at a_position. Nothing happens unless the
		 * INI setting bUseBulletWaterDisplacements:Water is on, or when the position is too far from the player.
		 */
		void AddRipple(const NiPoint3& a_position, float a_value)
		{
			using func_t = decltype(&TESWaterSystem::AddRipple);
			static REL::Relocation<func_t> func{ REL::RelocationID(1143423, 2213953) };  // VR: tested
			return func(this, a_position, a_value);
		}

		/**
		 * Makes the geometry of a_object water of a type at a height; RemoveWater undoes it. Its shader property must be a
		 * BSWaterShaderProperty: the engine writes to it as one without a check.
		 */
		[[nodiscard]] bool AddWater(NiAVObject* a_object, TESWaterForm* a_form, float a_height, BSTArray<NiPointer<BSMultiBoundAABB>>* a_bounds, bool a_unk5, bool a_unk6)
		{
			using func_t = decltype(&TESWaterSystem::AddWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1169411, 2213934) };  // VR: checked
			return func(this, a_object, a_form, a_height, a_bounds, a_unk5, a_unk6);
		}

		/**
		 * False when a_object isn't one of the system's waters.
		 */
		[[nodiscard]] bool RemoveWater(NiAVObject* a_object)
		{
			using func_t = decltype(&TESWaterSystem::RemoveWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1284068, 2213937) };  // VR: checked
			return func(this, a_object);
		}
	};
}
