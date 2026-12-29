#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiFrustumPlanes.h"
#include "RE/NetImmerse/NiLight.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiCullingProcess;
	class NiFrustumPlanes;

	class BSGeometryListCullingProcess;
	class BSCullingGroup;
	class BSShaderAccumulator;
	class NiAVObject;
	class BSCullingProcess;
	class BSFadeNode;
	class BSGeometry;
	class BSLensFlareRenderData;
	class BSMultiBoundNode;
	class BSPortal;
	class BSPortalGraph;
	class NiCamera;
	class NiNode;
	class NiTexture;

	// The renderer's side of a light: the light volume, gobo and culling state the ShadowSceneNode keeps for an
	// NiLight. TESObjectLIGH::GenDynamic builds one per light; BSShadowLight and its subclasses add a shadow map.
	class __declspec(novtable) BSLight :
		public NiRefObject  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLight };
		static constexpr auto VTABLE{ VTABLE::BSLight };

		// The light volume (geometry) the deferred renderer draws the light with, set by the light factory.
		enum class Shape : std::uint32_t
		{
			kNone = 0,
			kOmni = 2,  // sphere
			kHemi = 3,  // hemisphere, for kHemiShadow lights
			kBox = 5,   // extents in centerAndHalfExtents
			kSpot = 6   // cone, built from spot and the NiLight radius
		};

		struct SpotParams
		{
		public:
			// members
			float falloffExponent;  // 0 - the power of the falloff towards the cone's edge, at least 1
			float cosHalfAngle;     // 4 - cos(FOV / 2), where the cone ends
		};
		static_assert(sizeof(SpotParams) == 0x8);

		virtual ~BSLight();  // 00

		F4_HEAP_REDEFINE_ALIGNED_NEW(BSLight);

		// add
		virtual void               SetLight(NiLight* a_light);  // 02 - also flags point and ambient lights
		[[nodiscard]] virtual bool IsShadowLight() const;       // 03 - BSShadowLight and its subclasses
		// Copies out the matrix from the world to the light's texture: goboProjection, or a shadow light's map a_index.
		virtual void GetProjection(std::uint32_t a_index, float (&a_matrix)[4][4]) const;  // 04

		// Luminance of the light at the point, also kept in luminance; 0 when the light is a_excluded.
		[[nodiscard]] float GetLuminanceAtPoint(const NiPoint3& a_point, const NiLight* a_excluded)
		{
			using func_t = decltype(&BSLight::GetLuminanceAtPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(170662, 2318428) };  // VR: checked
			return func(this, a_point, a_excluded);
		}

		// Sets the light's shape and builds the light volume the deferred renderer draws it with (geometry). A spot
		// gets a cone, BSShaderUtil::GenerateCone(a_width, a_baseRadius, a_height, 18 sides), made under
		// BSGraphics::Renderer::TryLock (no new cone while the lock is busy), its bound copied onto the NiLight. The
		// light factory (VR 0x1427E9CD0) passes, for a spot, a_width = sqrt(2 * tan^2(FOV / 2)) * 1.22077 (half FOV
		// clamped to [1, 160] degrees), a_baseRadius = a_width * radius, a_height = radius, and 1, 1, 1 (read by
		// the area light only). Returns early when the shape is unchanged: clear shape first to rebuild a live
		// light's cone.
		void SetShape(Shape a_shape, float a_width, float a_baseRadius, float a_height, float a_x, float a_y, float a_z)
		{
			using func_t = decltype(&BSLight::SetShape);
			static REL::Relocation<func_t> func{ REL::VariantID(776089, 2318437, 0x286F9B0) };  // VR: tested
			return func(this, a_shape, a_width, a_baseRadius, a_height, a_x, a_y, a_z);
		}

		// Applies a perspective frustum to the camera (NiCamera::SetViewFrustum): +/-tan of the half FOVs (radians,
		// each clamped to [1, 160] degrees), a_near, and the NiLight's radius as far (a_far only while the light has
		// no NiLight). Sets up a shadow light's camera, and the gobo projection camera of a light without shadows.
		void SetCameraFrustum(float a_fovX, float a_fovY, NiCamera* a_camera, float a_near, float a_far)
		{
			using func_t = decltype(&BSLight::SetCameraFrustum);
			static REL::Relocation<func_t> func{ REL::VariantID(1138070, 2318434, 0x286F180) };  // VR: tested
			return func(this, a_fovX, a_fovY, a_camera, a_near, a_far);
		}

		/**
		 * AddFadeNode under the light's own lock (addFadeNodeLock), for a thread other than the culling one.
		 */
		void AddFadeNodeLocked(BSFadeNode* a_node)
		{
			using func_t = decltype(&BSLight::AddFadeNodeLocked);
			static REL::Relocation<func_t> func{ REL::RelocationID(1210164, 2318420) };  // VR: tested
			return func(this, a_node);
		}

		/**
		 * Undoes AddFadeNode: the light no longer lights the node's geometry.
		 */
		void RemoveFadeNode(BSFadeNode* a_node)
		{
			using func_t = decltype(&BSLight::RemoveFadeNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1289423, 2318422) };  // VR: tested
			return func(this, a_node);
		}

		/**
		 * Takes every fade node out of the light.
		 */
		void RemoveAllObjects()
		{
			using func_t = decltype(&BSLight::RemoveAllObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(1368652, 2318423) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a_bound, with its radius times a_scale, reaches into the light's radius; a null a_light means the light's own NiLight.
		 * Always true for a directional light. The scene's camera offset (ShadowSceneNode 300, VR 338) counts as part of a_bound's center.
		 */
		[[nodiscard]] bool BoundWithinLightRadius(const NiBound& a_bound, const NiLight* a_light, float a_scale)
		{
			using func_t = decltype(&BSLight::BoundWithinLightRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(743908, 2318424) };  // VR: tested
			return func(this, a_bound, a_light, a_scale);
		}

		/**
		 * Computes the matrix from the world to the texture of a gobo or a shadow map seen by a_camera. a_parabolic is for an omni
		 * light's map, which has no projection of its own. Changes only a_matrix.
		 */
		void ComputeProjection(float (&a_matrix)[4][4], const NiCamera* a_camera, const NiFrustum& a_frustum, bool a_parabolic)
		{
			using func_t = decltype(&BSLight::ComputeProjection);
			static REL::Relocation<func_t> func{ REL::VariantID(1204055, 2318435, 0x286F350) };  // VR: checked
			return func(this, a_matrix, a_camera, a_frustum, a_parabolic);
		}

		/**
		 * Whether the light's volume is outside of a camera's view: 1 then.
		 */
		[[nodiscard]] std::uint32_t TestFrustumCull(NiCullingProcess& a_culler)
		{
			using func_t = decltype(&BSLight::TestFrustumCull);
			static REL::Relocation<func_t> func{ REL::VariantID(1440624, 2318414, 0) };  // VR: broken (one argument more there)
			return func(this, a_culler);
		}

		/**
		 * FO4VR's TestFrustumCull.
		 */
		[[nodiscard]] std::uint32_t TestFrustumCullVR(NiCullingProcess& a_culler, bool a_unk2)
		{
			using func_t = decltype(&BSLight::TestFrustumCullVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x286D890) };  // VR: checked
			return func(this, a_culler, a_unk2);
		}

		/**
		 * Sets the matrix the light's gobo texture is thrown with: a spot light's by its angle. It makes the light's
		 * camera when there is none.
		 */
		void UpdateGoboProjection()
		{
			using func_t = decltype(&BSLight::UpdateGoboProjection);
			static REL::Relocation<func_t> func{ REL::VariantID(920980, 2318438, 0x286FC30) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the cone a spot light is drawn with, by its angle and radius, unless there is one.
		 */
		void CreateConeGeometry()
		{
			using func_t = decltype(&BSLight::CreateConeGeometry);
			static REL::Relocation<func_t> func{ REL::VariantID(879696, 2318439, 0x286FFA0) };  // VR: checked
			return func(this);
		}

		// members - layout from F4SE, the same in Fallout4VR.exe: the constructor 0x286D510, SetLight 0x286E870,
		// GetLuminanceAtPoint 0x286EA60, the light factory 0x27E9CD0 (fills a new light from TESObjectLIGH) and
		// the shape setter 0x286F9B0.
		float         lodDimmer;                   // 010
		float         luminance;                   // 014
		std::uint32_t frustumCull;                 // 018
		std::uint32_t pad01C;                      // 01C
		alignas(0x10) float goboProjection[4][4];  // 020
		NiMatrix3 shapeRotation;                   // 060
		NiPoint3A pointPosition;                   // 090 - a dynamic point light's position
		union
		{
			float      centerAndHalfExtents[6];  // Shape::kBox
			SpotParams spot;
		};                                                        // 0A0
		NiPointer<NiLight>                 light;                 // 0B8
		void*                              associationHead;       // 0C0 - the geometry the light touches: a list
		void*                              associationTail;       // 0C8
		std::uint32_t                      associationCount;      // 0D0
		void*                              associationAllocator;  // 0D8
		BSSpinLock                         associationLock;       // 0E0
		void*                              unk0E8;                // 0E8
		BSTArray<BSMultiBoundNode*>        multiBoundRooms;       // 0F0
		BSTArray<BSPortal*>                portals;               // 108
		BSTArray<NiNode*>                  processedNodes;        // 120
		BSPortalGraph*                     portalGraph;           // 138
		BSCullingProcess*                  cullingProcess;        // 140
		NiPointer<BSGeometry>              geometry;              // 148 - the light volume, see Shape
		NiPointer<NiCamera>                camera;                // 150 - projects the gobo of a light without shadows
		NiPointer<NiTexture>               goboTexture;           // 158
		std::uint32_t                      addFadeNodeLock;       // 160
		std::uint32_t                      lensFlareLastFrame;    // 164
		std::uint32_t                      lensFlareFrameCount;   // 168
		std::uint32_t                      lensFlareIndex;        // 16C
		bool                               pointLight;            // 170
		bool                               ambientLight;          // 171
		bool                               dynamicLight;          // 172
		bool                               portalStrict;          // 173
		bool                               showDebugTexture;      // 174
		bool                               affectLand;            // 175
		bool                               affectWater;           // 176
		bool                               lodFade;               // 177
		bool                               specular;              // 178
		bool                               attenuationOnly;       // 179
		bool                               ignoreRoughness;       // 17A
		bool                               ignoreRim;             // 17B
		bool                               occluded;              // 17C
		bool                               stencilVolume;         // 17D
		bool                               temporary;             // 17E
		std::uint8_t                       pad17F;                // 17F
		REX::EnumSet<Shape, std::uint32_t> shape;                 // 180
		std::uint32_t                      pad184;                // 184
		BSLensFlareRenderData*             lensFlare;             // 188

		/**
		 * Makes the light light the geometry of a fade node.
		 */
		void AddFadeNode(BSFadeNode* a_node)
		{
			using func_t = decltype(&BSLight::AddFadeNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(439201, 2318419) };  // VR: tested
			return func(this, a_node);
		}

		/**
		 * The distance from the light to the bound's surface as a share of the light's radius: 1 at the radius, below 0
		 * inside the bound.
		 */
		[[nodiscard]] float CalculateLuminanceToBound(const NiBound* a_bound)
		{
			using func_t = decltype(&BSLight::CalculateLuminanceToBound);
			static REL::Relocation<func_t> func{ REL::RelocationID(899660, 2318430) };  // VR: tested
			return func(this, a_bound);
		}
	};
	static_assert(offsetof(BSLight, spot) == 0xA0);
	static_assert(offsetof(BSLight, light) == 0xB8);
	static_assert(offsetof(BSLight, geometry) == 0x148);
	static_assert(offsetof(BSLight, goboTexture) == 0x158);
	static_assert(offsetof(BSLight, shape) == 0x180);
	static_assert(sizeof(BSLight) == 0x190);

	/**
	 * A light that casts shadows: its shadow maps and the state to render them.
	 */
	class __declspec(novtable) BSShadowLight :
		public BSLight  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShadowLight };
		static constexpr auto VTABLE{ VTABLE::BSShadowLight };

#if !defined(FALLOUT_CROSS_VR)
		/**
		 * One of the light's shadow maps: the camera it is drawn with and where it is drawn to. FO4VR's has a second camera
		 * and accumulator, for a pass of its own over what moves.
		 */
		struct ShadowMap
		{
		public:
			// members
			alignas(0x10) float worldToShadow[4][4];  // 00 - what GetProjection copies out
			NiPointer<NiCamera> camera;               // 40
#	if defined(ENABLE_FALLOUT_VR)
			NiPointer<NiCamera>            dynamicCamera;       // 48 - the second pass's
			NiPointer<BSShaderAccumulator> accumulator;         // 50
			NiPointer<BSShaderAccumulator> dynamicAccumulator;  // 58
			std::int32_t                   depthStencilTarget;  // 60
			std::int32_t                   unk64;               // 64 - a depth stencil target
			std::int32_t                   unk68;               // 68 - a depth stencil target
			std::int32_t                   arraySlice;          // 6C - in the target's texture array
#	else
			NiPointer<BSShaderAccumulator> accumulator;         // 48
			std::int32_t                   depthStencilTarget;  // 50
			std::int32_t                   arraySlice;          // 54 - in the target's texture array
#	endif
			NiFrustumPlanes   planes;          // 58 (VR 70)
			float             texelSize;       // C8 (VR E0) - in the world, 0.01 until the map is first set up
			std::int32_t      gridQuantizer;   // CC (VR E4)
			std::int32_t      viewport[4];     // D0 (VR E8) - left, right, top, bottom in texels
			BSCullingProcess* cullingProcess;  // E0 (VR F8) - owned
			bool              unkE8;           // E8 (VR 100)
			bool              first;           // E9 (VR 101)
			bool              last;            // EA (VR 102)
		};
#	if defined(ENABLE_FALLOUT_VR)
		static_assert(sizeof(ShadowMap) == 0x110);
		static_assert(offsetof(ShadowMap, planes) == 0x70);
		static_assert(offsetof(ShadowMap, cullingProcess) == 0xF8);
#	else
		static_assert(sizeof(ShadowMap) == 0xF0);
		static_assert(offsetof(ShadowMap, planes) == 0x58);
		static_assert(offsetof(ShadowMap, cullingProcess) == 0xE0);
#	endif

		/**
		 * The light's shadow maps: a cascade each for the sun, one for a spot light, one or two for an omni light.
		 */
		[[nodiscard]] std::span<ShadowMap> GetShadowMaps() noexcept
		{
			return { shadowMaps.data(), shadowMaps.size() };
		}
#endif

		// add
		[[nodiscard]] virtual bool IsFrustumLight() const;               // 05 - BSShadowFrustumLight
		[[nodiscard]] virtual bool IsDirectionalLight() const;           // 06 - BSShadowDirectionalLight
		[[nodiscard]] virtual bool IsParabolicLight() const;             // 07 - BSShadowParabolicLight
		[[nodiscard]] virtual bool IsOmniLight() const;                  // 08 - a BSShadowParabolicLight with two maps, one per hemisphere
		virtual void               Accumulate(BSCullingGroup* a_group);  // 09 - collects what the maps show from the group
		virtual void               Render(std::uint32_t a_mask);         // 0A - draws the maps, a bit per map; inside the frame's draw only
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// FO4VR has one more virtual here, so the flat slot numbers below are one too low for it.
		virtual void RenderAsync(std::uint32_t a_mask);  // VR 0B - Render through the worker threads' command lists
#endif
		virtual void          SetShadowMapCount(std::uint32_t a_count);  // 0B (VR 0C)
		virtual std::uint32_t Unk_0C(std::uint32_t a_unk1);              // 0C (VR 0D) - the directional light returns a_unk1, the others 0
		virtual bool          Unk_0D();                                  // 0D (VR 0E) - false for a frustum light
		virtual bool          UpdateCameras(const NiCamera* a_camera);   // 0E (VR 0F) - sets the maps' cameras up for the view of a_camera

		/**
		 * What the maps draw instead of the whole scene; empty for the whole scene. Render empties it.
		 */
		[[nodiscard]] BSTArray<NiPointer<NiAVObject>>& GetShadowCasters() noexcept
		{
			return shadowCasters;
		}

		/**
		 * The constructor. ShadowSceneNode::AddLight makes the lights.
		 */
		[[nodiscard]] BSShadowLight* ctor()
		{
			using func_t = decltype(&BSShadowLight::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(162780, 2319304, 0x2931240) };  // VR: tested
			return func(this);
		}

		// members (OG 162780 / VR 0x2931240, the constructor)
		std::uint32_t shadowMapCount;  // 190 - SetShadowMapCount's value; VR Shadow Boost reads it too
		std::uint32_t pad194;          // 194
#if !defined(FALLOUT_CROSS_VR)
		BSTArray<ShadowMap> shadowMaps;  // 198 - SetShadowMapCount grows it
#else
		std::byte     shadowMapData[0x18];     // 198 - a BSTArray of ShadowMap, whose size differs on FO4VR
#endif
		std::uint32_t                   unk1B0;           // 1B0 - 0xFF
		std::uint32_t                   unk1B4;           // 1B4
		BSTArray<NiPointer<NiAVObject>> shadowCasters;    // 1B8 - what the maps draw instead of the whole scene
		float                           shadowBiasScale;  // 1D0 - fShadowBiasScale:Display, read by the constructor
		bool                            unk1D4;           // 1D4
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint64_t unk1D8;  // 1D8
		std::uint64_t unk1E0;  // 1E0
		std::uint32_t unk1E8;  // 1E8
		std::uint32_t pad1EC;  // 1EC
#else
		std::uint32_t unk1D8;                  // 1D8
		bool          godrayEmitter;           // 1DC - from LightParams
		float         godrayIntensity;         // 1E0 - 1.0; QGodrayIntensity
		float         godrayNearClipDistance;  // 1E4 - -1.0; QGodrayNearClipDistance
		std::uint32_t godrayGridResolution;    // 1E8 - 1; QGodrayGridResolution
		std::uint32_t unk1EC[4];               // 1EC
		std::uint32_t pad1FC;                  // 1FC
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSShadowLight) == 0x1F0);
	static_assert(offsetof(BSShadowLight, shadowMapCount) == 0x190);
	static_assert(offsetof(BSShadowLight, shadowBiasScale) == 0x1D0);
#else
	static_assert(sizeof(BSShadowLight) == 0x200);
	static_assert(offsetof(BSShadowLight, shadowMapCount) == 0x190);
	static_assert(offsetof(BSShadowLight, shadowBiasScale) == 0x1D0);
	static_assert(offsetof(BSShadowLight, godrayIntensity) == 0x1E0);
	static_assert(offsetof(BSShadowLight, godrayGridResolution) == 0x1E8);
#endif

	/**
	 * A shadow light with one frustum: a spot light's shadows.
	 */
	class __declspec(novtable) BSShadowFrustumLight :
		public BSShadowLight  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShadowFrustumLight };
		static constexpr auto VTABLE{ VTABLE::BSShadowFrustumLight };

		/**
		 * The near clip distance of the map's camera.
		 */
		[[nodiscard]] float& GetNearClip() noexcept { return REL::RelocateMember<float>(this, 0x200, 0x1F0); }

		/**
		 * The far clip distance of the map's camera while above 0, else the light's radius is used.
		 */
		[[nodiscard]] float& GetFarClip() noexcept { return REL::RelocateMember<float>(this, 0x204, 0x1F4); }

		/**
		 * The constructor. The falloff's power is at least 1. ShadowSceneNode::AddLight makes the lights.
		 */
		[[nodiscard]] BSShadowFrustumLight* ctor(float a_fovX, float a_fovY, float a_falloffPower, float a_near, float a_far)
		{
			using func_t = decltype(&BSShadowFrustumLight::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(191363, 2319635, 0x29120E0) };  // VR: tested
			return func(this, a_fovX, a_fovY, a_falloffPower, a_near, a_far);
		}

		/**
		 * Sets the shadow camera on the object the light is focused on, so that the map holds its bound only.
		 */
		void UpdateCameraFocused(const NiPoint3& a_lightDirection, const NiPoint3& a_lightUp, NiCamera* a_worldCamera)
		{
			using func_t = decltype(&BSShadowFrustumLight::UpdateCameraFocused);
			static REL::Relocation<func_t> func{ REL::VariantID(122284, 2319640, 0x29126C0) };  // VR: checked
			return func(this, a_lightDirection, a_lightUp, a_worldCamera);
		}

		// members (OG 191363 / VR 0x29120E0, the constructor; 0x210 allocated, VR 0x200)
		float         nearClip;  // 200 (VR 1F0)
		float         farClip;   // 204 (VR 1F4) - the light's radius is used while this is 0 or less
		std::uint64_t unk208;    // 208 (VR 1F8)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSShadowFrustumLight) == 0x200);
#else
	static_assert(sizeof(BSShadowFrustumLight) == 0x210);
#endif

	/**
	 * A BSShadowLight of the engine's.
	 */
	class __declspec(novtable) BSShadowDirectionalLight :
		public BSShadowLight  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShadowDirectionalLight };
		static constexpr auto VTABLE{ VTABLE::BSShadowDirectionalLight };

		// add
		virtual void ResetTexelSizes();  // 0F (VR 10) - each map's texelSize back to 0.01

		/**
		 * The direction the maps are drawn along. It follows the sun in steps (fSunUpdateThreshold:Display), each blended in
		 * from GetPreviousSunDirection.
		 */
		[[nodiscard]] NiPoint3& GetSunDirection() noexcept { return REL::RelocateMember<NiPoint3>(this, 0x200, 0x1F0); }

		/**
		 * The direction before the last step.
		 */
		[[nodiscard]] NiPoint3& GetPreviousSunDirection() noexcept { return REL::RelocateMember<NiPoint3>(this, 0x210, 0x200); }

		/**
		 * How far the blend from the previous direction is, 0 to 1.
		 */
		[[nodiscard]] float& GetDirectionBlend() noexcept { return REL::RelocateMember<float>(this, 0x220, 0x210); }

		/**
		 * How far from the view each cascade reaches, in game units.
		 */
		[[nodiscard]] std::span<float, 4> GetSplitDistances() noexcept { return REL::RelocateMember<float[4]>(this, 0x250, 0x240); }

		/**
		 * The cosine of the angle the light may turn before UpdateCamerasI moves the cascades with it.
		 */
		[[nodiscard]] static float& GetDirectionChangeCosine()
		{
			static REL::Relocation<float*> data{ REL::VariantID(84894, 2678313, 0x392BA00, 4784981) };  // VR: checked
			return *data;
		}

		/**
		 * The constructor. ShadowSceneNode::AddLight makes the lights.
		 */
		[[nodiscard]] BSShadowDirectionalLight* ctor(std::uint32_t a_cascades)
		{
			using func_t = decltype(&BSShadowDirectionalLight::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(1113565, 2319332, 0x290CC30) };  // VR: tested
			return func(this, a_cascades);
		}

		/**
		 * Makes the planes of a convex outline that is drawn along the light's direction: of its edges the five
		 * longest, and one across the direction, through the vertex with the index a_face.
		 */
		void ComputeCullingPlanesFromHull(NiFrustumPlanes& a_planes, const NiPoint3A* a_vertices, const std::uint32_t* a_indices, std::uint32_t a_count, const NiPoint3A& a_direction, const NiPoint3A& a_translation, std::uint32_t a_face)
		{
			using func_t = decltype(&BSShadowDirectionalLight::ComputeCullingPlanesFromHull);
			static REL::Relocation<func_t> func{ REL::VariantID(1015816, 2319340, 0x290F940) };  // VR: checked
			return func(this, a_planes, a_vertices, a_indices, a_count, a_direction, a_translation, a_face);
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		/**
		 * Finds what casts a shadow into each cascade and registers it with the cascade's accumulator. With the precomputed visibility in
		 * use a group of its own takes what that shows, else a_group is what is culled. a_cascades has a bit for each cascade.
		 * a_registerMode is BSShaderAccumulator::shadowRegisterMode while the shadows are split: 2 in a frame that draws the maps of what
		 * stands still, 3 in one that uses them again.
		 */
		void AccumulateFromLists(BSCullingGroup& a_group, std::uint32_t a_cascades, std::uint8_t a_registerMode)
		{
			using func_t = decltype(&BSShadowDirectionalLight::AccumulateFromLists);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x290D640) };  // VR: checked
			return func(this, a_group, a_cascades, a_registerMode);
		}
#elif !defined(FALLOUT_CROSS_VR)
		/**
		 * Finds what casts a shadow into each cascade and registers it with the cascade's accumulator. With the precomputed visibility in
		 * use a group of its own takes what that shows, else a_group is what is culled.
		 */
		void AccumulateFromLists(BSCullingGroup& a_group)
		{
			using func_t = decltype(&BSShadowDirectionalLight::AccumulateFromLists);
			static REL::Relocation<func_t> func{ REL::VariantID(1390075, 2319338, 0) };  // VR: broken (other arguments there)
			return func(this, a_group);
		}
#endif

		// members
		NiPoint3A                     acceptedDirection;      // 200 (VR 1F0)
		NiPoint3A                     priorDirection;         // 210
		float                         interpolationProgress;  // 220
		std::byte                     unk224[0x2C];           // 224
		float                         splitDistances[4];      // 250
		std::byte                     unk260[0x60];           // 260
		NiPointer<NiCamera>           shadowCamera;           // 2C0 (VR 2B0)
		BSGeometryListCullingProcess* cullingProcess;         // 2C8 (VR 2B8)
		bool                          unk2D0;                 // 2D0 (VR 2C0)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSShadowDirectionalLight) == 0x2D0);
#else
	static_assert(sizeof(BSShadowDirectionalLight) == 0x2E0);
#endif

	/**
	 * A BSShadowLight of the engine's. It adds no fields to BSShadowLight.
	 */
	class __declspec(novtable) BSShadowParabolicLight :
		public BSShadowLight  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShadowParabolicLight };
		static constexpr auto VTABLE{ VTABLE::BSShadowParabolicLight };

		/**
		 * The constructor. a_omni lights all around instead of a half. ShadowSceneNode::AddLight makes the lights.
		 */
		[[nodiscard]] BSShadowParabolicLight* ctor(bool a_omni)
		{
			using func_t = decltype(&BSShadowParabolicLight::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(1166515, 2319644, 0x2915210) };  // VR: tested
			return func(this, a_omni);
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSShadowParabolicLight) == 0x1F0);
#else
	static_assert(sizeof(BSShadowParabolicLight) == 0x200);
#endif
}
