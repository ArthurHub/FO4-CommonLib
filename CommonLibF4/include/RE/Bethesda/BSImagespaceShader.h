#pragma once

#include "RE/Bethesda/BSShader.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/ImageSpaceEffect.h"
#include "RE/NetImmerse/NiColor.h"

namespace RE
{
	class BSShadowFrustumLight;

	class NiCamera;

	/**
	 * A BSShader of the engine's.
	 * From 1.10.984 on BSShader is 0x78 larger and ImageSpaceEffect 0x78 further: the flat build
	 * has 1.10.163's layout, so a cast to ImageSpaceEffect is wrong on 1.10.984 and later.
	 */
	class __declspec(novtable) BSImagespaceShader :
		public BSShader,         // 00
		public ImageSpaceEffect  // 118
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShader };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShader };

		// add
		virtual void SetupComputeShaderResources();  // 0D - PDB: BSImagespaceShader::SetupComputeShaderResources(bool)
		virtual void PreRender();                    // 0E
		virtual void PostRender();                   // 0F
		virtual void Initialize();                   // 10 - PDB: BSImagespaceShader::Initialize(void)
		virtual void GetImagespaceFXMacros();        // 11 - PDB: BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros(BSGraphics::ShaderMacro *)

		// members
		const char*           techniqueName;         // 1C8
		const char*           shaderFileName;        // 1D0
		std::uint32_t         unk1D8;                // 1D8
		std::uint8_t          unk1DC;                // 1DC
		BSTArray<const char*> vertexConstantNames;   // 1E0
		BSTArray<const char*> pixelConstantNames;    // 1F8 - a compute shader's too
		BSTArray<const char*> textureNames;          // 210
		BSTArray<const char*> unorderedAccessNames;  // 228
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSShader is larger there
	static_assert(sizeof(BSImagespaceShader) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceComputeShader :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceComputeShader };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceComputeShader };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceComputeShader) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderAlphaBlend :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderAlphaBlend };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderAlphaBlend };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderAlphaBlend) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderAmbientOcclusion :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderAmbientOcclusion };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderAmbientOcclusion };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderAmbientOcclusion) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderAmbientOcclusionBlur :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderAmbientOcclusionBlur };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderAmbientOcclusionBlur };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderAmbientOcclusionBlur) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlur11 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlur11 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlur11 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlur11) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlur13 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlur13 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlur13 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlur13) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlur15 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlur15 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlur15 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlur15) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlur3 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlur3 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlur3 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlur3) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlur5 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlur5 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlur5 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlur5) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlur7 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlur7 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlur7 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlur7) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlur9 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlur9 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlur9 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlur9) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurX11_480CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurX11_480CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurX11_480CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurX11_480CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurX13_480CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurX13_480CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurX13_480CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurX13_480CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurX15_480CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurX15_480CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurX15_480CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurX15_480CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurX3_480CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurX3_480CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurX3_480CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurX3_480CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurX5_480CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurX5_480CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurX5_480CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurX5_480CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurX7_480CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurX7_480CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurX7_480CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurX7_480CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurX9_480CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurX9_480CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurX9_480CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurX9_480CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurY11_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurY11_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurY11_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurY11_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurY13_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurY13_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurY13_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurY13_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurY15_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurY15_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurY15_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurY15_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurY3_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurY3_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurY3_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurY3_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurY5_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurY5_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurY5_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurY5_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurY7_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurY7_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurY7_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurY7_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBlurY9_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBlurY9_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBlurY9_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBlurY9_270CS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBokehDepthOfFieldPass1 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBokehDepthOfFieldPass1 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBokehDepthOfFieldPass1 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBokehDepthOfFieldPass1) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBokehDepthOfFieldPass2 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBokehDepthOfFieldPass2 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBokehDepthOfFieldPass2 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBokehDepthOfFieldPass2) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBokehDepthOfFieldPass3 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBokehDepthOfFieldPass3 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBokehDepthOfFieldPass3 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBokehDepthOfFieldPass3) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBokehDepthOfFieldPass4 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBokehDepthOfFieldPass4 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBokehDepthOfFieldPass4 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBokehDepthOfFieldPass4) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBokehDepthOfFieldPass4Fogged :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBokehDepthOfFieldPass4Fogged };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBokehDepthOfFieldPass4Fogged };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBokehDepthOfFieldPass4Fogged) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlur11 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlur11 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlur11 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlur11) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlur13 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlur13 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlur13 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlur13) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlur15 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlur15 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlur15 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlur15) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlur3 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlur3 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlur3 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlur3) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlur5 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlur5 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlur5 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlur5) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlur7 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlur7 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlur7 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlur7) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlur9 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlur9 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlur9 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlur9) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlurY11_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlurY11_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlurY11_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlurY11_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlurY13_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlurY13_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlurY13_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlurY13_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlurY15_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlurY15_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlurY15_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlurY15_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlurY3_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlurY3_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlurY3_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlurY3_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlurY5_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlurY5_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlurY5_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlurY5_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlurY7_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlurY7_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlurY7_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlurY7_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassBlurY9_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassBlurY9_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassBlurY9_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassBlurY9_270CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassHDRBlurY15_1024CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassHDRBlurY15_1024CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassHDRBlurY15_1024CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassHDRBlurY15_1024CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassHDRBlurY15_180CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassHDRBlurY15_180CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassHDRBlurY15_180CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassHDRBlurY15_180CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderBrightPassHDRBlurY15_270CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderBrightPassHDRBlurY15_270CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderBrightPassHDRBlurY15_270CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderBrightPassHDRBlurY15_270CS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderCopy :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderCopy };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderCopy };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderCopy) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderCopyScaleBias :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderCopyScaleBias };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderCopyScaleBias };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderCopyScaleBias) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderCopyShadowMapToArray :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderCopyShadowMapToArray };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderCopyShadowMapToArray };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderCopyShadowMapToArray) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderCopyStencil :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderCopyStencil };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderCopyStencil };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderCopyStencil) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderCopyVisAlpha :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderCopyVisAlpha };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderCopyVisAlpha };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderCopyVisAlpha) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderCopyWaterMask :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderCopyWaterMask };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderCopyWaterMask };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderCopyWaterMask) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderDepthOfField :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderDepthOfField };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderDepthOfField };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderDepthOfField) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderDepthOfFieldFogged :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderDepthOfFieldFogged };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderDepthOfFieldFogged };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderDepthOfFieldFogged) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderDepthOfFieldSplitScreen :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderDepthOfFieldSplitScreen };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderDepthOfFieldSplitScreen };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderDepthOfFieldSplitScreen) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderDistantBlur :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderDistantBlur };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderDistantBlur };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderDistantBlur) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderDistantBlurFogged :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderDistantBlurFogged };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderDistantBlurFogged };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderDistantBlurFogged) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderDoubleVision :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderDoubleVision };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderDoubleVision };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderDoubleVision) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderDownsampleDepth :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderDownsampleDepth };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderDownsampleDepth };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderDownsampleDepth) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSImagespaceShaderFXAA :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderFXAA };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderFXAA };

		// members
		std::uint8_t unk240[0x90];  // 240
	};
	// 0x2D0 on 1.10.163, 0x348 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderFXAA) == 0x2D0);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderFullScreenColor :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderFullScreenColor };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderFullScreenColor };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderFullScreenColor) == 0x240);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: the shader of ImageSpaceEffectFullScreenVR. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderFullScreenVR :
		public BSImagespaceShader  // 00
	{
	public:
	};
	static_assert(sizeof(BSImagespaceShaderFullScreenVR) == 0x240);
#endif

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderGammaCorrect :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderGammaCorrect };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderGammaCorrect };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderGammaCorrect) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderGammaCorrectLUT :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderGammaCorrectLUT };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderGammaCorrectLUT };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderGammaCorrectLUT) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderGammaCorrectResize :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderGammaCorrectResize };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderGammaCorrectResize };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderGammaCorrectResize) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderGammaLinearize :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderGammaLinearize };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderGammaLinearize };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderGammaLinearize) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderGreyScale :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderGreyScale };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderGreyScale };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderGreyScale) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRBlurX15_1024CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRBlurX15_1024CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRBlurX15_1024CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRBlurX15_1024CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRBlurX15_320CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRBlurX15_320CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRBlurX15_320CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRBlurX15_320CS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRBlurX15_480CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRBlurX15_480CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRBlurX15_480CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRBlurX15_480CS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample16 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample16 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample16 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample16) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample16LightAdapt :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample16LightAdapt };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample16LightAdapt };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample16LightAdapt) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample16Lum :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample16Lum };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample16Lum };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample16Lum) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample16LumCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample16LumCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample16LumCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample16LumCS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample16LumClamp :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample16LumClamp };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample16LumClamp };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample16LumClamp) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample2LightAdaptCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample2LightAdaptCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample2LightAdaptCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample2LightAdaptCS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample4 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample4 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample4 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample4) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample4CS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample4CS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample4CS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample4CS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample4LightAdapt :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample4LightAdapt };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample4LightAdapt };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample4LightAdapt) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample4LumCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample4LumCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample4LumCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample4LumCS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample4LumClamp :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample4LumClamp };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample4LumClamp };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample4LumClamp) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample4RGB2Lum :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample4RGB2Lum };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample4RGB2Lum };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample4RGB2Lum) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRDownSample64RGB2LumCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRDownSample64RGB2LumCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRDownSample64RGB2LumCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRDownSample64RGB2LumCS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRTonemapBlendCinematic :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRTonemapBlendCinematic };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRTonemapBlendCinematic };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRTonemapBlendCinematic) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHDRTonemapBlendCinematicFade :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHDRTonemapBlendCinematicFade };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHDRTonemapBlendCinematicFade };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHDRTonemapBlendCinematicFade) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHUDGlass :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHUDGlass };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHUDGlass };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHUDGlass) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHUDGlassBlurX :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHUDGlassBlurX };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHUDGlassBlurX };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHUDGlassBlurX) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHUDGlassBlurY :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHUDGlassBlurY };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHUDGlassBlurY };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHUDGlassBlurY) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHUDGlassClear :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHUDGlassClear };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHUDGlassClear };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHUDGlassClear) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSImagespaceShaderHUDGlassCopy :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHUDGlassCopy };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHUDGlassCopy };

		// members
		std::uint8_t unk240[0x10];  // 240
	};
	// 0x250 on 1.10.163, 0x2C8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHUDGlassCopy) == 0x250);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHUDGlassDropShadow :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHUDGlassDropShadow };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHUDGlassDropShadow };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHUDGlassDropShadow) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's.
	 */
	class __declspec(novtable) BSImagespaceShaderHUDGlassMarkers :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderHUDGlassMarkers };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderHUDGlassMarkers };

		// members
		void*    texture;   // 240
		float    scale[2];  // 248
		NiColorA color;     // 250
	};
	// 0x260 on 1.10.163, 0x2D8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderHUDGlassMarkers) == 0x260);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: a HUD glass shader. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderHUDGlassMaskRects :
		public BSImagespaceShader  // 00
	{
	public:
	};
	static_assert(sizeof(BSImagespaceShaderHUDGlassMaskRects) == 0x240);
#endif

	/**
	 * A BSImagespaceShader of the engine's.
	 */
	class __declspec(novtable) BSImagespaceShaderLensFlare :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderLensFlare };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderLensFlare };

		/**
		 * Draws the lens flares of the lights that are seen. FO4VR's is RenderLensFlareVR.
		 */
		static void RenderLensFlare(NiCamera& a_camera)
		{
			using func_t = decltype(&BSImagespaceShaderLensFlare::RenderLensFlare);
			static REL::Relocation<func_t> func{ REL::VariantID(676108, 2317547, 0) };  // VR: broken (one argument more there)
			return func(a_camera);
		}

		/**
		 * FO4VR's RenderLensFlare, with the scene's render state. FO4VR never calls it itself.
		 */
		static void RenderLensFlareVR(NiCamera& a_camera, BSShaderUtil::SceneRenderState* a_state)
		{
			using func_t = decltype(&BSImagespaceShaderLensFlare::RenderLensFlareVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x27FA4D0) };  // VR: checked
			return func(a_camera, a_state);
		}

		// members
		ImageSpaceShaderParam param;             // 240
		ImageSpaceTexture     renderTarget;      // 2D0
		ImageSpaceTexture     lensFlareTexture;  // 2F8
		ImageSpaceTexture     depthTexture;      // 320
		float                 angle;             // 348
		float                 alignment;         // 34C
	};
	// 0x350 on 1.10.163, 0x3C8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderLensFlare) == 0x350);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderLensFlareVisibility :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderLensFlareVisibility };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderLensFlareVisibility };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderLensFlareVisibility) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderLocalMap :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderLocalMap };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderLocalMap };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderLocalMap) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderLocalMapCompanion :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderLocalMapCompanion };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderLocalMapCompanion };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderLocalMapCompanion) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderMap :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderMap };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderMap };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderMap) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderModMenuEffect :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderModMenuEffect };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderModMenuEffect };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderModMenuEffect) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderModMenuGlowComposite :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderModMenuGlowComposite };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderModMenuGlowComposite };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderModMenuGlowComposite) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderMotionBlur :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderMotionBlur };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderMotionBlur };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderMotionBlur) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderNoiseNormalmap :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderNoiseNormalmap };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderNoiseNormalmap };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderNoiseNormalmap) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderNoiseScrollAndBlend :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderNoiseScrollAndBlend };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderNoiseScrollAndBlend };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderNoiseScrollAndBlend) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderNonHDRBlur11 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderNonHDRBlur11 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderNonHDRBlur11 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderNonHDRBlur11) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderNonHDRBlur13 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderNonHDRBlur13 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderNonHDRBlur13 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderNonHDRBlur13) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderNonHDRBlur15 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderNonHDRBlur15 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderNonHDRBlur15 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderNonHDRBlur15) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderNonHDRBlur3 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderNonHDRBlur3 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderNonHDRBlur3 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderNonHDRBlur3) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderNonHDRBlur5 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderNonHDRBlur5 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderNonHDRBlur5 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderNonHDRBlur5) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderNonHDRBlur7 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderNonHDRBlur7 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderNonHDRBlur7 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderNonHDRBlur7) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderNonHDRBlur9 :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderNonHDRBlur9 };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderNonHDRBlur9 };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderNonHDRBlur9) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderPipboyScreen :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderPipboyScreen };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderPipboyScreen };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderPipboyScreen) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderRadialBlur :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderRadialBlur };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderRadialBlur };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderRadialBlur) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderRadialBlurHigh :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderRadialBlurHigh };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderRadialBlurHigh };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderRadialBlurHigh) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderRadialBlurMedium :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderRadialBlurMedium };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderRadialBlurMedium };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderRadialBlurMedium) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader. Fallout 4 VR has no such class:
	 * its RTTI and VTABLE entries are 0 there.
	 */
	class __declspec(novtable) BSImagespaceShaderRainSplash :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderRainSplash };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderRainSplash };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderRainSplash) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader. Fallout 4 VR has no such class:
	 * its RTTI and VTABLE entries are 0 there.
	 */
	class __declspec(novtable) BSImagespaceShaderRainSplashDraw :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderRainSplashDraw };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderRainSplashDraw };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderRainSplashDraw) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader. Fallout 4 VR has no such class:
	 * its RTTI and VTABLE entries are 0 there.
	 */
	class __declspec(novtable) BSImagespaceShaderRainSplashUpdate :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderRainSplashUpdate };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderRainSplashUpdate };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderRainSplashUpdate) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderRefraction :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderRefraction };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderRefraction };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderRefraction) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOBlurH :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOBlurH };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOBlurH };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOBlurH) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOBlurHCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOBlurHCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOBlurHCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOBlurHCS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOBlurV :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOBlurV };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOBlurV };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOBlurV) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOBlurVCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOBlurVCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOBlurVCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOBlurVCS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOCameraAndMipsZCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOCameraAndMipsZCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOCameraAndMipsZCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOCameraAndMipsZCS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOCameraZ :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOCameraZ };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOCameraZ };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOCameraZ) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOCameraZCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOCameraZCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOCameraZCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOCameraZCS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOMinify :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOMinify };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOMinify };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOMinify) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOMinifyCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOMinifyCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOMinifyCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOMinifyCS) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAOMipsZCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAOMipsZCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAOMipsZCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAOMipsZCS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAORawAO :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAORawAO };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAORawAO };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAORawAO) == 0x240);

	/**
	 * A BSImagespaceComputeShader of the engine's. It adds no fields to BSImagespaceComputeShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAORawAOCS :
		public BSImagespaceComputeShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAORawAOCS };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAORawAOCS };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceComputeShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAORawAOCS) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSAORawAOEditor :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSAORawAOEditor };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSAORawAOEditor };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSAORawAOEditor) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSSLRBlurH :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSSLRBlurH };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSSLRBlurH };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSSLRBlurH) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSSLRBlurV :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSSLRBlurV };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSSLRBlurV };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSSLRBlurV) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSSLRPrepass :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSSLRPrepass };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSSLRPrepass };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSSLRPrepass) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSSLRRaytracing :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSSLRRaytracing };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSSLRRaytracing };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSSLRRaytracing) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderSunbeams :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderSunbeams };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderSunbeams };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderSunbeams) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderTemporalAA :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderTemporalAA };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderTemporalAA };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderTemporalAA) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderTemporalAAPipboy :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderTemporalAAPipboy };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderTemporalAAPipboy };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderTemporalAAPipboy) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderTemporalAAPowerArmorPipboy :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderTemporalAAPowerArmorPipboy };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderTemporalAAPowerArmorPipboy };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderTemporalAAPowerArmorPipboy) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderTextureMask :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderTextureMask };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderTextureMask };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderTextureMask) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderUpsampleDynamicResolution :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderUpsampleDynamicResolution };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderUpsampleDynamicResolution };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderUpsampleDynamicResolution) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderVLSApplication :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVLSApplication };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVLSApplication };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVLSApplication) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderVLSComposite :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVLSComposite };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVLSComposite };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVLSComposite) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's.
	 */
	class __declspec(novtable) BSImagespaceShaderVLSScatterAccum :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVLSScatterAccum };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVLSScatterAccum };

		// members
		BSShadowFrustumLight* light;  // 240 - whose rays are drawn
	};
	// 0x248 on 1.10.163, 0x2C0 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVLSScatterAccum) == 0x248);

	/**
	 * A BSImagespaceShader of the engine's.
	 */
	class __declspec(novtable) BSImagespaceShaderVLSSliceCoord :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVLSSliceCoord };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVLSSliceCoord };

		// members
		BSShadowFrustumLight* light;  // 240
	};
	// 0x248 on 1.10.163, 0x2C0 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVLSSliceCoord) == 0x248);

	/**
	 * A BSImagespaceShader of the engine's.
	 */
	class __declspec(novtable) BSImagespaceShaderVLSSliceInterp :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVLSSliceInterp };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVLSSliceInterp };

		// members
		BSShadowFrustumLight* light;  // 240
	};
	// 0x248 on 1.10.163, 0x2C0 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVLSSliceInterp) == 0x248);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderVLSSliceScatterInterp :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVLSSliceScatterInterp };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVLSSliceScatterInterp };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVLSSliceScatterInterp) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's.
	 */
	class __declspec(novtable) BSImagespaceShaderVLSSliceScatterRay :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVLSSliceScatterRay };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVLSSliceScatterRay };

		// members
		BSShadowFrustumLight* light;  // 240 - whose rays are drawn
	};
	// 0x248 on 1.10.163, 0x2C0 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVLSSliceScatterRay) == 0x248);

	/**
	 * A BSImagespaceShader of the engine's.
	 */
	class __declspec(novtable) BSImagespaceShaderVLSSliceStencil :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVLSSliceStencil };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVLSSliceStencil };

		// members
		BSShadowFrustumLight* light;  // 240
	};
	// 0x248 on 1.10.163, 0x2C0 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVLSSliceStencil) == 0x248);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderVLSSpotLight :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVLSSpotLight };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVLSSpotLight };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVLSSpotLight) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderVatsTarget :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVatsTarget };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVatsTarget };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVatsTarget) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderVatsTargetDebug :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderVatsTargetDebug };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderVatsTargetDebug };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderVatsTargetDebug) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderWaterBlendHeightmaps :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderWaterBlendHeightmaps };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderWaterBlendHeightmaps };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderWaterBlendHeightmaps) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderWaterDisplacementClearSimulation :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderWaterDisplacementClearSimulation };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderWaterDisplacementClearSimulation };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderWaterDisplacementClearSimulation) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderWaterDisplacementNormals :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderWaterDisplacementNormals };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderWaterDisplacementNormals };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderWaterDisplacementNormals) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderWaterDisplacementRainRipple :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderWaterDisplacementRainRipple };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderWaterDisplacementRainRipple };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderWaterDisplacementRainRipple) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderWaterDisplacementTexOffset :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderWaterDisplacementTexOffset };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderWaterDisplacementTexOffset };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderWaterDisplacementTexOffset) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderWaterDisplacementWadingRipple :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderWaterDisplacementWadingRipple };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderWaterDisplacementWadingRipple };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderWaterDisplacementWadingRipple) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderWaterRainHeightmap :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderWaterRainHeightmap };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderWaterRainHeightmap };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderWaterRainHeightmap) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderWaterSmoothHeightmap :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderWaterSmoothHeightmap };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderWaterSmoothHeightmap };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderWaterSmoothHeightmap) == 0x240);

	/**
	 * A BSImagespaceShader of the engine's. It adds no fields to BSImagespaceShader.
	 */
	class __declspec(novtable) BSImagespaceShaderWaterWadingHeightmap :
		public BSImagespaceShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderWaterWadingHeightmap };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderWaterWadingHeightmap };
	};
	// 0x240 on 1.10.163, 0x2B8 on 1.10.984 and later: BSImagespaceShader is larger there
	static_assert(sizeof(BSImagespaceShaderWaterWadingHeightmap) == 0x240);

	/**
	 * A BSImagespaceShaderCopy of the engine's. Its fields are not mapped. Only 1.10.984 and 1.11 have it.
	 */
	class __declspec(novtable) BSImagespaceShaderCopyNormals :
		public BSImagespaceShaderCopy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSImagespaceShaderCopyNormals };
		static constexpr auto VTABLE{ VTABLE::BSImagespaceShaderCopyNormals };

		// override (BSImagespaceShaderCopy)
		void GetImagespaceFXMacros() override;  // 11 - PDB: BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros(BSGraphics::ShaderMacro *)

		// members
		std::uint8_t unk240[0x78];  // 240
	};
	static_assert(sizeof(BSImagespaceShaderCopyNormals) == 0x2B8);
}
