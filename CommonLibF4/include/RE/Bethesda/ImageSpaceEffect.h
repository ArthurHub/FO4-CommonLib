#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTArray.h"
#include "RE/NetImmerse/NiTexture.h"

namespace RE
{
	namespace BSGraphics
	{
		enum class TextureAddressMode;
		enum class TextureFilterMode;
	}

	class BSTriShape;
	class ImageSpaceEffectParam;
	class ImageSpaceManager;
	class ImageSpaceTexture;
	class NiTexture;

	/**
	 * The base of an image space effect's parameters (ImageSpaceShaderParam's): only its virtual destructor.
	 */
	class __declspec(novtable) ImageSpaceEffectParam
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectParam };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectParam };

		virtual ~ImageSpaceEffectParam();  // 00
	};
	static_assert(sizeof(ImageSpaceEffectParam) == 0x8);

	class __declspec(novtable) ImageSpaceEffect
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffect };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffect };

		struct EffectDesc
		{
		public:
			// members
			std::uint32_t     startEffect;   // 00
			std::uint32_t     lastEffect;    // 04
			ImageSpaceEffect* parentEffect;  // 08
			std::uint64_t     labelWait;     // 10
			std::uint64_t*    writeLabel;    // 18
		};
		static_assert(sizeof(EffectDesc) == 0x20);

		struct EffectInput
		{
		public:
			// members
			std::int32_t                  texIndex;    // 00
			BSGraphics::TextureFilterMode filterMode;  // 04
		};
		static_assert(sizeof(EffectInput) == 0x08);

		virtual ~ImageSpaceEffect();  // 00

		// add
		// FO4VR's Render has a third argument, the scene's BSShaderUtil::SceneRenderState*, which BSImagespaceShader's hands to what it
		// draws with: a call through this declaration leaves it unset there
		virtual void Render(BSTriShape* a_geometry, ImageSpaceEffectParam* a_param);                                                   // 01
		virtual void Dispatch(ImageSpaceEffectParam* a_param, bool a_useAsyncPipe, std::uint32_t a_effect, EffectDesc* a_effectDesc);  // 02
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param);                                              // 03
		virtual void Shutdown();                                                                                                       // 04
		virtual void BorrowTextures(ImageSpaceEffectParam* a_param);                                                                   // 05
		virtual void ReturnTextures();                                                                                                 // 06
		virtual void UpdateComputeShaderParam(std::uint32_t a_effect);                                                                 // 07
		virtual bool IsActive();                                                                                                       // 08
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param);                                                                     // 09
		virtual bool SetRenderStates(ImageSpaceEffectParam* a_param);                                                                  // 0A
		virtual bool RestoreRenderStates(ImageSpaceEffectParam* a_param);                                                              // 0B

		// members
		bool                                      isActive;              // 08
		bool                                      paramsChanged;         // 09
		NiTPrimitiveArray<ImageSpaceEffect*>      effectList;            // 10
		NiTPrimitiveArray<ImageSpaceEffectParam*> effectParamList;       // 28
		NiTPrimitiveArray<ImageSpaceTexture*>     textures;              // 40
		NiTPrimitiveArray<ImageSpaceTexture*>     vsTextures;            // 58
		NiTPrimitiveArray<EffectInput*>           effectInputs;          // 70
		NiTPrimitiveArray<std::int32_t*>          effectOutput;          // 88
		bool                                      isComputeShader;       // A0
		std::uint32_t                             nbOutput;              // A4
		bool                                      useDynamicResolution;  // A8
	};
	static_assert(sizeof(ImageSpaceEffect) == 0xB0);

	class ImageSpaceTexture
	{
	public:
		// members
		bool                           forceAniso;      // 00
		NiTexture*                     texture;         // 08
		std::int32_t                   renderTarget;    // 10
		std::int32_t                   depthBuffer;     // 14
		std::int32_t                   stencilBuffer;   // 18
		BSGraphics::TextureFilterMode  filterMode;      // 1C
		BSGraphics::TextureAddressMode clampMode;       // 20
		bool                           acquiredTarget;  // 24
	};
	static_assert(sizeof(ImageSpaceTexture) == 0x28);

	class __declspec(novtable) ImageSpaceEffectOption :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectOption };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectOption };

		// members
		NiTPrimitiveArray<bool> effectOn;  // B0
	};
	static_assert(sizeof(ImageSpaceEffectOption) == 0xC8);

	class __declspec(novtable) ImageSpaceEffectBokehDepthOfField :
		public ImageSpaceEffectOption  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectBokehDepthOfField };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectBokehDepthOfField };

		virtual ~ImageSpaceEffectBokehDepthOfField() override;  // 00

		// override (ImageSpaceEffect)
		virtual void Render(BSTriShape* a_geometry, ImageSpaceEffectParam* a_param) override;       // 01
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param) override;  // 03
		virtual bool IsActive() override;                                                           // 08
	};
	static_assert(sizeof(ImageSpaceEffectBokehDepthOfField) == 0xC8);

	class __declspec(novtable) ImageSpaceEffectDepthOfField :
		public ImageSpaceEffectOption  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectDepthOfField };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectDepthOfField };

		virtual ~ImageSpaceEffectDepthOfField() override;  // 00

		// override (ImageSpaceEffect)
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param) override;  // 03
		virtual void BorrowTextures(ImageSpaceEffectParam* a_param) override;                       // 05
		virtual void ReturnTextures() override;                                                     // 06
		virtual bool IsActive() override;                                                           // 08
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param) override;                         // 09

		// members
		ImageSpaceTexture maskBuffer;  // 0C8
		ImageSpaceTexture buffer[3];   // 0F0
		bool              useFog;      // 168
	};
	static_assert(sizeof(ImageSpaceEffectDepthOfField) == 0x170);

	class __declspec(novtable) ImageSpaceEffectHDR :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectHDR };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectHDR };

		virtual ~ImageSpaceEffectHDR() override;  // 00

		// override (ImageSpaceEffect)
		virtual void Render(BSTriShape* a_geometry, ImageSpaceEffectParam* a_param) override;       // 01
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param) override;  // 03
		virtual void Shutdown() override;                                                           // 04
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param) override;                         // 09

		// Whether the Pip-Boy's screen is masked out of the effect.
		[[nodiscard]] static bool& UsePipboyScreenMask()
		{
			static REL::Relocation<bool*> value{ REL::VariantID(405286, 2678029, 0x3924704, 4784697) };  // VR: tested
			return *value;
		}
	};
	static_assert(sizeof(ImageSpaceEffectHDR) == 0xB0);

	class __declspec(novtable) ImageSpaceEffectFullScreenBlur :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectFullScreenBlur };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectFullScreenBlur };

		virtual ~ImageSpaceEffectFullScreenBlur() override;  // 00

		// override (ImageSpaceEffect)
		virtual void Render(BSTriShape* a_geometry, ImageSpaceEffectParam* a_param) override;       // 01
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param) override;  // 03
		virtual void BorrowTextures(ImageSpaceEffectParam* a_param) override;                       // 05
		virtual void ReturnTextures() override;                                                     // 06
		virtual bool IsActive() override;                                                           // 08
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param) override;                         // 09

		inline static REL::Relocation<bool*> bDisable{ REL::RelocationID(372489, 2713225) };

		// members
		ImageSpaceTexture buffer[3];  // B0
	};
	static_assert(sizeof(ImageSpaceEffectFullScreenBlur) == 0x128);

	class __declspec(novtable) ImageSpaceEffectGetHit :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectGetHit };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectGetHit };

		virtual ~ImageSpaceEffectGetHit();  // 00

		// override (ImageSpaceEffect)
		virtual void Render(BSTriShape* a_geometry, ImageSpaceEffectParam* a_param) override;       // 01
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param) override;  // 03
		virtual void BorrowTextures(ImageSpaceEffectParam* a_param) override;                       // 05
		virtual void ReturnTextures() override;                                                     // 06
		virtual bool IsActive() override;                                                           // 08
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param) override;                         // 09

		inline static REL::Relocation<bool*> bDisable{ REL::RelocationID(1523708, 2713237) };

		// members
		float*            data;       // B0
		ImageSpaceTexture buffer[2];  // B8
	};
	static_assert(sizeof(ImageSpaceEffectGetHit) == 0x108);

	class __declspec(novtable) ImageSpaceEffectMotionBlur :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectMotionBlur };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectMotionBlur };

		virtual ~ImageSpaceEffectMotionBlur();  // 00

		// override (ImageSpaceEffect)
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param) override;  // 03
		virtual bool IsActive() override;                                                           // 08
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param) override;                         // 09
	};
	static_assert(sizeof(ImageSpaceEffectMotionBlur) == 0xB0);

	class __declspec(novtable) ImageSpaceEffectPipboyScreen :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectPipboyScreen };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectPipboyScreen };

		virtual ~ImageSpaceEffectPipboyScreen();  // 00

		// override (ImageSpaceEffect)
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param) override;  // 03
		virtual void ReturnTextures() override;                                                     // 06
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param) override;                         // 09

		inline static REL::Relocation<bool*> bPowerArmorPipboy{ REL::RelocationID(1065542, 2713203) };

#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		// members, none on VR
		NiPointer<NiTexture> scanlineTexture;  // B0
		NiPointer<NiTexture> vScanTexture;     // B8
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ImageSpaceEffectPipboyScreen) == 0xB0);
#else
	static_assert(sizeof(ImageSpaceEffectPipboyScreen) == 0xC0);
#endif

	class __declspec(novtable) ImageSpaceEffectRadialBlur :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectRadialBlur };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectRadialBlur };

		virtual ~ImageSpaceEffectRadialBlur();  // 00

		// override (ImageSpaceEffect)
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param) override;  // 03
		virtual bool IsActive() override;                                                           // 08
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param) override;                         // 09

		inline static REL::Relocation<bool*> bDisable{ REL::RelocationID(1500590, 2713240) };
	};
	static_assert(sizeof(ImageSpaceEffectRadialBlur) == 0xB0);

	class __declspec(novtable) ImageSpaceEffectTemporalAA :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectTemporalAA };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectTemporalAA };

		virtual ~ImageSpaceEffectTemporalAA();  // 00

		// override (ImageSpaceEffect)
		virtual void Render(BSTriShape* a_geometry, ImageSpaceEffectParam* a_param) override;       // 01
		virtual void Setup(ImageSpaceManager* a_manager, ImageSpaceEffectParam* a_param) override;  // 03
		virtual bool IsActive() override;                                                           // 08
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param) override;                         // 09

		inline static REL::Relocation<std::uint32_t*> MaskS{ REL::RelocationID(775377, 2713052) };

		// members
		float previousInvTexSizeX;         // B0
		float previousInvTexSizeY;         // B4
		float previousDynamicWidthRatio;   // B8
		float previousDynamicHeightRatio;  // BC
	};
	static_assert(sizeof(ImageSpaceEffectTemporalAA) == 0xC0);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectBlurCS :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectBlurCS };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectBlurCS };

		// add
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10

		// members
		std::int32_t radius;      // B0
		bool         brightPass;  // B4
		bool         hdrPass;     // B5
		std::int32_t blurWidth;   // B8 - 320, 480 or 1024, else 320's shader
		std::int32_t blurHeight;  // BC - 180, 270 or 1024, else 180's shader
	};
	static_assert(sizeof(ImageSpaceEffectBlurCS) == 0xC0);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectBlur :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectBlur };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectBlur };

		// add
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F

		// members
		std::int32_t radius;         // B0
		bool         brightPass;     // B4
		bool         hdrPass;        // B5
		bool         computeShader;  // B6
	};
	static_assert(sizeof(ImageSpaceEffectBlur) == 0xB8);

	/**
	 * A ImageSpaceEffect of the engine's. It adds no fields to ImageSpaceEffect.
	 */
	class __declspec(novtable) ImageSpaceEffectAmbientOcclusion :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectAmbientOcclusion };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectAmbientOcclusion };
	};
	static_assert(sizeof(ImageSpaceEffectAmbientOcclusion) == 0xB0);

	/**
	 * A ImageSpaceEffectOption of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectDepthOfFieldSplitScreen :
		public ImageSpaceEffectOption  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectDepthOfFieldSplitScreen };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectDepthOfFieldSplitScreen };

		// members
		ImageSpaceTexture maskBuffer;  // C8
		ImageSpaceTexture buffer[4];   // F0
		ImageSpaceTexture depth;       // 190
	};
	static_assert(sizeof(ImageSpaceEffectDepthOfFieldSplitScreen) == 0x1B8);

	/**
	 * A ImageSpaceEffect of the engine's. It adds no fields to ImageSpaceEffect.
	 */
	class __declspec(novtable) ImageSpaceEffectFullScreenColor :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectFullScreenColor };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectFullScreenColor };
	};
	static_assert(sizeof(ImageSpaceEffectFullScreenColor) == 0xB0);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: a full-screen image space effect (its constructor clears isActive). It adds no fields to ImageSpaceEffect.
	 */
	class __declspec(novtable) ImageSpaceEffectFullScreenVR :
		public ImageSpaceEffect  // 00
	{
	public:
	};
	static_assert(sizeof(ImageSpaceEffectFullScreenVR) == 0xB0);
#endif

	/**
	 * A ImageSpaceEffect of the engine's. It adds no fields to ImageSpaceEffect.
	 */
	class __declspec(novtable) ImageSpaceEffectHDRCS :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectHDRCS };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectHDRCS };
	};
	static_assert(sizeof(ImageSpaceEffectHDRCS) == 0xB0);

	/**
	 * A ImageSpaceEffect of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ImageSpaceEffectHUDGlass :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectHUDGlass };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectHUDGlass };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unkB0[0x228];  // VR B0
#else
		std::uint8_t unkB0[0x68];  // B0
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ImageSpaceEffectHUDGlass) == 0x2D8);
#else
	static_assert(sizeof(ImageSpaceEffectHUDGlass) == 0x118);
#endif

	/**
	 * A ImageSpaceEffect of the engine's. It adds no fields to ImageSpaceEffect.
	 */
	class __declspec(novtable) ImageSpaceEffectMap :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectMap };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectMap };
	};
	static_assert(sizeof(ImageSpaceEffectMap) == 0xB0);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectNoise :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectNoise };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectNoise };

		// members
		ImageSpaceTexture noiseMap;                 // B0
		ImageSpaceTexture intermediate;             // D8 - what the first pass draws into and the second one reads
		ImageSpaceTexture permutedTexture;          // 100
		ImageSpaceTexture permutedGradientTexture;  // 128
		std::uint8_t      permutations[512];        // 150 - 256 numbers, twice
		float             textureRatio0[4];         // 350
		float             textureRatio1[4];         // 360
		bool              loaded;                   // 370 - InitializeUtilityBuffers ran
	};
	static_assert(sizeof(ImageSpaceEffectNoise) == 0x378);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectRefraction :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectRefraction };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectRefraction };

		// members
		ImageSpaceTexture refractionData;  // B0
	};
	static_assert(sizeof(ImageSpaceEffectRefraction) == 0xD8);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectScalableAmbientObscurance :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectScalableAmbientObscurance };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectScalableAmbientObscurance };

		// members
		std::int32_t currentFrame;  // B0 - 0 or 1 in turn: which of the two passes of a step runs
		bool         editorMode;    // B4
	};
	static_assert(sizeof(ImageSpaceEffectScalableAmbientObscurance) == 0xB8);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectScalableAmbientObscuranceCS :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectScalableAmbientObscuranceCS };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectScalableAmbientObscuranceCS };

		// members
		float        progInfos[4];                // B0 - from here to dynamicResolutionInfo: the constants of the occlusion's pass; back from the screen to the view
		float        ssaoInfos[4];                // C0 - a random turn, then the settings
		float        screenInfos[4];              // D0 - width and height, and 1 over each
		float        dynamicResolutionInfo[4];    // E0 - the two ratios, then the last frame's over this one's
		float        clipInfos[4];                // F0 - near * far, near - far, far, 0
		float        blurScreenInfos[4];          // 100
		std::int32_t currentFrame;                // 110
		bool         editorMode;                  // 114
		float        previousDynamicWidthRatio;   // 118
		float        previousDynamicHeightRatio;  // 11C
		bool         depthBufferRendering;        // 120
		bool         aoEnabled;                   // 121
	};
	static_assert(sizeof(ImageSpaceEffectScalableAmbientObscuranceCS) == 0x128);

	/**
	 * A ImageSpaceEffect of the engine's. It adds no fields to ImageSpaceEffect.
	 */
	class __declspec(novtable) ImageSpaceEffectSunbeams :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectSunbeams };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectSunbeams };
	};
	static_assert(sizeof(ImageSpaceEffectSunbeams) == 0xB0);

	/**
	 * A ImageSpaceEffect of the engine's. It adds no fields to ImageSpaceEffect.
	 */
	class __declspec(novtable) ImageSpaceEffectUpsampleDynamicResolution :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectUpsampleDynamicResolution };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectUpsampleDynamicResolution };
	};
	static_assert(sizeof(ImageSpaceEffectUpsampleDynamicResolution) == 0xB0);

	/**
	 * A ImageSpaceEffect of the engine's. It adds no fields to ImageSpaceEffect.
	 */
	class __declspec(novtable) ImageSpaceEffectVLS :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectVLS };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectVLS };
	};
	static_assert(sizeof(ImageSpaceEffectVLS) == 0xB0);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectVLSLight :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectVLSLight };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectVLSLight };

		// members
		void*        unkB0;                  // B0 - counted
		void*        unkB8;                  // B8
		float        lightConstants[16][4];  // C0
		float        compositeConstants[4];  // 1C0
		std::uint8_t unk1D0[0x20];           // 1D0
	};
	static_assert(sizeof(ImageSpaceEffectVLSLight) == 0x1F0);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectVatsTarget :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectVatsTarget };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectVatsTarget };

		// override (ImageSpaceEffect)
		virtual bool UpdateParams(ImageSpaceEffectParam* a_param) override;  // 09

		/**
		 * Switches off the override colour of the VATS target highlight (clears its global flag).
		 */
		static void ClearOverrideColor()
		{
			using func_t = decltype(&ImageSpaceEffectVatsTarget::ClearOverrideColor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1187937, 2317987) };  // VR: verified
			return func();
		}

		/**
		 * Whether the highlight has the override color (SetOverrideColor).
		 */
		[[nodiscard]] static bool& GetOverrideColorActive()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(384369, 2712810, 0x6885B4C) };  // VR: checked
			return *data;
		}

		/**
		 * The highlight's color while GetOverrideColorActive is true.
		 */
		[[nodiscard]] static NiColor& GetOverrideColor()
		{
			static REL::Relocation<NiColor*> data{ REL::VariantID(1285265, 2712811, 0x6885B50) };  // VR: checked
			return *data;
		}

		// members
		NiPointer<NiTexture> effectsTexture;  // B0 - Textures/VatsFX/VatsFX.dds
		NiPointer<NiTexture> vScanTexture;    // B8 - Textures/AnimObjects/Pipboy/PipboyVScan.dds
	};
	static_assert(sizeof(ImageSpaceEffectVatsTarget) == 0xC0);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectWaterDisplacement :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectWaterDisplacement };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectWaterDisplacement };

		/**
		 * Where the ripples of this frame start, for TESWaterSystem::AddRipple's: its place from the player, in units of 1024. Render draws a
		 * strip into the displacement map from each to the end with the same index, and empties both arrays. The name is ours.
		 */
		[[nodiscard]] static BSTArray<NiPoint2>& GetRippleStarts()
		{
			static REL::Relocation<BSTArray<NiPoint2>*> data{ REL::RelocationID(743674, 2713171) };  // VR: tested
			return *data;
		}

		/**
		 * Where they end: the start with half of AddRipple's value added to both parts.
		 */
		[[nodiscard]] static BSTArray<NiPoint2>& GetRippleEnds()
		{
			static REL::Relocation<BSTArray<NiPoint2>*> data{ REL::RelocationID(85370, 2713168) };  // VR: tested
			return *data;
		}

		// members
		NiPointer<BSTriShape> partialScreenTriShape;    // B0
		float                 time;                     // B8
		float                 lastTime;                 // BC
		float                 timeBetweenRipples;       // C0
		float                 timeSinceLastRipple;      // C4
		float                 timeBetweenSimulations;   // C8
		float                 timeSinceLastSimulation;  // CC
	};
	static_assert(sizeof(ImageSpaceEffectWaterDisplacement) == 0xD0);

	/**
	 * A ImageSpaceEffectParam of the engine's.
	 */
	class __declspec(novtable) ImageSpaceShaderParam :
		public ImageSpaceEffectParam  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceShaderParam };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceShaderParam };

		/**
		 * Makes room for a number of constants (four floats each) for either shader.
		 */
		void ResizeConstantGroup(std::int32_t a_vertexConstants, std::int32_t a_pixelConstants)
		{
			using func_t = decltype(&ImageSpaceShaderParam::ResizeConstantGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(707810, 2317251) };  // VR: checked
			return func(this, a_vertexConstants, a_pixelConstants);
		}

		/**
		 * Sets one constant of the pixel shader. No bounds check: see ResizeConstantGroup.
		 */
		void SetPixelConstant(std::int32_t a_index, float a_x, float a_y, float a_z, float a_w)
		{
			using func_t = decltype(&ImageSpaceShaderParam::SetPixelConstant);
			static REL::Relocation<func_t> func{ REL::RelocationID(959652, 2317840) };  // VR: checked
			return func(this, a_index, a_x, a_y, a_z, a_w);
		}

		/**
		 * Sets one constant of the vertex shader. No bounds check: see ResizeConstantGroup.
		 */
		void SetVertexConstant(std::int32_t a_index, float a_x, float a_y, float a_z, float a_w)
		{
			using func_t = decltype(&ImageSpaceShaderParam::SetVertexConstant);
			static REL::Relocation<func_t> func{ REL::RelocationID(614318, 2317838) };  // VR: checked
			return func(this, a_index, a_x, a_y, a_z, a_w);
		}

		// members
		std::int32_t                                     filterMode;               // 08 - -1 leaves the effect's own
		bool                                             clear;                    // 0C - the target is cleared with clearColor first
		NiColorA                                         clearColor;               // 10
		bool                                             stencil;                  // 20 - draws with depthStencilStencilMode and stencilTestRef
		std::int32_t                                     depthStencilStencilMode;  // 24
		std::uint32_t                                    stencilTestRef;           // 28
		float                                            dofBlurRadius;            // 2C
		float*                                           vertexConstantGroup;      // 30 - vertexSize registers of four
		std::int32_t                                     vertexSize;               // 38
		float*                                           pixelConstantGroup;       // 40 - pixelSize registers of four
		std::int32_t                                     pixelSize;                // 48
		NiTObjectArray<NiPointer<NiTexture>>             textures;                 // 50
		NiTPrimitiveArray<BSGraphics::TextureFilterMode> filters;                  // 68
		std::uint32_t                                    dispatchX;                // 80 - the groups a compute shader runs
		std::uint32_t                                    dispatchY;                // 84
		std::uint32_t                                    slice;                    // 88
	};
	static_assert(sizeof(ImageSpaceShaderParam) == 0x90);

	/**
	 * A ImageSpaceEffect of the engine's.
	 */
	class __declspec(novtable) ImageSpaceEffectModMenu :
		public ImageSpaceEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectModMenu };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectModMenu };

		// members
		NiPointer<NiRefObject> unkB0;  // B0
		NiPointer<NiRefObject> unkB8;  // B8
	};
	static_assert(sizeof(ImageSpaceEffectModMenu) == 0xC0);

	/**
	 * The rain splashes image space effect. Fallout 4 VR has no such class: its RTTI and
	 * VTABLE entries are 0 there.
	 */
	class __declspec(novtable) ImageSpaceEffectRainSplash :
		public ImageSpaceEffectOption  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageSpaceEffectRainSplash };
		static constexpr auto VTABLE{ VTABLE::ImageSpaceEffectRainSplash };

		// members
		std::byte     splashSizes[0x18];  // C8 - a BSTArray of BSTArrays, a slot each
		std::uint8_t  unkE0[0x10];        // E0
		std::uint32_t nextSlot;           // F0
		std::uint8_t  unkF4[0xC];         // F4
	};
	static_assert(sizeof(ImageSpaceEffectRainSplash) == 0x100);

	/**
	 * An ImageSpaceEffectParam of the engine's.
	 */
	class __declspec(novtable) BSImagespaceShaderCopyParam :
		public ImageSpaceEffectParam  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderCopyParam };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderCopyParam };

		// override (ImageSpaceEffectParam)
		~BSImagespaceShaderCopyParam() override;  // 00

		// members
		bool pointSample;  // 08
	};
	static_assert(sizeof(BSImagespaceShaderCopyParam) == 0x10);
}
