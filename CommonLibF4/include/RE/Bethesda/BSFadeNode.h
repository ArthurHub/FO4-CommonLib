#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSGeometry;
	class BSLight;

	class BSShaderPropertyLightData
	{
	public:
		// members
		std::uint32_t      lightListFence;    // 00
		std::uint32_t      shadowAccumFlags;  // 04
		std::uint32_t      lightListChanged;  // 08
		BSTArray<BSLight*> lightList;         // 10
	};
	static_assert(sizeof(BSShaderPropertyLightData) == 0x28);

	class __declspec(novtable) BSFadeNode :
		public NiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFadeNode };
		static constexpr auto VTABLE{ VTABLE::BSFadeNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSFadeNode };

		struct FlattenedGeometryData
		{
		public:
			// members
			NiBound               bound;     // 00
			NiPointer<BSGeometry> geometry;  // 10
			std::uint32_t         flags;     // 18
		};
		static_assert(sizeof(FlattenedGeometryData) == 0x20);

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                                                         \
	BSShaderPropertyLightData                                        lightData;              /*140*/ \
	BSTArray<FlattenedGeometryData>                                  geomArray;              /*168*/ \
	BSTArray<NiBound, BSTAlignedHeapArrayAllocator<0x10>::Allocator> mergedGeomBounds;       /*180*/ \
	float                                                            nearDistSqr;            /*198*/ \
	float                                                            farDistSqr;             /*19C*/ \
	float                                                            currentFade;            /*1A0*/ \
	float                                                            currentDecalFade;       /*1A4*/ \
	float                                                            boundRadius;            /*1A8*/ \
	float                                                            timeSinceUpdate;        /*1AC*/ \
	std::int32_t                                                     frameCounter;           /*1B0*/ \
	float                                                            previousMaxA;           /*1B4*/ \
	float                                                            currentShaderLODLevel;  /*1B8*/ \
	float                                                            previousShaderLODLevel; /*1BC*/
            RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x80);

		/**
		 * Makes a fade node as the game does, with no children: keep it in a NiPointer.
		 */
		[[nodiscard]] static BSFadeNode* Create()
		{
			auto* node = static_cast<BSFadeNode*>(aligned_alloc(0x10, REL::Module::IsVR() ? 0x200 : 0x1C0));
			return node ? node->ctor() : nullptr;
		}

		// Merges the bounds of the geometry under the node into its world bound, for culling.
		void MergeWorldBounds()
		{
			using func_t = decltype(&BSFadeNode::MergeWorldBounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(1012658, 2316484) };  // VR: tested
			return func(this);
		}

		// Rebuilds the node's flattened geometry array (geomArray) from the geometry under it, for culling.
		// a_unk is compared with a field of the node first; the player's root takes 1.
		bool UpdateGeomArray(std::uint32_t a_unk)
		{
			using func_t = decltype(&BSFadeNode::UpdateGeomArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(1572609, 2316480) };  // VR: tested
			return func(this, a_unk);
		}

		[[nodiscard]] inline RUNTIME_DATA& GetFadeNodeRuntimeData() noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, 0x140, 0x180);
		}

		[[nodiscard]] inline const RUNTIME_DATA& GetFadeNodeRuntimeData() const noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, 0x140, 0x180);
		}

	private:
		BSFadeNode* ctor()
		{
			using func_t = decltype(&BSFadeNode::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(668955, 2316455) };  // VR: tested
			return func(this);
		}

	public:
		// members
#if !defined(ENABLE_FALLOUT_VR) || ((!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)))
		RUNTIME_DATA_CONTENT
#endif
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSFadeNode) == 0x1C0);
#elif (!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4))
	static_assert(sizeof(BSFadeNode) == 0x200);
#endif
}
#undef RUNTIME_DATA_CONTENT
