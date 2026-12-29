#pragma once

#include "RE/Bethesda/BSStringT.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSFogProperty;

	class TESWeather;

	class NiTexture;
	class BSGeometry;
	class BSShaderAccumulator;
	class BSTriShape;
	class NiBillboardNode;
	class NiDirectionalLight;
	class NiNode;
	class Sky;

	class __declspec(novtable) SkyObject
	{
	public:
		static constexpr auto RTTI{ RTTI::SkyObject };
		static constexpr auto VTABLE{ VTABLE::SkyObject };

		virtual ~SkyObject();  // 00

		// add
		virtual NiNode* GetRoot();                        // 01
		virtual void    Update(Sky* a_sky, float a_unk);  // 02

		// members
		NiPointer<NiNode> root;  // 08
	};
	static_assert(sizeof(SkyObject) == 0x10);

	class __declspec(novtable) Sun :
		public SkyObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Sun };
		static constexpr auto VTABLE{ VTABLE::Sun };

		/**
		 * Where the sun stands in the sky: the local place of its root node. Update writes it each frame.
		 */
		[[nodiscard]] static NiPoint3& GetPosition()
		{
			static REL::Relocation<NiPoint3*> data{ REL::VariantID(729125, 2712679, 0x68795B8) };  // VR: checked
			return *data;
		}

		/**
		 * The colour of the sun's disc; the alpha is how much of it the weather shows. Update writes it each frame.
		 */
		[[nodiscard]] static NiColorA& GetDiscColor()
		{
			static REL::Relocation<NiColorA*> data{ REL::VariantID(495509, 2712683, 0x68797D0) };  // VR: checked
			return *data;
		}

		// members
		NiPointer<NiBillboardNode>     sunBaseNode;       // 10
		NiPointer<NiBillboardNode>     sunGlareNode;      // 18
		NiPointer<BSTriShape>          sunBase;           // 20
		NiPointer<BSTriShape>          sunQuery;          // 28
		NiPointer<BSTriShape>          sunGlare;          // 30
		NiPointer<NiDirectionalLight>  light;             // 38
		NiPointer<NiDirectionalLight>  cloudLight;        // 40
		float                          glareScale;        // 48
		bool                           doOcclusionTests;  // 4C
		NiPointer<BSShaderAccumulator> sunAccumulator;    // 50
	};
	static_assert(sizeof(Sun) == 0x58);

	class __declspec(novtable) Moon :
		public SkyObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Moon };
		static constexpr auto VTABLE{ VTABLE::Moon };

		enum class Phase
		{
			kFull = 0x0,
			k3QWan = 0x1,
			kHalfWan = 0x2,
			k1QWan = 0x3,
			kNew = 0x4,
			k1QWax = 0x5,
			kHalfWax = 0x6,
			k3QWax = 0x7
		};

		enum class UpdateStatus
		{
			kNotRequired = 0x0,
			kWhenCulled = 0x1,
			kInitialize = 0x2
		};

		// Makes the moon's nodes and meshes, as Sky does once: a new root under a_root, moonBaseNode under that.
		void Init(NiNode* a_root)
		{
			using func_t = decltype(&Moon::Init);
			static REL::Relocation<func_t> func{ REL::RelocationID(114988, 2208804) };  // VR: verified
			return func(this, a_root);
		}

		// members
		NiPointer<NiBillboardNode> moonBaseNode;          // 10
		NiPointer<NiNode>          moonNode;              // 18
		NiPointer<NiNode>          shadowNode;            // 20
		NiPointer<BSTriShape>      moonMesh;              // 28
		NiPointer<BSTriShape>      shadowMesh;            // 30
		BSStringT<char>            textures[8];           // 38 - by Phase
		float                      angleFadeStart;        // B8
		float                      angleFadeEnd;          // BC
		float                      angleShadowEarlyFade;  // C0
		float                      speed;                 // C4
		float                      zOffset;               // C8
		std::uint32_t              size;                  // CC
		UpdateStatus               updateMoonTexture;     // D0
	};
	static_assert(sizeof(Moon) == 0xD8);

	/**
	 * A SkyObject of the engine's.
	 */
	class __declspec(novtable) Atmosphere :
		public SkyObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Atmosphere };
		static constexpr auto VTABLE{ VTABLE::Atmosphere };

		// members
		NiPointer<BSTriShape>    atmosphere;         // 10
		NiPointer<BSFogProperty> fog;                // 18
		NiPointer<NiNode>        skyQuadNode;        // 20
		NiPointer<BSTriShape>    skyQuad;            // 28
		bool                     updateFogDistance;  // 30
	};
	static_assert(sizeof(Atmosphere) == 0x38);

	/**
	 * A SkyObject of the engine's.
	 */
	class __declspec(novtable) Clouds :
		public SkyObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Clouds };
		static constexpr auto VTABLE{ VTABLE::Clouds };

		/**
		 * Loads a weather's cloud textures into the sky's layers.
		 */
		void SetBaseTexturesFromWeather(TESWeather& a_weather)
		{
			using func_t = decltype(&Clouds::SetBaseTexturesFromWeather);
			static REL::Relocation<func_t> func{ REL::RelocationID(359489, 2208798) };  // VR: checked
			return func(this, a_weather);
		}

		// members
		NiPointer<BSGeometry> clouds[32];            // 010 - one a layer, as all the arrays here
		std::uint64_t         textureHandles[32];    // 110
		NiPointer<NiTexture>  incomingTextures[32];  // 210
		NiColor               colors[32];            // 310
		float                 alphas[32];            // 490
		std::uint16_t         numLayers;             // 510
		bool                  forceUpdate;           // 512
	};
	static_assert(sizeof(Clouds) == 0x518);

	/**
	 * A SkyObject of the engine's.
	 */
	class __declspec(novtable) Stars :
		public SkyObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Stars };
		static constexpr auto VTABLE{ VTABLE::Stars };

		// members
		NiPointer<NiNode> starsNode;  // 10
		float             alpha;      // 18
	};
	static_assert(sizeof(Stars) == 0x20);
}
