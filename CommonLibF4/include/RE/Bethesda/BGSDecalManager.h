#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class NiMatrix3;

	class BGSDecalEmitter;
	class BGSDecalNode;
	class BGSImpactData;
	class BGSTextureSet;
	class BSMultiBound;
	class BSTempEffect;
	class BSTempEffectParticle;
	class NiAVObject;
	class TESObjectCELL;

	// What a decal is made from.
	class DECAL_CREATION_DATA
	{
	public:
		/**
		 * The constructor: no decal yet, nothing set. No twin was found on 1.10.984 and later.
		 */
		[[nodiscard]] DECAL_CREATION_DATA* ctor()
		{
			using func_t = decltype(&DECAL_CREATION_DATA::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(78669, 0) };  // VR: checked
			return func(this);
		}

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
		F4_HEAP_REDEFINE_NEW(BGSDecalGroup);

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
			static REL::Relocation<func_t> func{ REL::RelocationID(550968, 2193648) };  // VR: tested
			return func(this, a_data, a_force, a_group);
		}

		/**
		 * Removes the decals that are kept with their references. 1.10.984 and later don't have the function.
		 */
		void RemoveAllPermanentDecals()
		{
			using func_t = decltype(&BGSDecalManager::RemoveAllPermanentDecals);
			static REL::Relocation<func_t> func{ REL::RelocationID(765386, 0) };  // VR: checked
			return func(this);
		}

		/**
		 * Makes a decal on an actor's skin, on each shape it touches.
		 */
		void InitializeSkinnedDecal(DECAL_CREATION_DATA& a_data)
		{
			using func_t = decltype(&BGSDecalManager::InitializeSkinnedDecal);
			static REL::Relocation<func_t> func{ REL::RelocationID(451104, 2193651) };  // VR: checked
			return func(this, a_data);
		}

		// members
		std::uint32_t unk0000;                 // 0000
		std::uint32_t decalsThisFrame;         // 0004 - AddDecal stops at the setting's count
		std::uint32_t skinnedDecalsThisFrame;  // 0008
		std::uint32_t decalCount;              // 000C
		std::uint32_t skinnedDecalCount;       // 0010
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte unk0014[0x1F00 - 0x14];  // 0014 - the queue of skinned decals other threads ask for
#else
		std::byte unk0014[0x2100 - 0x14];  // 0014 - the queue of skinned decals other threads ask for
#endif
		std::byte                         unk2100[0x80];        // 2100, VR 1F00 (200 lower from here on)
		BSTArray<BGSDecalEmitter*>        decalEmitters;        // 2180
		BSTArray<NiPointer<BGSDecalNode>> decalNodes;           // 2198
		std::uint32_t                     decalNodeRemoveIter;  // 21B0
		BSTArray<NiPointer<BSTempEffect>> decals;               // 21B8 - a ring: the oldest makes room for a new one
		std::uint32_t                     nextDecalWriteIndex;  // 21D0 - in decals
		BSTArray<NiPointer<BSTempEffect>> permanentDecals;      // 21D8
		std::uint32_t                     dynamicObjects[63];   // 21F0 - how many of decals are on each dynamic object's group

	private:
		BGSDecalManager() = delete;
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(BGSDecalManager, decals) == 0x1FB8);
#else
	static_assert(offsetof(BGSDecalManager, decals) == 0x21B8);
#endif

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

	namespace BSDeferredDecal
	{
		/**
		 * A decal that the deferred renderer projects on what is in its box. ShadowSceneNode holds those of the scene.
		 */
		struct __declspec(novtable) BSDFDecal :
			public NiRefObject  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSDeferredDecal__BSDFDecal };
			static constexpr auto VTABLE{ VTABLE::BSDeferredDecal__BSDFDecal };

			F4_HEAP_REDEFINE_ALIGNED_NEW(BSDFDecal);

			/**
			 * The constructor. a_texture is an array of ten texture handles, which are moved into the decal and null after it. Only the decal
			 * with a_index 0 gets a multibound.
			 */
			[[nodiscard]] BSDFDecal* ctor(const NiPoint3& a_position, const NiMatrix3& a_rotation, const DECAL_CREATION_DATA& a_data, void* a_texture, std::uint16_t a_index)
			{
				using func_t = decltype(&BSDFDecal::ctor);
				static REL::Relocation<func_t> func{ REL::RelocationID(186253, 2317450) };  // VR: checked
				return func(this, a_position, a_rotation, a_data, a_texture, a_index);
			}

			// members
			std::uintptr_t        textures[10];                // 10 - BSResource::RHandleType of BSTextureDB
			NiPointer<NiAVObject> dynamicObject;               // 60 - what the decal moves with, or null
			BSMultiBound*         multiBound;                  // 68
			NiMatrix3             projection;                  // 70
			NiPoint3A             origin;                      // A0
			float                 width;                       // B0
			float                 height;                      // B4
			float                 depth;                       // B8
			float                 parallaxOcclusionScale;      // BC
			float                 alpha;                       // C0
			std::uint16_t         stencilRef;                  // C4
			std::uint8_t          subTex;                      // C6
			std::uint8_t          parallaxOcclusionMaxPasses;  // C7
			bool                  multiplicative;              // C8
			bool                  useGbufferNormal;            // C9
			bool                  firstInstance;               // CA
			bool                  intersectsFrustum;           // CB
			bool                  parallaxOcclusionShadows;    // CC
		};
		static_assert(sizeof(BSDFDecal) == 0xD0);

		/**
		 * What the shaders get for one deferred decal, as it lies in the structured buffer the decals are drawn from. The name is ours.
		 */
		struct DecalShaderData
		{
		public:
			/**
			 * Fills it from a decal. a_worldLight also looks for the direction of the light on a decal with parallax shadows. The name is
			 * ours.
			 */
			void Set(const BSDFDecal* a_decal, bool a_worldLight)
			{
				using func_t = decltype(&DecalShaderData::Set);
				static REL::Relocation<func_t> func{ REL::VariantID(1422094, 2318403, 0x28643B0) };  // VR: tested
				return func(this, a_decal, a_worldLight);
			}

			// members
			NiTransform   dynamicObjectWorld;  // 00 - of what the decal moves with, the identity for a decal of the world
			NiMatrix3     projection;          // 40
			NiPoint3      origin;              // 70
			float         width;               // 7C
			float         height;              // 80
			float         depth;               // 84
			float         alpha;               // 88
			std::uint32_t stencilRef;          // 8C - 0 for a decal of the world
			std::uint32_t subTex;              // 90
			NiPoint3      lightDirection;      // 94 - zero without a_worldLight
		};
		static_assert(sizeof(DecalShaderData) == 0xA0);
	}
}
