#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiBound.h"
#include "RE/NetImmerse/NiFrustum.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRect.h"

namespace RE
{
	class NiFrustum;

	class __declspec(novtable) NiCamera :
		public NiAVObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCamera };
		static constexpr auto VTABLE{ VTABLE::NiCamera };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiCamera };

		virtual ~NiCamera();  // 00

		// override
		virtual const NiRTTI* GetRTTI() const override;  // 02

		// Makes a camera as the game does, without a reference to it: keep it in a NiPointer. FO4VR's can have a view per
		// eye; the flat game has no use for a_numViews.
		[[nodiscard]] static NiCamera* Create(std::uint32_t a_numViews = 1)
		{
			auto* camera = static_cast<NiCamera*>(aligned_alloc(0x10, REL::Module::IsVR() ? 0x230 : 0x1A0));
			return camera ? camera->ctor(a_numViews) : nullptr;
		}

		// Whether some of a_bound is in what a_camera sees. Keeps the planes of the last camera asked for in a frame: for the
		// game's main thread.
		[[nodiscard]] static bool BoundInFrustum(const NiBound& a_bound, NiCamera* a_camera)
		{
			using func_t = decltype(&NiCamera::BoundInFrustum);
			static REL::Relocation<func_t> func{ REL::RelocationID(781526, 2194525) };  // VR: verified
			return func(a_bound, a_camera);
		}

		[[nodiscard]] bool NodeInFrustum(const NiAVObject* a_object) { return a_object && BoundInFrustum(a_object->worldBound, this); }

		[[nodiscard]] bool PointInFrustum(const NiPoint3& a_point, float a_radius)
		{
			NiBound bound;
			bound.center = a_point;
			bound.fRadius = a_radius;
			return BoundInFrustum(bound, this);
		}

		// Where a_point is on the screen: x from the left and y from the bottom, both from 0 to 1 inside a_port, and its depth.
		// A point behind the camera gives true too, at the place it would have as far ahead: check the side first, it is behind
		// when the fourth row of a_worldToCam times the point is below 0. False, with nothing written, only when that is within a_zeroTolerance of 0.
		static bool WorldPtToScreenPt3(const float (&a_worldToCam)[4][4], const NiRect<float>& a_port, const NiPoint3& a_point, float& a_x, float& a_y, float& a_z, float a_zeroTolerance = 1e-5F)
		{
			using func_t = bool (*)(const float(&)[4][4], const NiRect<float>&, const NiPoint3&, float&, float&, float&, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(109441, 2270344) };  // VR: tested
			return func(a_worldToCam, a_port, a_point, a_x, a_y, a_z, a_zeroTolerance);
		}

		bool WorldPtToScreenPt3(const NiPoint3& a_point, float& a_x, float& a_y, float& a_z, float a_zeroTolerance = 1e-5F) const
		{
			return WorldPtToScreenPt3(GetWorldToCam(), GetPort(), a_point, a_x, a_y, a_z, a_zeroTolerance);
		}

		// The line of sight through a point of the view plane one unit in front of the camera: a_x to the right and a_y
		// up, 0 0 being the middle of the view (not the port's 0 to 1). The direction comes back unit length.
		void ViewPointToRay(float a_x, float a_y, NiPoint3& a_origin, NiPoint3& a_direction)
		{
			using func_t = decltype(&NiCamera::ViewPointToRay);
			static REL::Relocation<func_t> func{ REL::RelocationID(460613, 2270338) };  // VR: tested
			return func(this, a_x, a_y, a_origin, a_direction);
		}

		// Takes a_frustum over, for every view of the camera, with the near distance kept above minNearPlaneDist and the far
		// one over maxFarNearRatio.
		void SetViewFrustum(const NiFrustum& a_frustum)
		{
			using func_t = decltype(&NiCamera::SetViewFrustum);
			static REL::Relocation<func_t> func{ REL::RelocationID(24787, 2270334) };  // VR: tested
			return func(this, a_frustum);
		}

		[[nodiscard]] const float (&GetWorldToCam() const noexcept)[4][4]
		{
			return REL::RelocateMember<const float[4][4]>(this, 0x120, 0x160);
		}

		// FO4VR's is the one around every view, which the culling uses.
		[[nodiscard]] const NiFrustum& GetViewFrustum() const noexcept
		{
			return REL::Module::IsVR() ? *REL::RelocateMember<const NiFrustum* const>(this, 0x200) : REL::RelocateMember<const NiFrustum>(this, 0x160);
		}

		[[nodiscard]] const NiRect<float>& GetPort() const noexcept
		{
			return REL::RelocateMember<const NiRect<float>>(this, 0x184, 0x214);
		}

		/**
		 * The world ray through a pixel of a window of a_width by a_height; false for a pixel outside the camera's port.
		 */
		[[nodiscard]] bool WindowPointToRay(std::int32_t a_x, std::int32_t a_y, NiPoint3& a_origin, NiPoint3& a_direction, float a_width, float a_height)
		{
			using func_t = decltype(&NiCamera::WindowPointToRay);
			static REL::Relocation<func_t> func{ REL::RelocationID(1351962, 2270337) };  // VR: verified
			return func(this, a_x, a_y, a_origin, a_direction, a_width, a_height);
		}

		/**
		 * Turns the camera to look at a world point; false when it is too close to it.
		 */
		[[nodiscard]] bool LookAtWorldPoint(const NiPoint3& a_point, const NiPoint3& a_up)
		{
			using func_t = decltype(&NiCamera::LookAtWorldPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(702948, 2270336) };  // VR: tested
			return func(this, a_point, a_up);
		}

		/**
		 * Puts a frustum into a_combined, with its near plane kept within the camera's limits. FO4VR only; the name is
		 * ours.
		 */
		void SetCombinedFrustum(const NiFrustum& a_frustum, NiFrustum& a_combined)
		{
			using func_t = decltype(&NiCamera::SetCombinedFrustum);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1C2BEE0) };  // VR: checked
			return func(this, a_frustum, a_combined);
		}

		/**
		 * SetCombinedFrustum for the camera's own (VR's +200), which holds both eyes and which the culling reads.
		 * BSShaderUtil::SetCameraFOV does it when both eyes are drawn. FO4VR only; the name is ours.
		 */
		void SetOwnCombinedFrustum(const NiFrustum& a_frustum)
		{
			using func_t = decltype(&NiCamera::SetOwnCombinedFrustum);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1C2BF80) };  // VR: checked
			return func(this, a_frustum);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
		// VR's camera renders several views (the constructor takes their count): a frustum per view, with
		// viewFrustum pointing at the current one, after the 0x40 bytes VR adds to NiAVObject. Read from
		// Fallout4VR.exe: the constructor 0x1C2BAD0 (allocations are 0x230), the destructor 0x1C2BDC0,
		// SetViewFrustum 0x1C2BFA0 (writes every view's frustum and *viewFrustum, clamped by minNearPlaneDist /
		// maxFarNearRatio), WorldPtToScreenPt3 0x1C2D860 (worldToCam, port).
		std::uint32_t       pad120[0x10];           // 120
		float               worldToCam[4][4];       // 160
		BSTArray<NiFrustum> viewFrustums;           // 1A0
		BSTArray<NiPoint3>  viewPositions;          // 1B8 - each view's, in the world
		BSTArray<NiPoint3>  previousViewPositions;  // 1D0 - viewPositions before the last UpdateWorldData
		BSTArray<NiMatrix3> viewRotations;          // 1E8 - each view's, in the world
		NiFrustum*          viewFrustum;            // 200
		std::uint32_t       numViews;               // 208
		float               minNearPlaneDist;       // 20C
		float               maxFarNearRatio;        // 210
		NiRect<float>       port;                   // 214
		float               lodAdjust;              // 224
#else
		float         worldToCam[4][4];  // 120
		NiFrustum     viewFrustum;       // 160
		float         minNearPlaneDist;  // 17C
		float         maxFarNearRatio;   // 180
		NiRect<float> port;              // 184
		float         lodAdjust;         // 194
#endif

	private:
		NiCamera* ctor(std::uint32_t a_numViews)
		{
			using func_t = decltype(&NiCamera::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(1182532, 2270332, 0x1C2BAD0) };  // VR: tested
			return func(this, a_numViews);
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(offsetof(NiCamera, worldToCam) == 0x160);
	static_assert(offsetof(NiCamera, viewFrustum) == 0x200);
	static_assert(offsetof(NiCamera, port) == 0x214);
	static_assert(sizeof(NiCamera) == 0x230);
#else
	static_assert(sizeof(NiCamera) == 0x1A0);
#endif
}
