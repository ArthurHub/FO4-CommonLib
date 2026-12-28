#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiAccumulator.h"
#include "RE/NetImmerse/NiCullingProcess.h"
#include "RE/NetImmerse/NiFrustumPlanes.h"
#include "RE/NetImmerse/NiPlane.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiCamera;

	class BSMultiBound;
	class BSOcclusionPlane;
	class BSPortalGraphEntry;
	class NiBound;

	namespace BSCoreUtils
	{
		struct BSCPUFeatures;
	}

	// A view volume made of several: the view itself, narrowed by portals and cut by occluders.
	struct BSCompoundFrustum
	{
	public:
		enum class Operator
		{
			kNoOp = 0x0,
			kEOL = 0x1,
			kEOLPass = 0x2,
			kEOLFail = 0x3,
			kGroupIntersection = 0x4,
			kGroupUnion = 0x5,
			kGroupEnd = 0x6,
			kPortal = 0x7,
			kOcclusion = 0x8,
			kOcclusionBox = 0x9
		};

		struct FunctionOp
		{
		public:
			// members
			std::int32_t op;  // 00 - an Operator
			std::int32_t jp;  // 04 - the operator to go on with on a pass
			std::int32_t jf;  // 08 - and on a failure
		};
		static_assert(sizeof(FunctionOp) == 0xC);

		/**
		 * Sets the compound frustum to a camera's view: its place, axes and frustum.
		 */
		void SetCamera(NiCamera* a_camera)
		{
			using func_t = decltype(&BSCompoundFrustum::SetCamera);
			static REL::Relocation<func_t> func{ REL::RelocationID(645668, 2276370) };  // VR: checked
			return func(this, a_camera);
		}

		// members
		BSTArray<NiFrustumPlanes>         planes;             // 00
		BSTArray<FunctionOp>              functionOperators;  // 18
		NiFrustumPlanes                   viewFrustum;        // 30
		NiPoint3                          viewPosition;       // A0
		const NiCamera*                   camera;             // B0
		const BSCoreUtils::BSCPUFeatures* cpuFeatures;        // B8
		std::uint32_t                     freePlane;          // C0
		std::uint32_t                     freeOp;             // C4
		std::uint32_t                     firstOp;            // C8
		bool                              skipViewFrustum;    // CC
		bool                              preThreaded;        // CD
	};
	static_assert(sizeof(BSCompoundFrustum) == 0xD0);

	// The game's culling: multibounds, rooms and portals, and an accumulator that gets what is seen.
	class __declspec(novtable) BSCullingProcess :
		public NiCullingProcess  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCullingProcess };
		static constexpr auto VTABLE{ VTABLE::BSCullingProcess };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSCullingProcess };

		enum class CullingType : std::uint32_t
		{
			kNormal = 0x0,
			kAllPass = 0x1,
			kAllFail = 0x2,
			kIgnoreMultiBounds = 0x3,
			kForceMultiBoundsNoUpdate = 0x4
		};

		// Makes one on the game's heap, with no camera and no accumulator. Destroy ends it.
		[[nodiscard]] static BSCullingProcess* Create(NiVisibleArray* a_visibleSet = nullptr)
		{
			auto* process = static_cast<BSCullingProcess*>(aligned_alloc(0x10, sizeof(BSCullingProcess)));
			return process ? process->ctor(a_visibleSet) : nullptr;
		}

		// The game's deleting destructor, which also lets go of accumulator.
		void Destroy()
		{
			using func_t = void (BSCullingProcess::*)(std::uint32_t);
			REL::RelocateVirtual<func_t>(0x18, 0x1A, this, 1u);
		}

		// add
		void AppendNonAccum(NiAVObject& a_object)  // 1C
		{
			REL::RelocateVirtual<decltype(&BSCullingProcess::AppendNonAccum)>(0x1C, 0x1E, this, a_object);
		}

		[[nodiscard]] bool TestBaseVisibility(BSMultiBound& a_bound)  // 1D
		{
			using func_t = bool (BSCullingProcess::*)(BSMultiBound&);
			return REL::RelocateVirtual<func_t>(0x1D, 0x1F, this, a_bound);
		}

		[[nodiscard]] bool TestBaseVisibility(BSOcclusionPlane& a_plane)  // 1E
		{
			using func_t = bool (BSCullingProcess::*)(BSOcclusionPlane&);
			return REL::RelocateVirtual<func_t>(0x1E, 0x20, this, a_plane);
		}

		[[nodiscard]] bool TestBaseVisibility(const NiBound& a_bound)  // 1F
		{
			using func_t = bool (BSCullingProcess::*)(const NiBound&);
			return REL::RelocateVirtual<func_t>(0x1F, 0x21, this, a_bound);
		}

		void SetAccumulator(NiAccumulator* a_accumulator)
		{
			using func_t = decltype(&BSCullingProcess::SetAccumulator);
			static REL::Relocation<func_t> func{ REL::RelocationID(236955, 2275930) };  // VR: tested
			return func(this, a_accumulator);
		}

		/**
		 * Culls a_object and what is under it as the process's camera sees it; what is seen goes to the accumulator.
		 */
		void Process(NiAVObject* a_object)
		{
			using func_t = decltype(&BSCullingProcess::Process);
			static REL::Relocation<func_t> func{ REL::VariantID(409428, 2275931, 0x1D4DA00) };  // VR: verified
			return func(this, a_object);
		}

		// members
		BSTHashMap<NiAVObject*, bool> roomSharedMap;      // 120
		BSPortalGraphEntry*           portalGraphEntry;   // 150
		CullingType                   cullMode;           // 158
		CullingType                   typeStack[10];      // 15C
		std::uint32_t                 typeStackIndex;     // 184
		BSCompoundFrustum*            compoundFrustum;    // 188
		NiPointer<NiAccumulator>      accumulator;        // 190
		bool                          recurseToGeometry;  // 198

	private:
		BSCullingProcess* ctor(NiVisibleArray* a_visibleSet)
		{
			using func_t = decltype(&BSCullingProcess::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(423200, 2275928) };  // VR: tested
			return func(this, a_visibleSet);
		}
	};
	static_assert(sizeof(BSCullingProcess) == 0x1A0);

	/**
	 * Culls to a sphere around a camera, in two halves (SetCamera).
	 */
	class __declspec(novtable) BSParabolicCullingProcess :
		public BSCullingProcess  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSParabolicCullingProcess };
		static constexpr auto VTABLE{ VTABLE::BSParabolicCullingProcess };

		/**
		 * Culls to the sphere of a_radius around a_camera, in two halves, as a point light's shadow map sees it. a_keepFirst also
		 * keeps a reference to a_camera, unless one is kept already.
		 */
		void SetCamera(NiCamera* a_camera, float a_radius, bool a_keepFirst)
		{
			using func_t = decltype(&BSParabolicCullingProcess::SetCamera);
			static REL::Relocation<func_t> func{ REL::RelocationID(887695, 2321120, 887695, 4507612) };  // VR: verified
			return func(this, a_camera, a_radius, a_keepFirst);
		}

		/**
		 * Tests a bound against SetCamera's sphere: 0 for outside, else 1; while the pointer at 1A8 is set, 3 for one that isn't wholly in
		 * front of the camera.
		 */
		[[nodiscard]] std::uint32_t TestParabolicCulling(const NiBound& a_bound)
		{
			using func_t = decltype(&BSParabolicCullingProcess::TestParabolicCulling);
			static REL::Relocation<func_t> func{ REL::RelocationID(580593, 2321127, 580593, 4507619) };  // VR: tested
			return func(this, a_bound);
		}

		// members
		float               unk1A0;       // 1A0 - SetCamera writes the radius here too
		void*               unk1A8;       // 1A8 - TestParabolicCulling answers 3 only while it is set
		NiPlane             plane;        // 1B0 - between the halves: through the camera, facing its way
		NiPoint3            center;       // 1C0
		float               radius;       // 1CC
		std::uint64_t       unk1D0;       // 1D0
		NiPointer<NiCamera> firstCamera;  // 1D8 - what SetCamera's a_keepFirst has kept
	};
	static_assert(sizeof(BSParabolicCullingProcess) == 0x1E0);

	/**
	 * A BSCullingProcess of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSGeometryListCullingProcess :
		public BSCullingProcess  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGeometryListCullingProcess };
		static constexpr auto VTABLE{ VTABLE::BSGeometryListCullingProcess };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk1A0[0x70];  // VR 1A0
#else
		std::uint8_t unk1A0[0x88];  // 1A0
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSGeometryListCullingProcess) == 0x210);
#else
	static_assert(sizeof(BSGeometryListCullingProcess) == 0x228);
#endif
}
