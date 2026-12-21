#pragma once

#include "RE/Bethesda/BSCullingProcess.h"
#include "RE/Bethesda/BSMultiBound.h"
#include "RE/Bethesda/BSOcclusionShape.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTPointerList.h"

namespace RE
{
	// The geometry two rooms see through the portal between them.
	class __declspec(novtable) BSPortalSharedNode :
		public NiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPortalSharedNode };
		static constexpr auto VTABLE{ VTABLE::BSPortalSharedNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPortalSharedNode };

		// members
		BSTArray<BSLight*> lights;  // 140, VR 180
		BSPortal*          portal;  // 158, VR 198
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSPortalSharedNode) == 0x1A0);
#else
	static_assert(sizeof(BSPortalSharedNode) == 0x160);
#endif

	// The rooms, portals and occluders of a cell.
	class __declspec(novtable) BSPortalGraph :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPortalGraph };
		static constexpr auto VTABLE{ VTABLE::BSPortalGraph };

		// members
		NiTPointerList<BSOcclusionShape*>     occluderList;             // 10
		NiTPointerList<BSPortal*>             portalList;               // 28
		BSTArray<NiPointer<BSMultiBoundRoom>> multiBoundRoomList;       // 40
		BSTArray<NiPointer<NiAVObject>>       alwaysRenderChildren;     // 58
		NiPointer<NiNode>                     portalNodeRoot;           // 70
		BSTArray<NiPointer<NiAVObject>>       attachAlwaysRenderQueue;  // 78
		BSTArray<NiPointer<NiAVObject>>       detachAlwaysRenderQueue;  // 90
		BSTArray<NiPointer<NiNode>>           unboundNodes;             // A8
		std::uint32_t                         worldID;                  // C0
	};
	static_assert(sizeof(BSPortalGraph) == 0xC8);

	// What one camera sees of a portal graph.
	class __declspec(novtable) BSPortalGraphEntry :
		public NiRefObject  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPortalGraphEntry };
		static constexpr auto VTABLE{ VTABLE::BSPortalGraphEntry };

		enum class PGE_ROOTVIS
		{
			kFrustum = 0x0,
			kSphere = 0x1,
			kHemiSphere = 0x2
		};

		// members
		BSPortalGraph*                              portalGraph;              // 010
		BSTArray<NiPointer<BSMultiBoundRoom>>       multiBoundRoomAccumList;  // 018
		NiPointer<BSMultiBoundRoom>                 multiBoundRoomRoot;       // 030
		BSTHashMap<const void*, BSCompoundFrustum*> visibilityMap;            // 038
		BSCompoundFrustum                           compoundFrustum;          // 068
		bool                                        visibleUnboundSpace;      // 138
		bool                                        enableAccumulation;       // 139
		PGE_ROOTVIS                                 rootVisibilityType;       // 13C
		std::uint32_t                               worldID;                  // 140
	};
	static_assert(sizeof(BSPortalGraphEntry) == 0x148);
}
