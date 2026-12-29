#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTPointerMap.h"

namespace RE
{
	class TESWorldSpace;

	class TESObjectCELL;

	class BSCullingProcess;
	class BSMultiBoundNode;
	class NiNode;
	class TESWaterDisplacement;
	class TESWaterNormals;
	class TESWaterObject;
	class TESWaterReflections;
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

		/**
		 * Makes a_material the form's waterShaderMaterial, with a reference on it; the old one loses its own. Null drops it.
		 */
		void SetWaterMaterial(BSWaterShaderMaterial* a_material)
		{
			using func_t = decltype(&TESWaterForm::SetWaterMaterial);
			static REL::Relocation<func_t> func{ REL::RelocationID(1044460, 2202769) };  // VR: tested
			return func(this, a_material);
		}

		/**
		 * Writes the form's colours, made linear, and its other values into a material, and whether it reflects the screen. The textures and
		 * the scroll of the normal maps aren't touched.
		 */
		void UpdateWaterMaterial(BSWaterShaderMaterial* a_material)
		{
			using func_t = decltype(&TESWaterForm::UpdateWaterMaterial);
			static REL::Relocation<func_t> func{ REL::VariantID(674876, 2202768, 0x473BF0) };  // VR: checked
			return func(this, a_material);
		}

		/**
		 * placeableAutoWater, made on the first call.
		 */
		[[nodiscard]] TESObjectACTI* GetProceduralWater()
		{
			using func_t = decltype(&TESWaterForm::GetProceduralWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1392813, 2202766) };  // VR: tested
			return func(this);
		}

		/**
		 * The path of the noise texture 0, 1 or 2.
		 */
		[[nodiscard]] const char* GetNoiseTextureName(std::uint32_t a_index)
		{
			using func_t = decltype(&TESWaterForm::GetNoiseTextureName);
			static REL::Relocation<func_t> func{ REL::RelocationID(1154523, 2202764) };  // VR: tested
			return func(this, a_index);
		}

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
	 * The water in the loaded cells, their displacement and ripples.
	 */
	class TESWaterSystem
	{
	public:
		TESWaterSystem() = delete;
		TESWaterSystem(const TESWaterSystem&) = delete;
		TESWaterSystem& operator=(const TESWaterSystem&) = delete;

		[[nodiscard]] static TESWaterSystem* GetSingleton()
		{
			static REL::Relocation<TESWaterSystem**> singleton{ REL::RelocationID(1006049, 2689094, 1006049, 4796380) };  // VR: checked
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
		 * BSWaterShaderProperty: the engine writes to it as one without a check. False only when water is off: a null a_object, or
		 * one that is no geometry, gives true and adds nothing.
		 */
		[[nodiscard]] bool AddWater(NiAVObject* a_object, TESWaterForm* a_form, float a_height, BSTArray<NiPointer<BSMultiBoundAABB>>* a_bounds, bool a_noDisplacements, bool a_proceduralWater)
		{
			using func_t = decltype(&TESWaterSystem::AddWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1169411, 2213934) };  // VR: tested
			return func(this, a_object, a_form, a_height, a_bounds, a_noDisplacements, a_proceduralWater);
		}

		/**
		 * False when a_object isn't one of the system's waters.
		 */
		[[nodiscard]] bool RemoveWater(NiAVObject* a_object)
		{
			using func_t = decltype(&TESWaterSystem::RemoveWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1284068, 2213937) };  // VR: verified
			return func(this, a_object);
		}

		/**
		 * Makes a_object distant water of a worldspace's LOD water type under a_parent.
		 */
		void AddLODWater(NiAVObject* a_object, TESWorldSpace* a_world, NiNode* a_parent, BSMultiBoundNode* a_multiBound, bool a_useWorldHeight)
		{
			using func_t = decltype(&TESWaterSystem::AddLODWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(759998, 2213947) };  // VR: tested
			return func(this, a_object, a_world, a_parent, a_multiBound, a_useWorldHeight);
		}

		/**
		 * Undoes AddLODWater.
		 */
		void RemoveLODWater(NiAVObject* a_object, NiNode* a_parent, BSMultiBoundNode* a_multiBound)
		{
			using func_t = decltype(&TESWaterSystem::RemoveLODWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1357255, 2213948) };  // VR: tested
			return func(this, a_object, a_parent, a_multiBound);
		}

		/**
		 * AddWater for every geometry below a_object.
		 */
		void AddWaterRecurse(NiAVObject* a_object, TESWaterForm* a_form, float a_height, BSTArray<NiPointer<BSMultiBoundAABB>>* a_bounds, bool a_noDisplacements, bool a_proceduralWater)
		{
			using func_t = decltype(&TESWaterSystem::AddWaterRecurse);
			static REL::Relocation<func_t> func{ REL::RelocationID(558036, 2213933) };  // VR: tested
			return func(this, a_object, a_form, a_height, a_bounds, a_noDisplacements, a_proceduralWater);
		}

		/**
		 * RemoveWater for every geometry below a_object.
		 */
		void RemoveWaterRecurse(NiAVObject* a_object)
		{
			using func_t = decltype(&TESWaterSystem::RemoveWaterRecurse);
			static REL::Relocation<func_t> func{ REL::RelocationID(406469, 2213936) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * Takes over the new place of a water's geometry that was moved.
		 */
		void MoveWater(NiAVObject* a_object)
		{
			using func_t = decltype(&TESWaterSystem::MoveWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1111333, 2213935) };  // VR: checked
			return func(this, a_object);
		}

		/**
		 * Whether a water's geometry was in view in the last frame.
		 */
		[[nodiscard]] bool IsWaterObjectVisible(NiAVObject* a_object)
		{
			using func_t = decltype(&TESWaterSystem::IsWaterObjectVisible);
			static REL::Relocation<func_t> func{ REL::RelocationID(151438, 2213943) };  // VR: checked
			return func(this, a_object);
		}

		/**
		 * Sets whether the camera is below the water and the height of its surface (underwater, underwaterHeight).
		 */
		void SetUnderwaterVariables(bool a_underwater, float a_height)
		{
			using func_t = decltype(&TESWaterSystem::SetUnderwaterVariables);
			static REL::Relocation<func_t> func{ REL::RelocationID(359081, 2213951) };  // VR: tested
			return func(this, a_underwater, a_height);
		}

		/**
		 * Switches the system on. True when it was off.
		 */
		[[nodiscard]] bool EnableWaterSystem()
		{
			using func_t = decltype(&TESWaterSystem::EnableWaterSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(120736, 2213949) };  // VR: tested
			return func(this);
		}

		/**
		 * Switches the system off.
		 */
		void DisableWaterSystem(bool a_freeMemory, bool a_final)
		{
			using func_t = decltype(&TESWaterSystem::DisableWaterSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(465988, 2213950) };  // VR: tested
			return func(this, a_freeMemory, a_final);
		}

		/**
		 * The frame's update of every water: the types' materials, reflections and displacement. The frame's draw calls it.
		 */
		void UpdateWaterSystem(BSCullingProcess* a_culler)
		{
			using func_t = decltype(&TESWaterSystem::UpdateWaterSystem);
			static REL::Relocation<func_t> func{ REL::VariantID(1496807, 2213929, 0x7CB790) };  // VR: checked
			return func(this, a_culler);
		}

		/**
		 * Moves the displacement geometry to the waters near the player.
		 */
		void UpdateWaterDisplacementGeometry()
		{
			using func_t = decltype(&TESWaterSystem::UpdateWaterDisplacementGeometry);
			static REL::Relocation<func_t> func{ REL::VariantID(281128, 2213930, 0x7CC480) };  // VR: checked
			return func(this);
		}

		// members
		BSFixedString*                            unk00;                           // 00
		BSFixedString*                            waterTag;                        // 08
		std::int32_t                              accumulationCount;               // 10
		std::int32_t                              waterGeometryCount;              // 14
		BSTArray<NiPointer<TESWaterObject>>       waterObjects;                    // 18
		BSTArray<NiPointer<TESWaterReflections>>  waterReflections;                // 30
		BSTArray<NiPointer<TESWaterNormals>>      waterNormals;                    // 48
		BSTArray<NiPointer<TESWaterDisplacement>> waterDisplacements;              // 60
		float                                     blendTimer;                      // 78
		NiPoint2                                  lastDisplaceOffset;              // 7C
		std::uint32_t                             unk84;                           // 84
		NiPointer<NiNode>                         root;                            // 88
		TESWaterForm*                             currentWaterType;                // 90 - the one the camera is under
		std::uint32_t                             maxExteriorReflections;          // 98
		std::uint32_t                             maxInteriorReflections;          // 9C
		TESWorldSpace*                            customWorldSpace;                // A0
		bool                                      enabled;                         // A8
		std::uint32_t                             unkAC;                           // AC
		bool                                      underwater;                      // B0
		std::uint32_t                             lastFrame;                       // B4 - the frame of the last update
		float                                     underwaterHeight;                // B8
		bool                                      forceUpdate;                     // BC
		std::byte                                 padBD[0x3];                      // BD
		bool                                      displacementClearPending;        // C0
		std::int32_t                              maxActorDisplacement;            // C4
		std::uint32_t                             unkC8;                           // C8
		float                                     displacementIdleTime;            // CC - seconds since something last moved the water
		NiTPointerMap<std::uint32_t, void*>       wadingWaterData;                 // D0 - what each reference that wades does to the water
		void*                                     unkF0;                           // F0
		void*                                     unkF8;                           // F8
		std::uint32_t                             unk100;                          // 100
		std::uint32_t                             unk104;                          // 104
		bool                                      skipNextUpdate;                  // 108
		void*                                     unk110;                          // 110
		BSSpinLock                                lock;                            // 118
		NiPointer<NiAVObject>                     defaultDisplacementWaterObject;  // 120
	};
	static_assert(offsetof(TESWaterSystem, lock) == 0x118);

	/**
	 * The game's splitting of a cell's water into culled pieces.
	 */
	class BGSAutoWater
	{
	public:
		/**
		 * Makes the bounds a cell's water is culled by, as the cell is attached.
		 */
		void GenerateMultibounds(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&BGSAutoWater::GenerateMultibounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(442274, 2213814) };  // VR: checked
			return func(this, a_cell);
		}

		/**
		 * The one object; null before the game's data has loaded.
		 */
		[[nodiscard]] static BGSAutoWater* GetSingleton()
		{
			static REL::Relocation<BGSAutoWater**> singleton{ REL::RelocationID(1225773, 2689093, 1225773, 4796379) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint64_t                         unk00;                          // 00
		BSTArray<NiPointer<BSMultiBoundAABB>> multiBounds;                    // 08
		NiPointer<NiAVObject>                 defaultCellWaterObject;         // 20
		NiPointer<NiAVObject>                 defaultCellWaterRipplesObject;  // 28
	};
}
