#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiLight.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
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

		// add
		virtual void               SetLight(NiLight* a_light);  // 02 - also flags point and ambient lights
		[[nodiscard]] virtual bool IsShadowLight() const;       // 03 - BSShadowLight and its subclasses

		// Luminance of the light at the point, also kept in luminance; 0 when the light is a_excluded.
		[[nodiscard]] float GetLuminanceAtPoint(const NiPoint3& a_point, const NiLight* a_excluded)
		{
			using func_t = decltype(&BSLight::GetLuminanceAtPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(170662, 2318428) };  // VR: tested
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
		};                                                       // 0A0
		NiPointer<NiLight>                 light;                // 0B8
		void*                              unk0C0;               // 0C0
		void*                              unk0C8;               // 0C8
		std::uint64_t                      unk0D0;               // 0D0
		void*                              unk0D8;               // 0D8
		std::uint64_t                      unk0E0;               // 0E0
		void*                              unk0E8;               // 0E8
		BSTArray<BSMultiBoundNode*>        multiBoundRooms;      // 0F0
		BSTArray<BSPortal*>                portals;              // 108
		BSTArray<NiNode*>                  processedNodes;       // 120
		BSPortalGraph*                     portalGraph;          // 138
		BSCullingProcess*                  cullingProcess;       // 140
		NiPointer<BSGeometry>              geometry;             // 148 - the light volume, see Shape
		NiPointer<NiCamera>                camera;               // 150 - projects the gobo of a light without shadows
		NiPointer<NiTexture>               goboTexture;          // 158
		std::uint32_t                      addFadeNodeLock;      // 160
		std::uint32_t                      lensFlareLastFrame;   // 164
		std::uint32_t                      lensFlareFrameCount;  // 168
		std::uint32_t                      lensFlareIndex;       // 16C
		bool                               pointLight;           // 170
		bool                               ambientLight;         // 171
		bool                               dynamicLight;         // 172
		bool                               portalStrict;         // 173
		bool                               showDebugTexture;     // 174
		bool                               affectLand;           // 175
		bool                               affectWater;          // 176
		bool                               lodFade;              // 177
		bool                               specular;             // 178
		bool                               attenuationOnly;      // 179
		bool                               ignoreRoughness;      // 17A
		bool                               ignoreRim;            // 17B
		bool                               occluded;             // 17C
		bool                               stencilVolume;        // 17D
		bool                               temporary;            // 17E
		std::uint8_t                       pad17F;               // 17F
		REX::EnumSet<Shape, std::uint32_t> shape;                // 180
		std::uint32_t                      pad184;               // 184
		BSLensFlareRenderData*             lensFlare;            // 188

		/**
		 * Makes the light light the geometry of a fade node.
		 */
		void AddFadeNode(BSFadeNode* a_node)
		{
			using func_t = decltype(&BSLight::AddFadeNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(439201, 2318419) };  // VR: checked
			return func(this, a_node);
		}

		/**
		 * The distance from the light to the bound's surface as a share of the light's radius: 1 at the radius, below 0
		 * inside the bound.
		 */
		[[nodiscard]] float CalculateLuminanceToBound(const NiBound* a_bound)
		{
			using func_t = decltype(&BSLight::CalculateLuminanceToBound);
			static REL::Relocation<func_t> func{ REL::RelocationID(899660, 2318430) };  // VR: checked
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

		// members (OG 162780 / VR 0x2931240, the constructor)
		std::uint32_t shadowMapCount;       // 190 - SetShadowMapCount's value; VR Shadow Boost reads it too
		std::uint32_t pad194;               // 194
		std::byte     shadowMapData[0x18];  // 198 - SetShadowMapCount grows it: 0xF0-byte entries (VR 0x110; the shadow maps at 50/58 on VR)
		std::uint32_t unk1B0;               // 1B0 - 0xFF
		std::uint32_t unk1B4;               // 1B4
		std::byte     unk1B8[0x18];         // 1B8 - a BSTArray
		float         shadowBiasScale;      // 1D0 - fShadowBiasScale:Display, read by the constructor
		bool          unk1D4;               // 1D4
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint64_t unk1D8;  // 1D8
		std::uint64_t unk1E0;  // 1E0
		std::uint32_t unk1E8;  // 1E8
		std::uint32_t pad1EC;  // 1EC
#else
		std::uint32_t unk1D8;                  // 1D8
		bool          unk1DC;                  // 1DC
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

		// members (OG 191363 / VR 0x29120E0, the constructor; 0x210 allocated, VR 0x200)
		float         unk200;  // 200 (VR 1F0)
		std::uint32_t unk204;  // 204 (VR 1F4)
		std::uint64_t unk208;  // 208 (VR 1F8)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSShadowFrustumLight) == 0x200);
#else
	static_assert(sizeof(BSShadowFrustumLight) == 0x210);
#endif

	/**
	 * A BSShadowLight of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSShadowDirectionalLight :
		public BSShadowLight  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShadowDirectionalLight };
		static constexpr auto VTABLE{ VTABLE::BSShadowDirectionalLight };

		// members
		std::uint8_t unk200[0xE0];  // 200 (VR 1F0)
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
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSShadowParabolicLight) == 0x1F0);
#else
	static_assert(sizeof(BSShadowParabolicLight) == 0x200);
#endif
}
