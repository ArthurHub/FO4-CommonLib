#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSImpactData;
	class BGSTextureSet;
	class BSTempEffect;
	class BSTempEffectParticle;
	class NiAVObject;
	class TESObjectCELL;

	// What a decal is made from.
	class DECAL_CREATION_DATA
	{
	public:
		// members
		NiMatrix3             projection;                  // 00
		NiPoint3A             origin;                      // 30
		NiPoint3A             direction;                   // 40
		NiPoint3A             surfaceNormal;               // 50
		ObjectRefHandle       objRef;                      // 60
		NiPointer<NiAVObject> avObj;                       // 68
		NiNode*               clone;                       // 70
		BGSTextureSet*        texSet;                      // 78
		BGSTextureSet*        texSet2;                     // 80
		std::int32_t          index;                       // 88
		float                 decalWidth;                  // 8C
		float                 decalHeight;                 // 90
		float                 decalDepth;                  // 94
		TESObjectCELL*        parentCell;                  // 98
		float                 parallaxOcclusionScale;      // A0
		NiNode*               skinnedDecalNode;            // A8
		float                 specular;                    // B0
		float                 decalEpsilon;                // B4
		float                 placementRadius;             // B8
		NiColor               vertexColor;                 // BC
		std::uint32_t         bodyParts;                   // C8
		std::uint8_t          subTex;                      // CC
		bool                  permanent;                   // CD
		bool                  parallaxOcclusionShadows;    // CE
		bool                  alphaTesting;                // CF
		bool                  alphaBlending;               // D0
		bool                  multiplicativeBlending;      // D1
		std::uint8_t          parallaxOcclusionMaxPasses;  // D2
		bool                  modelSpace;                  // D3
		bool                  forceFade;                   // D4
		bool                  twoSided;                    // D5
		bool                  preprocessed;                // D6
		bool                  manualSaveLoad;              // D7
		std::uint32_t         sceneGraphIndex;             // D8
		float                 decalLifetime;               // DC
		bool                  dynamic;                     // E0
		bool                  useGbufferNormal;            // E1
	};
	static_assert(sizeof(DECAL_CREATION_DATA) == 0xF0);

	// Decals that are made and removed together.
	class BGSDecalGroup
	{
	public:
		// members
		bool                           permanentGroup;  // 00
		bool                           manualSaveLoad;  // 01
		BSTArray<std::uint32_t>        decalGroup;      // 08
		BSTArray<DECAL_CREATION_DATA*> pendingDecals;   // 20
	};
	static_assert(sizeof(BGSDecalGroup) == 0x38);

	// Makes and keeps the game's decals. Only its singleton and AddDecal are mapped.
	class BGSDecalManager
	{
	public:
		[[nodiscard]] static BGSDecalManager* GetSingleton()
		{
			static REL::Relocation<BGSDecalManager**> singleton{ REL::RelocationID(716374, 2689264, 716374, 4796551) };  // VR: checked
			return *singleton;
		}

		// Adds the decal a_data describes, in a_group when one is given.
		void AddDecal(DECAL_CREATION_DATA& a_data, bool a_force, BGSDecalGroup* a_group)
		{
			using func_t = decltype(&BGSDecalManager::AddDecal);
			static REL::Relocation<func_t> func{ REL::RelocationID(550968, 2193648) };  // VR: checked
			return func(this, a_data, a_force, a_group);
		}

	private:
		BGSDecalManager() = delete;
	};

	// Leaves decals where the particles of an impact land.
	class BGSDecalEmitter
	{
	public:
		// members
		std::int32_t                    decalsToEmit;     // 00
		bool                            finished;         // 04
		BGSImpactData*                  decalImpactData;  // 08
		NiPointer<BSTempEffectParticle> particleData;     // 10
	};
	static_assert(sizeof(BGSDecalEmitter) == 0x18);

	// The node that holds the decals of an object.
	class __declspec(novtable) BGSDecalNode :
		public NiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSDecalNode };
		static constexpr auto VTABLE{ VTABLE::BGSDecalNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BGSDecalNode };

		// members
		BSTArray<NiPointer<BSTempEffect>> decals;               // 140, VR 180
		BSTArray<std::uint32_t>           decalCreationFrames;  // 158, VR 198
		bool                              skinnedNode;          // 170, VR 1B0
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BGSDecalNode) == 0x1C0);
#else
	static_assert(sizeof(BGSDecalNode) == 0x180);
#endif
}
