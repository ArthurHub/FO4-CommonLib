#pragma once

#include "RE/Bethesda/BSCubeMapCamera.h"
#include "RE/Bethesda/BSShaderMaterial.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPlane.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSCullingProcess;
	class BSMultiBoundAABB;
	class BSShaderAccumulator;
	class NiAVObject;
	class TESWaterForm;
	class TESWaterNormals;

	// Every member is 0x10 lower on FO4VR than its comment, behind the smaller BSShaderMaterial.
	class __declspec(novtable) BSWaterShaderMaterial :
		public BSShaderMaterial  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSWaterShaderMaterial };
		static constexpr auto VTABLE{ VTABLE::BSWaterShaderMaterial };

		// members
		NiPointer<NiTexture> staticReflectionMap;          // 038
		NiPointer<NiTexture> normalMap01;                  // 040
		NiPointer<NiTexture> normalMap02;                  // 048
		NiPointer<NiTexture> normalMap03;                  // 050
		NiColorA             shallowColor;                 // 058
		NiColorA             deepColor;                    // 068
		NiColorA             reflectionColor;              // 078
		NiColorA             underwaterFogColor;           // 088
		NiColorA             lightSiltColor;               // 098
		NiColorA             darkSiltColor;                // 0A8
		NiColorA             varAmounts;                   // 0B8
		NiColorA             waterParams1;                 // 0C8
		NiColorA             waterParams2;                 // 0D8
		NiColorA             waterParams3;                 // 0E8
		NiColorA             waterParams4;                 // 0F8
		NiColorA             normalsScroll1;               // 108
		NiColorA             normalsScroll2;               // 118
		NiColorA             normalsScale;                 // 128
		NiColorA             normalsAmplitude;             // 138
		NiPlane              reflectionPlane;              // 148
		std::int32_t         texOffsetX;                   // 158
		std::int32_t         texOffsetY;                   // 15C
		bool                 updateConstants;              // 160
		bool                 useDefaultReflectionTexture;  // 161
		bool                 useSSR;                       // 162
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSWaterShaderMaterial) == 0x158);
#else
	static_assert(sizeof(BSWaterShaderMaterial) == 0x168);
#endif

	// The geometry that ripples where something moves through the water.
	class __declspec(novtable) TESWaterDisplacement :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWaterDisplacement };
		static constexpr auto VTABLE{ VTABLE::TESWaterDisplacement };

		enum class Flags
		{
			kDirty = 0x1
		};

		// Gives the water the next free bit of the stencil buffer, unless it has one or all are taken, and returns
		// stencilBits.
		std::uint32_t SetStencilBit()
		{
			using func_t = decltype(&TESWaterDisplacement::SetStencilBit);
			static REL::Relocation<func_t> func{ REL::VariantID(705016, 2213923, 0x7CA940) };  // VR: tested
			return func(this);
		}

		// members
		BSTSmartPointer<BSWaterShaderMaterial> waterMaterial;         // 10
		TESWaterForm*                          waterType;             // 18
		float                                  height;                // 20
		std::uint32_t                          stencilBits;           // 24
		std::uint8_t                           flags;                 // 28
		NiPointer<NiAVObject>                  displacementGeometry;  // 30
	};
	static_assert(sizeof(TESWaterDisplacement) == 0x38);

	// The cube map a water reflects.
	class __declspec(novtable) TESWaterReflections :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWaterReflections };
		static constexpr auto VTABLE{ VTABLE::TESWaterReflections };

		enum class Flags
		{
			kDirty = 0x0,
			kStaticCubemap = 0x2,
			kDynamicCubemap = 0x4,
			kInterior = 0x8,
			kSilhouette = 0x10,
			kLODScene = 0x20,
			kFullScene = 0x40,
			kLand = 0x80,
			kSky = 0x100,
			kExplosions = 0x200,
			kSelective = 0x400,
			kDontUpdate = 0x800,
			kMapMode = 0x1000
		};

		/**
		 * Draws the next faces of the water's cube map when they are due: flagged as dirty, or with a map that changes once
		 * reflectionUpdateTimer is over the setting. Nothing with the flag kDontUpdate.
		 */
		bool Update()
		{
			using func_t = decltype(&TESWaterReflections::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(907876, 2213919) };  // VR: checked
			return func(this);
		}

		// members
		REX::EnumSet<Flags, std::uint16_t>     flags;                  // 10
		NiPlane                                reflectWaterPlane;      // 14
		NiPointer<BSCubeMapCamera>             cubeMapCamera;          // 28
		NiPointer<BSShaderAccumulator>         sorter;                 // 30
		BSCullingProcess*                      cullingProcess;         // 38
		BSTSmartPointer<BSWaterShaderMaterial> waterMaterial;          // 40
		float                                  reflectionUpdateTimer;  // 48
		std::uint32_t                          currentCubeMapFace;     // 4C
		CubeMapSide                            sortedCubeMapSide[6];   // 50
		bool                                   activeThisFrame;        // 80
	};
	static_assert(sizeof(TESWaterReflections) == 0x88);

	// One body of water in the loaded world.
	class __declspec(novtable) TESWaterObject :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWaterObject };
		static constexpr auto VTABLE{ VTABLE::TESWaterObject };

		enum class Flags
		{
			kVisible = 0x0,
			kLOD = 0x2,
			kNoDisplacements = 0x4,
			kProceduralWater = 0x8
		};

		// members
		NiPlane                               waterPlane;          // 10
		NiPointer<NiAVObject>                 waterObject;         // 20
		NiPointer<NiAVObject>                 waterRipplesObject;  // 28
		TESWaterForm*                         waterType;           // 30
		NiPointer<TESWaterReflections>        waterReflections;    // 38
		NiPointer<TESWaterNormals>            waterNormals;        // 40
		NiPointer<TESWaterDisplacement>       waterDisplacement;   // 48
		BSTArray<NiPointer<BSMultiBoundAABB>> multiBoundShape;     // 50
		std::uint8_t                          flags;               // 68
	};
	static_assert(sizeof(TESWaterObject) == 0x70);

	// Where an actor last stirred the water it wades through.
	class WadingWaterData
	{
	public:
		// members
		NiPoint2 lastPlaceOffset;     // 00
		NiPoint2 lastDisplaceOffset;  // 08
		NiPoint3 lastPosition;        // 10
	};
	static_assert(sizeof(WadingWaterData) == 0x1C);
}
