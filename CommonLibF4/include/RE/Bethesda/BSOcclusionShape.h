#pragma once

#include "RE/Bethesda/BSMultiBound.h"
#include "RE/NetImmerse/NiFrustumPlanes.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSPortalSharedNode;

	// What hides the things behind it from the culling.
	class __declspec(novtable) BSOcclusionShape :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSOcclusionShape };
		static constexpr auto VTABLE{ VTABLE::BSOcclusionShape };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSOcclusionShape };

		// add
		[[nodiscard]] bool GetIsPlane() const  // 28
		{
			return REL::RelocateVirtual<decltype(&BSOcclusionShape::GetIsPlane)>(0x28, 0x2A, this);
		}

		[[nodiscard]] bool GetIsBox() const  // 29
		{
			return REL::RelocateVirtual<decltype(&BSOcclusionShape::GetIsBox)>(0x29, 0x2B, this);
		}

		// members
		NiPoint3A                         center;         // 10
		NiMatrix3                         rotation;       // 20
		BSMultiBoundShape::BSMBCullResult cullResult;     // 50
		bool                              dirtyVertices;  // 54
	};
	static_assert(sizeof(BSOcclusionShape) == 0x60);

	class __declspec(novtable) BSOcclusionBox :
		public BSOcclusionShape  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSOcclusionBox };
		static constexpr auto VTABLE{ VTABLE::BSOcclusionBox };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSOcclusionBox };

		// members
		NiPoint3A          halfExtents;             // 060
		NiFrustumPlanes    cachedPlanes[2];         // 070
		NiPoint3A          cachedVertices[8];       // 150
		BSMultiBoundShape* mbShape;                 // 1D0
		bool               disabledPlanes[12];      // 1D8
		std::int32_t       secondaryFacePlanes[6];  // 1E4
		std::uint32_t      hullIndex[8];            // 1FC
		std::uint32_t      hullLength;              // 21C
	};
	static_assert(sizeof(BSOcclusionBox) == 0x220);

	class __declspec(novtable) BSOcclusionPlane :
		public BSOcclusionShape  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSOcclusionPlane };
		static constexpr auto VTABLE{ VTABLE::BSOcclusionPlane };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSOcclusionPlane };

		enum class LINK
		{
			kXNeg = 0x0,
			kXPos = 0x1,
			kZNeg = 0x2,
			kZPos = 0x3
		};

		enum class LINKTYPE
		{
			kNone = 0x0,
			kParent = 0x1,
			kChild = 0x2
		};

		// members
		NiPoint2          halfExtents;        // 060
		NiFrustumPlanes   cachedPlanes;       // 068
		NiPoint3          cachedVertices[4];  // 0D8
		bool              disabledPlanes[4];  // 108
		bool              twoSides;           // 10C
		BSOcclusionPlane* linkedPlanes[4];    // 110 - by LINK
	};
	static_assert(sizeof(BSOcclusionPlane) == 0x130);

	// An opening between two rooms, or between a room and the outside.
	class __declspec(novtable) BSPortal :
		public BSOcclusionPlane  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPortal };
		static constexpr auto VTABLE{ VTABLE::BSPortal };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPortal };

		// members
		BSMultiBoundRoom*             multiBoundRoom[2];  // 130
		NiPointer<BSPortalSharedNode> sharedGeometry;     // 140
	};
	static_assert(sizeof(BSPortal) == 0x150);
}
