#pragma once

#include "RE/Bethesda/BSCullingProcess.h"
#include "RE/Bethesda/BSGeometry.h"
#include "RE/Bethesda/BSNiNode.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiBound.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTPointerList.h"

namespace RE
{
	class BSLight;
	class BSMultiBound;
	class BSMultiBoundRoom;
	class BSOcclusionShape;
	class BSPortal;
	class NiFrustumPlanes;
	class NiPlane;
	class NiTransform;

	// The volume of a multibound. Flat slots in the comments; FO4VR's are two higher, as all of NiObject's derived ones.
	class __declspec(novtable) BSMultiBoundShape :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiBoundShape };
		static constexpr auto VTABLE{ VTABLE::BSMultiBoundShape };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiBoundShape };

		enum class BSMBCullResult
		{
			kUntested = 0x0,
			kVisible = 0x1,
			kCulled = 0x2,
			kOccluded = 0x3
		};

		enum class BSMBIntersectResult
		{
			kNone = 0x0,
			kPartial = 0x1,
			kContainsTarget = 0x2
		};

		enum class BSMBShapeType
		{
			kInvalid = 0x0,
			kAABB = 0x1,
			kOBB = 0x2,
			kSphere = 0x3,
			kCapsule = 0x4
		};

		// add
		[[nodiscard]] BSMBShapeType QType()  // 28
		{
			return REL::RelocateVirtual<decltype(&BSMultiBoundShape::QType)>(0x28, 0x2A, this);
		}

		[[nodiscard]] float QMultiBoundRadius()  // 29
		{
			return REL::RelocateVirtual<decltype(&BSMultiBoundShape::QMultiBoundRadius)>(0x29, 0x2B, this);
		}

		[[nodiscard]] BSMBIntersectResult CheckBound(BSMultiBound& a_targetBound)  // 2A
		{
			using func_t = BSMBIntersectResult (BSMultiBoundShape::*)(BSMultiBound&);
			return REL::RelocateVirtual<func_t>(0x2A, 0x2C, this, a_targetBound);
		}

		[[nodiscard]] BSMBIntersectResult CheckBound(const NiBound& a_targetBound)  // 2B
		{
			using func_t = BSMBIntersectResult (BSMultiBoundShape::*)(const NiBound&);
			return REL::RelocateVirtual<func_t>(0x2B, 0x2D, this, a_targetBound);
		}

		[[nodiscard]] bool WithinFrustum(const NiFrustumPlanes& a_planes)  // 2C
		{
			return REL::RelocateVirtual<decltype(&BSMultiBoundShape::WithinFrustum)>(0x2C, 0x2E, this, a_planes);
		}

		[[nodiscard]] bool CompletelyWithinFrustum(const NiFrustumPlanes& a_planes)  // 2D
		{
			return REL::RelocateVirtual<decltype(&BSMultiBoundShape::CompletelyWithinFrustum)>(0x2D, 0x2F, this, a_planes);
		}

		void GetNiBound(NiBound& a_bound)  // 2E
		{
			REL::RelocateVirtual<decltype(&BSMultiBoundShape::GetNiBound)>(0x2E, 0x30, this, a_bound);
		}

		[[nodiscard]] bool GetPointWithin(const NiPoint3& a_point)  // 2F
		{
			return REL::RelocateVirtual<decltype(&BSMultiBoundShape::GetPointWithin)>(0x2F, 0x31, this, a_point);
		}

		void SetCenter(const NiPoint3& a_center)  // 30
		{
			REL::RelocateVirtual<decltype(&BSMultiBoundShape::SetCenter)>(0x30, 0x32, this, a_center);
		}

		void MoveToWorld(const NiTransform& a_world)  // 31
		{
			REL::RelocateVirtual<decltype(&BSMultiBoundShape::MoveToWorld)>(0x31, 0x33, this, a_world);
		}

		// members
		BSMBCullResult cullResult;  // 10
	};
	static_assert(sizeof(BSMultiBoundShape) == 0x18);

	class __declspec(novtable) BSMultiBoundAABB :
		public BSMultiBoundShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiBoundAABB };
		static constexpr auto VTABLE{ VTABLE::BSMultiBoundAABB };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiBoundAABB };

		// add
		[[nodiscard]] bool IntersectPlane(const NiPlane& a_plane)  // 32
		{
			return REL::RelocateVirtual<decltype(&BSMultiBoundAABB::IntersectPlane)>(0x32, 0x34, this, a_plane);
		}

		// members
		NiPoint3A center;       // 20
		NiPoint3A halfExtents;  // 30
	};
	static_assert(sizeof(BSMultiBoundAABB) == 0x40);

	/**
	 * A sphere volume: 0x28 on all four runtimes (CreateObject's allocation).
	 */
	class __declspec(novtable) BSMultiBoundSphere :
		public BSMultiBoundShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiBoundSphere };
		static constexpr auto VTABLE{ VTABLE::BSMultiBoundSphere };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiBoundSphere };

		// members
		NiPoint3 center;  // 18 - SetCenter writes it, GetNiBound reads it
		float    radius;  // 24 - QMultiBoundRadius returns it
	};
	static_assert(sizeof(BSMultiBoundSphere) == 0x28);

	/**
	 * A capsule volume: 0x38 on all four runtimes (CreateObject's allocation). Most of its shape
	 * virtuals are stubs.
	 */
	class __declspec(novtable) BSMultiBoundCapsule :
		public BSMultiBoundShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiBoundCapsule };
		static constexpr auto VTABLE{ VTABLE::BSMultiBoundCapsule };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiBoundCapsule };

		// members
		NiPoint3      pointA;  // 18
		NiPoint3      pointB;  // 24
		float         radius;  // 30 - QMultiBoundRadius returns it
		std::uint32_t unk34;   // 34
	};
	static_assert(sizeof(BSMultiBoundCapsule) == 0x38);

	// A volume with a shape, shared by the nodes and rooms in it.
	class __declspec(novtable) BSMultiBound :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiBound };
		static constexpr auto VTABLE{ VTABLE::BSMultiBound };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiBound };

		// members
		std::uint32_t                boundFrameCount;  // 10
		NiPointer<BSMultiBoundShape> shape;            // 18
	};
	static_assert(sizeof(BSMultiBound) == 0x20);

	// A node whose children are culled by a volume instead of their bounds.
	class __declspec(novtable) BSMultiBoundNode :
		public BSNiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiBoundNode };
		static constexpr auto VTABLE{ VTABLE::BSMultiBoundNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiBoundNode };

		// add
		[[nodiscard]] BSMultiBoundRoom* GetMultiBoundRoom()  // 43
		{
			return REL::RelocateVirtual<decltype(&BSMultiBoundNode::GetMultiBoundRoom)>(0x43, 0x46, this);
		}

		// The three below go straight to the shape of multiBound: call them only with both set.
		[[nodiscard]] bool QPointWithin(const NiPoint3& a_point)  // 44
		{
			return REL::RelocateVirtual<decltype(&BSMultiBoundNode::QPointWithin)>(0x44, 0x47, this, a_point);
		}

		[[nodiscard]] BSMultiBoundShape::BSMBIntersectResult CheckBound(BSMultiBound& a_targetBound)  // 45
		{
			using func_t = BSMultiBoundShape::BSMBIntersectResult (BSMultiBoundNode::*)(BSMultiBound&);
			return REL::RelocateVirtual<func_t>(0x45, 0x48, this, a_targetBound);
		}

		[[nodiscard]] BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound& a_targetBound)  // 46
		{
			using func_t = BSMultiBoundShape::BSMBIntersectResult (BSMultiBoundNode::*)(const NiBound&);
			return REL::RelocateVirtual<func_t>(0x46, 0x49, this, a_targetBound);
		}

		[[nodiscard]] NiPointer<BSMultiBound>& GetMultiBound() noexcept
		{
			return REL::RelocateMember<NiPointer<BSMultiBound>>(this, 0x140, 0x180);
		}

		[[nodiscard]] const NiPointer<BSMultiBound>& GetMultiBound() const noexcept
		{
			return REL::RelocateMember<const NiPointer<BSMultiBound>>(this, 0x140, 0x180);
		}

		// members
		NiPointer<BSMultiBound>                                    multiBound;     // 140, VR 180
		REX::EnumSet<BSCullingProcess::CullingType, std::uint32_t> cullingMode;    // 148, VR 188
		float                                                      lastAccumTime;  // 14C, VR 18C
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSMultiBoundNode) == 0x190);
#else
	static_assert(sizeof(BSMultiBoundNode) == 0x150);
#endif

	// A room of an interior's portal graph.
	class __declspec(novtable) BSMultiBoundRoom :
		public BSMultiBoundNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiBoundRoom };
		static constexpr auto VTABLE{ VTABLE::BSMultiBoundRoom };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiBoundRoom };

		// members
		NiTPointerList<BSPortal*>               portalList;            // 150, VR 190
		NiTPointerList<BSOcclusionShape*>       occluderList;          // 168, VR 1A8
		NiTPointerList<NiPointer<BSMultiBound>> joinedMultiBoundList;  // 180, VR 1C0
		BSTArray<BSLight*>                      lights;                // 198, VR 1D8
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSMultiBoundRoom) == 0x1F0);
#else
	static_assert(sizeof(BSMultiBoundRoom) == 0x1B0);
#endif

	/**
	 * A BSMultiBoundAABB of the engine's.
	 */
	class __declspec(novtable) BSMultiBoundOBB :
		public BSMultiBoundAABB  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiBoundOBB };
		static constexpr auto VTABLE{ VTABLE::BSMultiBoundOBB };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiBoundOBB };

		// members
		NiMatrix3 rotation;  // 40
	};
	static_assert(sizeof(BSMultiBoundOBB) == 0x70);

	/**
	 * Instances of a BSMultiStreamInstanceTriShape that are culled as one: the box around them.
	 */
	struct BSMultiStreamInstanceTriShape::InstanceGroup :
		public BSMultiBoundAABB  // 00
	{
	public:
		// members
		BSGraphics::Buffer* instanceBuffer;  // 40
		std::uint32_t       triangleCount;   // 48 - of all instances
		std::uint32_t       instanceCount;   // 4C
		bool                visible;         // 50 - CullGroups' answer for the next draw
		bool                hidden;          // 51 - by the precomputed visibility: CullGroups passes it over
	};
	static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60);
}
