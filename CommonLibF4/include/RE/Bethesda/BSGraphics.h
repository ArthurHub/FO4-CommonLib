#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSDFTiledLighting.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRect.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTexture.h"

#include "REX/W32/D3D11.h"

#include <intrin.h>

namespace RE
{
	class NiParticles;

	class BSGeometrySegmentData;
	class NiAlphaProperty;
	class NiTexture;
	class NiTransform;

	class BSIStream;
	enum class DXGI_MODE_SCALING;
	enum class DXGI_MODE_SCANLINE_ORDER;

	enum class TextureFileFormat
	{
		kBMP = 0,
		kJPG = 1,
		kTGA = 2,
		kPNG = 3,
		kDDS = 4,
		kPPM = 5,
		kDIB = 6,
		kHDR = 7,
		kPFM = 8,
	};

	class BSD3DResourceCreator;
	class BSDynamicTriShape;
	class BSTriShape;
	class NiDefaultAVObjectPalette;
	class BSResourceNiBinaryStream;
	class NiCamera;

	namespace BSTextureStreamer
	{
		struct ChunkDesc;
		struct ChunkReadDesc;
		template <class T>
		struct NativeDesc;
		class Stream;
	}
	class NiFrustum;

	struct DXGI_RATIONAL
	{
	public:
		// members
		std::uint32_t numerator;    // 00
		std::uint32_t denominator;  // 04
	};
	static_assert(sizeof(DXGI_RATIONAL) == 0x08);

	namespace BSGraphics
	{
		struct CameraStateData;

		/**
		 * The recorded draw of one render pass, which the flat games play back: counts first, then the states, textures and
		 * constants to set. Its fields are not mapped.
		 */
		struct CommandBuffer;

		/**
		 * The buffers of a shape made of lines. Its fields are not mapped.
		 */
		struct LineShape;

		enum class Format;
		enum class TextureAddressMode;

		struct TextureHeader
		{
		public:
			// members
			std::uint16_t height = 0;    // 00
			std::uint16_t width = 0;     // 02
			std::uint8_t  mipCount = 0;  // 04
			std::uint8_t  format = 0;    // 05
			std::uint8_t  flags = 0;     // 06
			std::uint8_t  tilemode = 0;  // 07
		};
		static_assert(sizeof(TextureHeader) == 0x8);

		class OcclusionQuery;

		class Texture
		{
		public:
			REX::W32::ID3D11ShaderResourceView* srv;              // 00
			REX::W32::ID3D11Texture2D*          texture;          // 08
			void*                               unk10;            // 10
			void*                               unk18;            // 18
			void*                               unk20;            // 20
			TextureHeader                       header;           // 28
			std::uint32_t                       unk30;            // 30
			std::uint32_t                       refCount;         // 34
			std::uint8_t                        unk38[4];         // 38
			std::uint8_t                        currentMipLevel;  // 3C
			std::uint8_t                        targetMipLevel;   // 3D
			std::uint8_t                        flags2;           // 3E: a mip level (Renderer::TextureUpgrade stores it), not flags
			std::uint8_t                        flags3;           // 3F
		};
		static_assert(sizeof(Texture) == 0x40);

		inline Texture* CreateTexture(TextureHeader& header, bool sRGB)
		{
			using func_t = Texture* (*)(TextureHeader& header, bool sRGB);
			static REL::Relocation<func_t> func{ REL::RelocationID(270276, 2277286) };  // VR: checked
			return func(header, sRGB);
		}

		inline void LoadTextureData(Texture* texture, char* data, std::uint32_t dataSize, std::uint32_t mipLevel)
		{
			using func_t = decltype(&BSGraphics::LoadTextureData);
			static REL::Relocation<func_t> func{ REL::RelocationID(415185, 2277289) };  // VR: checked
			return func(texture, data, dataSize, mipLevel);
		}

		// Makes the renderer's depth stencil state objects, once, as the renderer starts. A hook target; calling it again
		// makes a second set.
		inline void CreateDepthStencilStateObjects()
		{
			using func_t = void (*)();
			static REL::Relocation<func_t> func{ REL::RelocationID(690745, 2277494) };  // VR: checked
			return func();
		}

		/**
		 * The renderer's debug check of the calling thread: an empty function on every runtime.
		 */
		inline void CheckCurrentThread()
		{
			using func_t = void (*)();
			static REL::Relocation<func_t> func{ REL::RelocationID(787313, 2721510) };  // VR: tested
			return func();
		}

		/**
		 * The bits a pixel of a_format takes (a block format's per pixel: BC1 4, BC3 8), 0 for a format it doesn't know.
		 */
		[[nodiscard]] inline std::uint32_t BitsPerPixel(REX::W32::DXGI_FORMAT a_format)
		{
			using func_t = decltype(&BSGraphics::BitsPerPixel);
			static REL::Relocation<func_t> func{ REL::RelocationID(646420, 2277279) };  // VR: tested
			return func(a_format);
		}

		/**
		 * The sRGB twin of a_format (R8G8B8A8_UNORM gives R8G8B8A8_UNORM_SRGB), a_format itself when it has none.
		 */
		[[nodiscard]] inline REX::W32::DXGI_FORMAT MakeSRGB(REX::W32::DXGI_FORMAT a_format)
		{
			using func_t = decltype(&BSGraphics::MakeSRGB);
			static REL::Relocation<func_t> func{ REL::RelocationID(791646, 2277282) };  // VR: tested
			return func(a_format);
		}

		/**
		 * The size of one mip of a_width x a_height in a_format: a row's bytes (a row of 4x4 blocks for a block format)
		 * into a_rowBytes and the whole surface's into a_numBytes.
		 */
		inline void GetSurfaceInfo(std::uint32_t a_width, std::uint32_t a_height, REX::W32::DXGI_FORMAT a_format, std::uint32_t* a_numBytes, std::uint32_t* a_rowBytes)
		{
			using func_t = decltype(&BSGraphics::GetSurfaceInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1361424, 2277284) };  // VR: tested
			return func(a_width, a_height, a_format, a_numBytes, a_rowBytes);
		}

		/**
		 * A DDS file's pixel format block, as the DDS format defines it.
		 */
		struct DDS_PIXELFORMAT
		{
		public:
			// members
			std::uint32_t size;         // 00
			std::uint32_t flags;        // 04
			std::uint32_t fourCC;       // 08
			std::uint32_t RGBBitCount;  // 0C
			std::uint32_t RBitMask;     // 10
			std::uint32_t GBitMask;     // 14
			std::uint32_t BBitMask;     // 18
			std::uint32_t ABitMask;     // 1C
		};
		static_assert(sizeof(DDS_PIXELFORMAT) == 0x20);

		/**
		 * The DXGI format of a DDS pixel format (its FourCC, or its bit count and masks), DXGI_FORMAT_UNKNOWN (0) for one
		 * it doesn't know.
		 */
		[[nodiscard]] inline REX::W32::DXGI_FORMAT GetDXGIFormat(const DDS_PIXELFORMAT& a_format)
		{
			using func_t = decltype(&BSGraphics::GetDXGIFormat);
			static REL::Relocation<func_t> func{ REL::RelocationID(166348, 2277283) };  // VR: tested
			return func(a_format);
		}

		/**
		 * Each mip's size in bytes for a_header (its width, height, mip count and format) into a_sizes, which must
		 * hold mipCount values: GetSurfaceInfo's size, halving width and height down to 1 per mip.
		 */
		inline void GetMipSizes(std::uint32_t* a_sizes, const TextureHeader& a_header)
		{
			using func_t = decltype(&BSGraphics::GetMipSizes);
			static REL::Relocation<func_t> func{ REL::RelocationID(898494, 2277280) };  // VR: tested
			return func(a_sizes, a_header);
		}

		enum class TextureFilterMode
		{
			kNearest = 0x0,
			kBilerp = 0x1,
			kTrilerp = 0x2,
			kAniso = 0x3,
			kCompBilerp = 0x4
		};

		enum class TextureAddressMode
		{
			kClamp_S_Clamp_T = 0x0,
			kClamp_S_Wrap_T = 0x1,
			kWrap_S_Clamp_T = 0x2,
			kWrap_S_Wrap_T = 0x3
		};

		enum class Usage
		{
			kDefault = 0x0,
			kImmutable = 0x1,
			kDynamic = 0x2,
			kStaging = 0x3
		};

		// What becomes of a target's contents when it is bound.
		enum class SetRenderTargetMode
		{
			kClear = 0x0,
			kClearDepth = 0x1,
			kClearStencil = 0x2,
			kNoClear = 0x3,
			kRestore = 0x3,
			kForceCopyRestore = 0x4,
			kInit = 0x5
		};

		enum class MultiSampleLevel
		{
			kNone,
			kTwo,
			kFour,
			kEight
		};

		enum class TAA_STATE
		{
			kDisabled,
			kEnabled
		};

		enum class TextureFileFormat
		{
			kBMP = 0,
			kJPG = 1,
			kTGA = 2,
			kPNG = 3,
			kDDS = 4,
			kPPM = 5,
			kDIB = 6,
			kHDR = 7,
			kPFM = 8,
		};

		struct Buffer
		{
		public:
			// members
			REX::W32::ID3D11Buffer*              buffer;              // 00
			void*                                data;                // 08
			Buffer*                              next;                // 10
			REX::W32::ID3D11ShaderResourceView*  shaderResource;      // 18
			REX::W32::ID3D11UnorderedAccessView* unorderedAccess;     // 20
			BSEventFlag*                         requestEventToWait;  // 28
			std::uint32_t                        maxDataSize;         // 30
			std::uint32_t                        dataSize;            // 34
			std::uint32_t                        refCount;            // 38
			BSTAtomicValue<std::uint32_t>        SRAcquire;           // 3C
			BSTAtomicValue<std::uint32_t>        UAVAcquire;          // 40
			BSTAtomicValue<std::uint32_t>        pendingRequests;     // 44
			std::uint32_t                        dataOffset;          // 48
			bool                                 invalidCpuData;      // 4C
			bool                                 heapAllocated;       // 4D
			volatile bool                        pendingCopy;         // 4E
		};
		static_assert(sizeof(Buffer) == 0x50);

		struct VertexBuffer : public Buffer
		{};
		static_assert(sizeof(VertexBuffer) == 0x50);

		struct IndexBuffer : public Buffer
		{};
		static_assert(sizeof(IndexBuffer) == 0x50);

		/**
		 * A buffer of equal elements that shaders read and write. BSD3DResourceCreator's thread fills it in; until pendingRequests is
		 * 0 its D3D objects aren't there, and who needs them waits for requestEventToWait.
		 */
		struct StructuredBuffer
		{
		public:
			// members
			REX::W32::ID3D11Buffer*              buffer;              // 00
			REX::W32::ID3D11ShaderResourceView*  shaderResource;      // 08
			REX::W32::ID3D11UnorderedAccessView* unorderedAccess;     // 10 - only when it is asked for
			REX::W32::ID3D11Buffer*              readBackBuffer;      // 18 - a copy the CPU can read, only when it is asked for
			REX::W32::ID3D11Query*               query;               // 20 - ends when the copy for the CPU is done
			BSEventFlag*                         requestEventToWait;  // 28
			BSTAtomicValue<std::uint32_t>        pendingRequests;     // 30
			std::uint32_t                        elementCount;        // 34
			std::uint32_t                        refCount;            // 38
			std::uint32_t                        pad3C;               // 3C
		};
		static_assert(sizeof(StructuredBuffer) == 0x40);
		static_assert(offsetof(StructuredBuffer, requestEventToWait) == 0x28);
		static_assert(offsetof(StructuredBuffer, elementCount) == 0x34);

		class ConstantGroup
		{
		public:
			// members
			REX::W32::ID3D11Buffer* buffer{ nullptr };             // 00
			float*                  data{ nullptr };               // 08
			bool                    dataIsCPUWorkBuffer{ false };  // 10
		};
		static_assert(sizeof(ConstantGroup) == 0x18);

		// Which of a shader's three constant groups: set per technique, per material, per geometry.
		enum class ConstantGroupLevel : std::uint32_t
		{
			kTechnique = 0x0,
			kMaterial = 0x1,
			kGeometry = 0x2
		};

		class ComputeShader
		{
		public:
			// members
			std::uint32_t                  id{ 0 };                 // 00
			REX::W32::ID3D11ComputeShader* shader{ nullptr };       // 08
			std::uint32_t                  byteCodeSize{ 0 };       // 10
			BSGraphics::ConstantGroup      constantBuffers[3];      // 18
			std::uint64_t                  shaderDesc{ 0 };         // 60
			std::int8_t                    constantTable[32]{ 0 };  // 68
		};
		static_assert(sizeof(ComputeShader) == 0x88);

		class DomainShader
		{
		public:
			// members
			std::uint32_t                 id{ 0 };                  // 00
			REX::W32::ID3D11DomainShader* shader{ nullptr };        // 08
			std::uint32_t                 byteCodeSize{ 0 };        // 10
			BSGraphics::ConstantGroup     constantBuffers[3]{ 0 };  // 18
			std::uint64_t                 shaderDesc{ 0 };          // 60
			std::int8_t                   constantTable[32]{ 0 };   // 68
		};
		static_assert(sizeof(DomainShader) == 0x88);

		class HullShader
		{
		public:
			// members
			std::uint32_t               id{ 0 };                 // 00
			REX::W32::ID3D11HullShader* shader{ nullptr };       // 08
			std::uint32_t               byteCodeSize{ 0 };       // 10
			BSGraphics::ConstantGroup   constantBuffers[3];      // 18
			std::uint64_t               shaderDesc{ 0 };         // 60
			std::int8_t                 constantTable[32]{ 0 };  // 68
		};
		static_assert(sizeof(HullShader) == 0x88);

		class PixelShader
		{
		public:
			// members
			std::uint32_t                id{ 0 };                 // 00
			REX::W32::ID3D11PixelShader* shader{ nullptr };       // 08
			BSGraphics::ConstantGroup    constantBuffers[3];      // 10
			std::int8_t                  constantTable[32]{ 0 };  // 58
		};
		static_assert(sizeof(PixelShader) == 0x78);

		class VertexShader
		{
		public:
			// members
			std::uint32_t                 id{ 0 };                 // 00
			REX::W32::ID3D11VertexShader* shader{ nullptr };       // 08
			std::uint32_t                 byteCodeSize{ 0 };       // 10
			BSGraphics::ConstantGroup     constantBuffers[3];      // 18
			std::uint64_t                 shaderDesc{ 0 };         // 60
			std::int8_t                   constantTable[32]{ 0 };  // 68
		};
		static_assert(sizeof(VertexShader) == 0x88);

		class CubeMapRenderTarget
		{
		public:
			// members
			REX::W32::ID3D11Texture2D*          texture;    // 00
			REX::W32::ID3D11RenderTargetView*   rtView[6];  // 08
			REX::W32::ID3D11ShaderResourceView* srView;     // 38
		};
		static_assert(sizeof(CubeMapRenderTarget) == 0x40);

		class DepthStencilTarget
		{
		public:
			// members
			REX::W32::ID3D11Texture2D*          texture;                        // 00
			REX::W32::ID3D11DepthStencilView*   dsView[4];                      // 08
			REX::W32::ID3D11DepthStencilView*   dsViewReadOnlyDepth[4];         // 28
			REX::W32::ID3D11DepthStencilView*   dsViewReadOnlyStencil[4];       // 48
			REX::W32::ID3D11DepthStencilView*   dsViewReadOnlyDepthStencil[4];  // 68
			REX::W32::ID3D11ShaderResourceView* srViewDepth;                    // 88
			REX::W32::ID3D11ShaderResourceView* srViewStencil;                  // 90
		};
		static_assert(sizeof(DepthStencilTarget) == 0x98);

		class RenderTarget
		{
		public:
			// members
			REX::W32::ID3D11Texture2D*           texture;      // 00
			REX::W32::ID3D11Texture2D*           copyTexture;  // 08
			REX::W32::ID3D11RenderTargetView*    rtView;       // 10
			REX::W32::ID3D11ShaderResourceView*  srView;       // 18
			REX::W32::ID3D11ShaderResourceView*  copySRView;   // 20
			REX::W32::ID3D11UnorderedAccessView* uaView;       // 28
		};
		static_assert(sizeof(RenderTarget) == 0x30);

		class RendererWindow
		{
		public:
			// Left, right, top and bottom.
			template <class T = std::int32_t>
			[[nodiscard]] NiRect<T> GetWindowRect() const noexcept
			{
				return { static_cast<T>(windowX), static_cast<T>(windowX + windowWidth), static_cast<T>(windowY), static_cast<T>(windowY + windowHeight) };
			}

			// members
			REX::W32::HWND            hwnd;
			std::int32_t              windowX;
			std::int32_t              windowY;
			std::int32_t              windowWidth;
			std::int32_t              windowHeight;
			REX::W32::IDXGISwapChain* swapChain;
			RenderTarget              swapChainRenderTarget;
		};
		static_assert(sizeof(RendererWindow) == 0x50);

		// The window the frame is drawn for.
		[[nodiscard]] inline RendererWindow* GetCurrentRendererWindow()
		{
			static REL::Relocation<RendererWindow**> window{ REL::VariantID(91810, 2704431, 0x60F3CF8) };  // VR: tested
			return *window;
		}

		struct ViewData;

		/**
		 * What the next draw of a Context is to have set. A setter changes a member and marks it in the dirty members; the draw then binds
		 * what is marked. Context::lastDrawCallShadowState has what the last draw used.
		 */
		class alignas(0x10) RendererShadowState
		{
		public:
			// Marks every state as changed, so the next draw sets them all again. It forgets the textures, constant buffers and shaders.
			void Invalidate()
			{
				using func_t = decltype(&BSGraphics::RendererShadowState::Invalidate);
				static REL::Relocation<func_t> func{ REL::VariantID(1244391, 2277078, 0x1DA6170) };  // VR: verified
				return func(this);
			}

			/**
			 * The camera's view data the next draw uses. Flat keeps it inline (6D0); VR keeps a pointer (6F0) to the
			 * two eyes' view data, one after the other (UpdateViewPort, OG 689998 / VR 0x1D8D480, reads it there).
			 */
			[[nodiscard]] ViewData* GetViewData() noexcept
			{
				const auto base = reinterpret_cast<std::uintptr_t>(this);
				return REL::Module::IsVR() ? *reinterpret_cast<ViewData**>(base + 0x6F0) : reinterpret_cast<ViewData*>(base + 0x6D0);
			}

			// members
			std::uint32_t                        dirty;                    // 000 - what the next draw sets again: 1 targets, 2 viewport, 4 depth and stencil, 8 raster, 10 blend, 20 input layout, 40 topology
			std::uint32_t                        dirtyVSTextures;          // 004 - a bit for each slot, as all of these
			std::uint32_t                        dirtyVSSamplers;          // 008
			std::uint32_t                        dirtyDSTextures;          // 00C
			std::uint32_t                        dirtyDSSamplers;          // 010
			std::uint32_t                        dirtyPSTextures;          // 014
			std::uint32_t                        dirtyPSSamplers;          // 018
			std::uint32_t                        dirtyCSTextures;          // 01C
			std::uint32_t                        dirtyCSSamplers;          // 020
			std::uint32_t                        dirtyCSUAVs;              // 024
			bool                                 depthReadOnly;            // 028 - bind the depth target's view that can't be written, so that it can be read as a texture
			bool                                 stencilReadOnly;          // 029
			bool                                 useInputLayout;           // 02A - false draws without one
			std::int32_t                         renderTargets[8];         // 02C - indices of RendererData's; -1 for none
			std::int32_t                         depthStencilTarget;       // 04C
			std::uint32_t                        depthStencilTargetSlice;  // 050
			std::int32_t                         cubeMapRenderTarget;      // 054
			std::uint32_t                        cubeMapRenderTargetView;  // 058
			SetRenderTargetMode                  renderTargetModes[8];     // 05C - each is done once, as the targets are bound
			SetRenderTargetMode                  depthStencilTargetMode;   // 07C
			SetRenderTargetMode                  cubeMapRenderTargetMode;  // 080
			std::int32_t                         unk084[3];                // 084 - -1 when made
			REX::W32::D3D11_VIEWPORT             viewport;                 // 090
			std::uint32_t                        depthMode;                // 0A8 - this and the next: which state of the renderer's table
			std::uint32_t                        stencilMode;              // 0AC
			std::uint32_t                        unk0B0;                   // 0B0 - another table of depth states when it isn't 0
			std::uint32_t                        stencilRef;               // 0B4
			std::uint32_t                        rasterFillMode;           // 0B8
			std::uint32_t                        rasterCullMode;           // 0BC
			std::uint32_t                        rasterDepthBiasMode;      // 0C0
			std::uint32_t                        rasterScissorMode;        // 0C4
			std::uint32_t                        blendMode;                // 0C8
			std::uint32_t                        blendAlphaToCoverage;     // 0CC
			std::uint32_t                        blendWriteMode;           // 0D0 - which color channels are written
			bool                                 alphaTestEnabled;         // 0D4
			float                                alphaTestRef;             // 0D8
			TextureAddressMode                   vsAddressModes[16];       // 0DC
			TextureFilterMode                    vsFilterModes[16];        // 11C
			REX::W32::ID3D11ShaderResourceView*  vsTextures[16];           // 160
			std::uint32_t                        vsSamplerVariants[16];    // 1E0
			TextureAddressMode                   dsAddressModes[16];       // 220
			TextureFilterMode                    dsFilterModes[16];        // 260
			REX::W32::ID3D11ShaderResourceView*  dsTextures[16];           // 2A0
			std::uint32_t                        dsSamplerVariants[16];    // 320
			TextureAddressMode                   psAddressModes[16];       // 360
			TextureFilterMode                    psFilterModes[16];        // 3A0
			REX::W32::ID3D11ShaderResourceView*  psTextures[16];           // 3E0
			std::uint32_t                        psSamplerVariants[16];    // 460
			TextureAddressMode                   csAddressModes[16];       // 4A0
			TextureFilterMode                    csFilterModes[16];        // 4E0
			REX::W32::ID3D11ShaderResourceView*  csTextures[16];           // 520
			std::uint32_t                        csSamplerVariants[16];    // 5A0
			REX::W32::ID3D11UnorderedAccessView* csUAVs[8];                // 5E0
			REX::W32::ID3D11Buffer*              vsConstantBuffers[3];     // 620 - what is bound for each ConstantGroupLevel
			REX::W32::ID3D11Buffer*              psConstantBuffers[3];     // 638
			REX::W32::ID3D11Buffer*              unk650[2][3];             // 650 - the same for the hull and domain shader; which is first isn't known
			std::uint64_t                        vertexDesc;               // 680
			VertexShader*                        vertexShader;             // 688
			DomainShader*                        domainShader;             // 690
			HullShader*                          hullShader;               // 698
			PixelShader*                         pixelShader;              // 6A0
			REX::W32::D3D11_PRIMITIVE_TOPOLOGY   topology;                 // 6A8
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			NiPoint3A          posAdjust[2];           // VR 6B0 - what is taken off a place in the world before it is drawn, for each eye
			NiPoint3A          previousPosAdjust[2];   // VR 6D0 - the last frame's
			BSTArray<ViewData> viewData;               // VR 6F0 - one for each eye
			float              clearColor[4];          // VR 708
			float              previousClearColor[4];  // VR 718
			std::uint8_t       stencilClearValue;      // VR 728
			std::uint8_t       unk729;                 // VR 729 - the value a constant of FO4VR's was filled with last
			bool               unk72A;                 // VR 72A - that constant has to be filled again
#else
			NiPoint3A    posAdjust;              // 6B0 - what is taken off a place in the world before it is drawn
			NiPoint3A    previousPosAdjust;      // 6C0 - the last frame's
			std::byte    viewData[0x210];        // 6D0 - a ViewData: GetViewData()
			float        clearColor[4];          // 8E0
			float        previousClearColor[4];  // 8F0
			std::uint8_t stencilClearValue;      // 900
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(RendererShadowState) == 0x730);
#else
		static_assert(sizeof(RendererShadowState) == 0x910);
#endif

		class RendererData
		{
		public:
			[[nodiscard]] static RendererData* GetSingleton()
			{
				static REL::Relocation<RendererData**> singleton{ REL::RelocationID(1235449, 2704429) };  // VR: tested
				return *singleton;
			}

			// members
			// not a valid pointer on 1.11.240 (0x1B70): take GetCurrentContext()->shadowState there
			RendererShadowState*           shadowState;              // 0000
			BSD3DResourceCreator*          resourceCreator;          // 0008
			std::uint32_t                  adapter;                  // 0010
			DXGI_RATIONAL                  desiredRefreshRate;       // 0014
			DXGI_RATIONAL                  actualRefreshRate;        // 001C
			DXGI_MODE_SCALING              scaleMode;                // 0024
			DXGI_MODE_SCANLINE_ORDER       scanlineMode;             // 0028
			std::int32_t                   fullScreen;               // 002C
			bool                           appFullScreen;            // 0030
			bool                           borderlessWindow;         // 0031
			bool                           vsync;                    // 0032
			bool                           initialized;              // 0033
			bool                           requestWindowSizeChange;  // 0034
			std::uint32_t                  newWidth;                 // 0038
			std::uint32_t                  newHeight;                // 003C
			std::uint32_t                  presentInterval;          // 0040
			REX::W32::ID3D11Device*        device;                   // 0048
			REX::W32::ID3D11DeviceContext* context;                  // 0050
			RendererWindow                 renderWindow[32];         // 0058
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			// FO4VR has 145 render targets and 18 depth stencil targets, so the depth array
			// starts at 2588 (read from Fallout4VR.exe: the target arrays at 0x1DA29E0, the
			// depth texture accessors 0x1D99880 and 0x1D99EF0). The members after the depth
			// array are the same, 0xB38 further on: the constructor 0x1DA29E0 makes the lock.
			RenderTarget       renderTargets[145];       // 0A58
			DepthStencilTarget depthStencilTargets[18];  // 2588
#else
			RenderTarget       renderTargets[101];       // 0A58
			DepthStencilTarget depthStencilTargets[13];  // 1D48
#endif
			CubeMapRenderTarget cubeMapRenderTargets[2];  // 2500, VR 3038
			BSCriticalSection   rendererLock;             // 2580, VR 30B8
			const char*         className;                // 25A8, VR 30E0
			void*               instance;                 // 25B0, VR 30E8
			bool                nvapiEnabled;             // 25B8, VR 30F0
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(offsetof(RendererData, renderTargets) == 0xA58);
		static_assert(offsetof(RendererData, depthStencilTargets) == 0x2588);
		static_assert(offsetof(RendererData, rendererLock) == 0x30B8);
		static_assert(offsetof(RendererData, className) == 0x30E0);
		static_assert(offsetof(RendererData, instance) == 0x30E8);
#else
		static_assert(sizeof(RendererData) == 0x25C0);
#endif

		struct RenderTargetProperties;
		struct DepthStencilTargetProperties;
		struct CubeMapRenderTargetProperties;

		struct TriShape;
		struct DynamicTriShape;
		struct DynamicLineShape;
		struct LineShape;
		struct RendererInitOSData;
		struct ApplicationWindowProperties;
		struct RendererInitReturn;
		class DynamicTriShapeDrawData;
		struct TriShapeDataAccess;

		class Renderer
		{
		public:
			using ResetRenderTargets_t = void (*)();

			/**
			 * The renderer's one-time start-up from the engine's start (window, device, swap chain, state objects). It has
			 * run before a plugin's first frame; a second call would build them again.
			 */
			void Init(RendererInitOSData& a_osData, ApplicationWindowProperties& a_windowProperties, RendererInitReturn& a_return)
			{
				using func_t = decltype(&Renderer::Init);
				static REL::Relocation<func_t> func{ REL::VariantID(564405, 2276814, 0x1D8C140) };  // VR: checked
				return func(this, a_osData, a_windowProperties, a_return);
			}

			void IncRef(Buffer* a_vertexBuffer)
			{
				using func_t = void (BSGraphics::Renderer::*)(Buffer*);
				static REL::Relocation<func_t> func{ REL::RelocationID(1337764, 2276869) };
				return func(this, a_vertexBuffer);
			}
			void DecRef(Buffer* a_vertexBuffer)
			{
				using func_t = void (BSGraphics::Renderer::*)(Buffer*);
				static REL::Relocation<func_t> func{ REL::RelocationID(194808, 2276870) };
				return func(this, a_vertexBuffer);
			}

			/**
			 * Renderer data for a shape from a vertex buffer and 16-bit indices: a new index buffer of a_indexCount
			 * indices, a reference on a_vertexBuffer, and a reference count of 1.
			 */
			[[nodiscard]] TriShape* CreateTriShape(VertexBuffer* a_vertexBuffer, std::uint64_t a_vertexDesc, const std::uint16_t* a_indices, std::uint32_t a_indexCount)
			{
				using func_t = TriShape* (Renderer::*)(VertexBuffer*, std::uint64_t, const std::uint16_t*, std::uint32_t);
				static REL::Relocation<func_t> func{ REL::VariantID(431090, 2276844, 0x1D8E620) };  // VR: tested
				return func(this, a_vertexBuffer, a_vertexDesc, a_indices, a_indexCount);
			}

			/**
			 * Renderer data for a shape from vertex data and an index buffer: a new vertex buffer (its stride from
			 * a_vertexDesc; a_vertexDataSize goes to the buffer's maker), a reference on a_indexBuffer, a count of 1.
			 */
			[[nodiscard]] TriShape* CreateTriShape(std::uint32_t& a_vertexDataSize, const void* a_vertices, std::uint64_t a_vertexDesc, IndexBuffer* a_indexBuffer)
			{
				using func_t = TriShape* (Renderer::*)(std::uint32_t&, const void*, std::uint64_t, IndexBuffer*);
				static REL::Relocation<func_t> func{ REL::RelocationID(351724, 2276843) };  // VR: tested
				return func(this, a_vertexDataSize, a_vertices, a_vertexDesc, a_indexBuffer);
			}

			/**
			 * The CPU copy of a shape's vertices and indices (a_triShape's vertex and index buffers): the buffers' own
			 * copies when they keep them, else copies through a buffer it makes. Give it back with ReleaseTriShapeDataAccess.
			 */
			[[nodiscard]] TriShapeDataAccess* GetDynamicTriShapeStaticDataAccess(TriShape* a_triShape, bool a_unk)
			{
				using func_t = decltype(&Renderer::GetDynamicTriShapeStaticDataAccess);
				static REL::Relocation<func_t> func{ REL::RelocationID(1455837, 2276892) };  // VR: tested
				return func(this, a_triShape, a_unk);
			}

			/**
			 * The same as GetDynamicTriShapeStaticDataAccess for an index buffer alone: only indexData is set. The game's
			 * function doesn't read the renderer it is called on.
			 */
			[[nodiscard]] TriShapeDataAccess* GetTriShapeDataAccess(IndexBuffer* a_indexBuffer, bool a_unk)
			{
				using func_t = decltype(&Renderer::GetTriShapeDataAccess);
				static REL::Relocation<func_t> func{ REL::RelocationID(751226, 2276893) };  // VR: verified
				return func(this, a_indexBuffer, a_unk);
			}

			/**
			 * Gives a_triShape a_vertexBuffer, with a reference of its own, and releases the one it had.
			 */
			void SetVertexBuffer(TriShape* a_triShape, VertexBuffer* a_vertexBuffer)
			{
				using func_t = decltype(&Renderer::SetVertexBuffer);
				static REL::Relocation<func_t> func{ REL::RelocationID(652469, 2277261) };  // VR: tested
				return func(this, a_triShape, a_vertexBuffer);
			}

			/**
			 * Renderer data of a dynamic shape from a_vertexData (a_vertexDataSize bytes, layout a_vertexDesc) and
			 * 16-bit indices. For the render thread.
			 */
			[[nodiscard]] DynamicTriShape* CreateDynamicTriShape(void* a_vertexData, std::uint32_t a_vertexDataSize, std::uint64_t a_vertexDesc, std::uint32_t a_vertexCount, std::uint16_t* a_indices, std::uint32_t a_indexCount)
			{
				using func_t = decltype(&Renderer::CreateDynamicTriShape);
				static REL::Relocation<func_t> func{ REL::RelocationID(946526, 2276852) };  // VR: tested
				return func(this, a_vertexData, a_vertexDataSize, a_vertexDesc, a_vertexCount, a_indices, a_indexCount);
			}

			/**
			 * Renderer data of a line shape, laid out as TriShape from a pool of its own: a new vertex buffer of
			 * a_vertexDataSize bytes from a_vertexData, an index buffer of a_numIndices indices, a count of 1.
			 * a_numVertices isn't read.
			 */
			[[nodiscard]] LineShape* CreateLineShape(void* a_vertexData, std::uint32_t a_vertexDataSize, std::uint64_t a_vertexDesc, std::uint32_t a_numVertices, std::uint16_t* a_indices, std::uint32_t a_numIndices)
			{
				using func_t = decltype(&Renderer::CreateLineShape);
				static REL::Relocation<func_t> func{ REL::RelocationID(1368286, 2276860) };  // VR: tested
				return func(this, a_vertexData, a_vertexDataSize, a_vertexDesc, a_numVertices, a_indices, a_numIndices);
			}

			/**
			 * Renderer data of a dynamic line shape: a vertex buffer from a_vertexData (a_vertexDataSize bytes, layout
			 * a_vertexDesc), a_numIndices 16-bit indices, and room for a_numVertices dynamic vertices a frame. For the render thread.
			 */
			[[nodiscard]] DynamicLineShape* CreateDynamicLineShape(void* a_vertexData, std::uint32_t a_vertexDataSize, std::uint64_t a_vertexDesc, std::uint32_t a_numVertices, std::uint16_t* a_indices, std::uint32_t a_numIndices)
			{
				using func_t = decltype(&Renderer::CreateDynamicLineShape);
				static REL::Relocation<func_t> func{ REL::RelocationID(809190, 2276863) };  // VR: tested
				return func(this, a_vertexData, a_vertexDataSize, a_vertexDesc, a_numVertices, a_indices, a_numIndices);
			}

			/**
			 * Draws a_numVertices particle vertices from a_vertices (0x30 bytes each, four a quad) through the shared dynamic
			 * vertex ring as quads. It reads the current vertex shader for its input layout: SetShaders first. For the render thread.
			 */
			void DrawParticleShaderTriShape(const void* a_vertices, std::uint32_t a_numVertices)
			{
				using func_t = decltype(&Renderer::DrawParticleShaderTriShape);
				static REL::Relocation<func_t> func{ REL::VariantID(611952, 2276858, 0x1D8F4B0) };  // VR: tested
				return func(this, a_vertices, a_numVertices);
			}

			void ReleaseTriShapeDataAccess(TriShapeDataAccess* a_access)
			{
				using func_t = decltype(&Renderer::ReleaseTriShapeDataAccess);
				static REL::Relocation<func_t> func{ REL::RelocationID(471004, 2276895) };  // VR: tested
				return func(this, a_access);
			}

			/**
			 * Binds a shape's vertex and index buffers on the calling thread's render context and draws a_numTriangles
			 * triangles from index a_startIndex; 0 triangles only binds. Call it while a pass draws, on the thread that draws.
			 */
			void DrawTriShape(TriShape* a_shape, std::uint32_t a_startIndex, std::uint32_t a_numTriangles)
			{
				using func_t = decltype(&Renderer::DrawTriShape);
				static REL::Relocation<func_t> func{ REL::VariantID(763320, 2276846, 0x1D8E7C0) };  // VR: tested
				return func(this, a_shape, a_startIndex, a_numTriangles);
			}

			/**
			 * Maps a dynamic shape's vertices for writing: a_geometry's own buffer at this frame's slice when given (a_shape and
			 * a_size unread), else a_size bytes (0: a_shape's own size) of the shared dynamic ring. Fills a_drawData (buffer, offset) for
			 * DrawDynamicTriShape and returns where to write. For the render thread; UnmapDynamicTriShapeDynamicData after.
			 */
			[[nodiscard]] void* MapDynamicTriShapeDynamicData(BSDynamicTriShape* a_geometry, DynamicTriShape* a_shape, DynamicTriShapeDrawData& a_drawData, std::uint32_t a_size)
			{
				using func_t = decltype(&Renderer::MapDynamicTriShapeDynamicData);
				static REL::Relocation<func_t> func{ REL::VariantID(732935, 2276855, 0x1D8F220) };  // VR: tested
				return func(this, a_geometry, a_shape, a_drawData, a_size);
			}

			/**
			 * Unmaps the vertex buffer MapDynamicTriShapeDynamicData mapped into a_drawData. For the render thread.
			 */
			void UnmapDynamicTriShapeDynamicData(DynamicTriShape* a_shape, DynamicTriShapeDrawData& a_drawData)
			{
				using func_t = decltype(&Renderer::UnmapDynamicTriShapeDynamicData);
				static REL::Relocation<func_t> func{ REL::VariantID(719235, 2276856, 0x1D8F310) };  // VR: tested
				return func(this, a_shape, a_drawData);
			}

			/**
			 * Binds a dynamic shape's vertex data from a_drawData and its index buffer (a_indexBuffer, or the shape's own
			 * when null) and draws a_numTriangles triangles from index a_startIndex (VR: two instances, one an eye). Call
			 * it while a pass draws, on the thread that draws.
			 */
			void DrawDynamicTriShape(DynamicTriShape* a_shape, DynamicTriShapeDrawData& a_drawData, std::uint32_t a_startIndex, std::uint32_t a_numTriangles, IndexBuffer* a_indexBuffer = nullptr)
			{
				using func_t = decltype(&Renderer::DrawDynamicTriShape);
				static REL::Relocation<func_t> func{ REL::VariantID(891634, 2276857, 0x1D8F330) };  // VR: tested
				return func(this, a_shape, a_drawData, a_startIndex, a_numTriangles, a_indexBuffer);
			}

			/**
			 * Maps this frame's part of a dynamic line shape's vertex buffer for writing (a_size bytes; 0 for the shape's
			 * own size) and returns where to write. For the render thread; UnmapDynamicLineShapeDynamicData after.
			 */
			[[nodiscard]] void* MapDynamicLineShapeDynamicData(DynamicLineShape* a_shape, std::uint32_t a_size)
			{
				using func_t = decltype(&Renderer::MapDynamicLineShapeDynamicData);
				static REL::Relocation<func_t> func{ REL::VariantID(356376, 2276864, 0x1D8FBA0) };  // VR: tested
				return func(this, a_shape, a_size);
			}

			/**
			 * Unmaps the vertex buffer MapDynamicLineShapeDynamicData mapped. For the render thread.
			 */
			void UnmapDynamicLineShapeDynamicData(DynamicLineShape* a_shape)
			{
				using func_t = decltype(&Renderer::UnmapDynamicLineShapeDynamicData);
				static REL::Relocation<func_t> func{ REL::VariantID(529380, 2276865, 0x1D8FBD0) };  // VR: tested
				return func(this, a_shape);
			}

			/**
			 * Binds a dynamic line shape's buffers and draws a_numLines lines from index a_startIndex (VR: two instances).
			 * Call it while a pass draws, on the thread that draws.
			 */
			void DrawDynamicLineShape(DynamicLineShape* a_shape, std::uint32_t a_startIndex, std::uint32_t a_numLines)
			{
				using func_t = decltype(&Renderer::DrawDynamicLineShape);
				static REL::Relocation<func_t> func{ REL::VariantID(1140761, 2276866, 0x1D8FC00) };  // VR: tested
				return func(this, a_shape, a_startIndex, a_numLines);
			}

			// Enters rendererLock, which the thread that draws holds while it does.
			void Lock()
			{
				using func_t = decltype(&BSGraphics::Renderer::Lock);
				static REL::Relocation<func_t> func{ REL::RelocationID(1087134, 2276828) };  // VR: verified
				return func(this);
			}

			void Unlock()
			{
				using func_t = decltype(&BSGraphics::Renderer::Unlock);
				static REL::Relocation<func_t> func{ REL::RelocationID(382332, 2276829) };  // VR: verified
				return func(this);
			}

			// The rest is for the thread that draws, and works on the targets bound there.

			// Starts a frame in the window, which becomes GetCurrentRendererWindow. Window 0 for one without a swap chain.
			void Begin(std::uint32_t a_windowID)
			{
				using func_t = decltype(&BSGraphics::Renderer::Begin);
				static REL::Relocation<func_t> func{ REL::VariantID(288964, 2276833, 0x1D8D860) };  // VR: tested
				return func(this, a_windowID);
			}

			/**
			 * Takes a reference to a shape's renderer data. this isn't read.
			 */
			void IncRef(TriShape* a_shape)
			{
				using func_t = void (BSGraphics::Renderer::*)(TriShape*);
				static REL::Relocation<func_t> func{ REL::RelocationID(601225, 2276850) };  // VR: verified
				return func(this, a_shape);
			}

			/**
			 * Gives a reference back; the last one frees a_shape and its buffers.
			 */
			void DecRef(TriShape* a_shape)
			{
				using func_t = void (BSGraphics::Renderer::*)(TriShape*);
				static REL::Relocation<func_t> func{ REL::RelocationID(1039714, 2276851) };  // VR: verified
				return func(this, a_shape);
			}

			/**
			 * Copies a_count elements of a_stride bytes into a_buffer, after waiting for its pending requests; 0 for a_count takes the
			 * buffer's own.
			 */
			void UpdateStructuredBuffer(StructuredBuffer* a_buffer, const void* a_data, std::uint32_t a_stride, std::uint32_t a_count)
			{
				using func_t = decltype(&BSGraphics::Renderer::UpdateStructuredBuffer);
				static REL::Relocation<func_t> func{ REL::RelocationID(402301, 2276904) };  // VR: checked
				return func(this, a_buffer, a_data, a_stride, a_count);
			}

			/**
			 * Puts back the clear colour the last SetClearColor replaced.
			 */
			void RestorePreviousClearColor()
			{
				using func_t = decltype(&BSGraphics::Renderer::RestorePreviousClearColor);
				static REL::Relocation<func_t> func{ REL::RelocationID(593605, 2276837) };  // VR: tested
				return func(this);
			}

			/**
			 * Makes a vertex shader from compiled byte code; null for none. a_constantCounts has the registers of the three
			 * constant groups, a_constantTable the places of the 32 constants.
			 */
			[[nodiscard]] VertexShader* CreateVertexShaderFromBuffer(const void* a_byteCode, std::size_t a_size, std::uint32_t a_id, std::uint64_t a_shaderDesc, const std::uint8_t* a_constantCounts, const std::int8_t* a_constantTable)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateVertexShaderFromBuffer);
				static REL::Relocation<func_t> func{ REL::RelocationID(1385342, 2276944) };  // VR: tested
				return func(this, a_byteCode, a_size, a_id, a_shaderDesc, a_constantCounts, a_constantTable);
			}

			/**
			 * The same as CreateVertexShaderFromBuffer for a pixel shader.
			 */
			[[nodiscard]] PixelShader* CreatePixelShaderFromBuffer(const void* a_byteCode, std::size_t a_size, std::uint32_t a_id, const std::uint8_t* a_constantCounts, const std::int8_t* a_constantTable)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreatePixelShaderFromBuffer);
				static REL::Relocation<func_t> func{ REL::RelocationID(798751, 2276950) };  // VR: tested
				return func(this, a_byteCode, a_size, a_id, a_constantCounts, a_constantTable);
			}

			// Ends the frame and presents it. FO4VR also hands it to the headset, always with a_submit; the flat game has no use for
			// a_submit. With skipNextPresent set it presents nothing and only clears that.
			void End(bool a_submit = false)
			{
				using func_t = decltype(&BSGraphics::Renderer::End);
				static REL::Relocation<func_t> func{ REL::VariantID(700869, 2276834, 0x1D8DAB0) };  // VR: checked
				return func(this, a_submit);
			}

			// Binds what was set since the last draw.
			void Flush()
			{
				using func_t = decltype(&BSGraphics::Renderer::Flush);
				static REL::Relocation<func_t> func{ REL::RelocationID(952687, 2276835) };  // VR: checked
				return func(this);
			}

			void SetClearColor(float a_red, float a_green, float a_blue, float a_alpha)
			{
				using func_t = decltype(&BSGraphics::Renderer::SetClearColor);
				static REL::Relocation<func_t> func{ REL::RelocationID(1391151, 2276836) };  // VR: tested
				return func(this, a_red, a_green, a_blue, a_alpha);
			}

			// Fills the first render target with the clear color.
			void ClearColor()
			{
				using func_t = decltype(&BSGraphics::Renderer::ClearColor);
				static REL::Relocation<func_t> func{ REL::RelocationID(673185, 2276839) };  // VR: tested
				return func(this);
			}

			// The stencil value of ClearDepthStencil.
			void SetClearStencil(std::uint8_t a_value)
			{
				using func_t = decltype(&BSGraphics::Renderer::SetClearStencil);
				static REL::Relocation<func_t> func{ REL::VariantID(500036, 2276838, 0x1D8DD60) };  // VR: tested
				return func(this, a_value);
			}

			// Clears the current depth stencil target (SetCurrentDepthStencilTarget's, bound to D3D11 or not), the depth to 1:
			// a_flags is D3D11_CLEAR_DEPTH (1), D3D11_CLEAR_STENCIL (2) or both.
			void ClearDepthStencil(std::uint32_t a_flags)
			{
				using func_t = decltype(&BSGraphics::Renderer::ClearDepthStencil);
				static REL::Relocation<func_t> func{ REL::VariantID(1191155, 2276840, 0x1D8DE10) };  // VR: tested
				return func(this, a_flags);
			}

			// Takes every shader, texture and buffer off the pipeline.
			void ResetState()
			{
				using func_t = decltype(&BSGraphics::Renderer::ResetState);
				static REL::Relocation<func_t> func{ REL::RelocationID(405603, 2276966) };  // VR: tested
				return func(this);
			}

			void ResetZPrePass()
			{
				using func_t = decltype(&BSGraphics::Renderer::ResetZPrePass);
				static REL::Relocation<func_t> func{ REL::RelocationID(1359409, 2276968) };  // VR: tested
				return func(this);
			}

			// The game's renderer, a static object; RendererData::GetSingleton() is its data member.
			[[nodiscard]] static Renderer* GetSingleton()
			{
				static REL::Relocation<Renderer*> singleton{ REL::RelocationID(1378294, 2704525) };  // VR: tested
				return singleton.get();
			}

			// A vertex buffer with a reference count of 1, filled with a_size bytes of a_data.
			VertexBuffer* CreateVertexBuffer(std::uint32_t& a_size, void* a_data, std::uint32_t a_stride, std::uint64_t a_vertexDesc)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateVertexBuffer);
				static REL::Relocation<func_t> func{ REL::RelocationID(1379034, 2276868) };  // VR: tested
				return func(this, a_size, a_data, a_stride, a_vertexDesc);
			}

			// An index buffer of a_count 16-bit indices, with a reference count of 1. DecRef releases it.
			IndexBuffer* CreateIndexBuffer(std::uint32_t a_count, std::uint16_t* a_indices)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateIndexBuffer);
				static REL::Relocation<func_t> func{ REL::RelocationID(1071944, 2276871) };  // VR: tested
				return func(this, a_count, a_indices);
			}

			/**
			 * Makes a render target in a free slot of RendererData::renderTargets and returns the slot's index. The game's
			 * callers pass -1 as a_target: flat doesn't read it, VR only compares it with 4 (its UAV bind flags).
			 */
			std::uint32_t CreateRenderTarget(std::int32_t a_target, const wchar_t* a_name, RenderTargetProperties& a_properties)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateRenderTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(425575, 2276996) };  // VR: tested
				return func(this, a_target, a_name, a_properties);
			}

			// Makes a depth-stencil target in a free slot and returns its index, as CreateRenderTarget.
			std::uint32_t CreateDepthStencilTarget(std::int32_t a_target, const wchar_t* a_name, DepthStencilTargetProperties& a_properties)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateDepthStencilTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(1355019, 2276997) };  // VR: tested
				return func(this, a_target, a_name, a_properties);
			}

			// Makes a cube map target in a free slot and returns its index, as CreateRenderTarget.
			std::uint32_t CreateCubeMapRenderTarget(std::int32_t a_target, const wchar_t* a_name, CubeMapRenderTargetProperties& a_properties)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateCubeMapRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1313877, 2276998, 0x1D99C00) };  // VR: tested
				return func(this, a_target, a_name, a_properties);
			}

			void DestroyRenderTarget(std::uint32_t a_target)
			{
				using func_t = decltype(&BSGraphics::Renderer::DestroyRenderTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(940922, 2276999) };  // VR: tested
				return func(this, a_target);
			}

			void DestroyDepthStencilTarget(std::uint32_t a_target)
			{
				using func_t = decltype(&BSGraphics::Renderer::DestroyDepthStencilTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(927136, 2277000) };  // VR: tested
				return func(this, a_target);
			}

			void DestroyCubeMapRenderTarget(std::uint32_t a_target)
			{
				using func_t = decltype(&BSGraphics::Renderer::DestroyCubeMapRenderTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(913441, 2277001) };  // VR: tested
				return func(this, a_target);
			}

			/**
			 * The size of a_texture's top level. The game's function doesn't read the renderer it is called on.
			 */
			void GetTextureDimensions(Texture* a_texture, std::uint32_t& a_width, std::uint32_t& a_height)
			{
				using func_t = decltype(&BSGraphics::Renderer::GetTextureDimensions);
				static REL::Relocation<func_t> func{ REL::RelocationID(289187, 2276926) };  // VR: verified
				return func(this, a_texture, a_width, a_height);
			}

			/**
			 * Whether a_texture's renderer texture is viewed as a cube map (its view dimension is TEXTURECUBE); false
			 * for null or a texture without one.
			 */
			[[nodiscard]] bool IsTextureCubeMap(NiTexture* a_texture)
			{
				using func_t = decltype(&BSGraphics::Renderer::IsTextureCubeMap);
				static REL::Relocation<func_t> func{ REL::VariantID(514116, 2276931, 0x1D92050) };  // VR: tested
				return func(this, a_texture);
			}

			// The DXGI_FORMAT of the texture's resource, 0 without a shader resource view.
			std::uint32_t GetTextureFormat(Texture* a_texture)
			{
				using func_t = decltype(&BSGraphics::Renderer::GetTextureFormat);
				static REL::Relocation<func_t> func{ REL::RelocationID(9074, 2276929) };  // VR: tested
				return func(this, a_texture);
			}

			/**
			 * Writes a_state's viewport and marks it changed: a_width x a_height, or with a width of 0 the size of the current
			 * target. That size is scaled by dynamic resolution unless a_ignoreDynamicResolution is true.
			 */
			void UpdateViewPort(RendererShadowState& a_state, std::uint32_t a_width, std::uint32_t a_height, bool a_ignoreDynamicResolution)
			{
				using func_t = decltype(&BSGraphics::Renderer::UpdateViewPort);
				static REL::Relocation<func_t> func{ REL::VariantID(689998, 2276826, 0x1D8D480) };  // VR: tested
				return func(this, a_state, a_width, a_height, a_ignoreDynamicResolution);
			}

			/**
			 * A new texture of a_width x a_height from a_data, with a_usage and a_format; a_sRGB picks the sRGB variant.
			 */
			[[nodiscard]] Texture* CreateTextureFromBuffer(std::uint32_t a_width, std::uint32_t a_height, char* a_data, bool a_sRGB, bool a_uav, Usage a_usage, Format a_format, bool a_mipMaps)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateTextureFromBuffer);
				static REL::Relocation<func_t> func{ REL::RelocationID(1249629, 2276917) };  // VR: tested
				return func(this, a_width, a_height, a_data, a_sRGB, a_uav, a_usage, a_format, a_mipMaps);
			}

			/**
			 * A new texture read from a_stream (a DDS file). a_unk2 is unused; the other two go to the loader.
			 */
			[[nodiscard]] Texture* CreateTextureFromStream(BSResourceNiBinaryStream* a_stream, bool a_unk2, bool a_forceSRGB, bool a_allowDegrade)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateTextureFromStream);
				static REL::Relocation<func_t> func{ REL::RelocationID(39969, 2276913) };  // VR: tested
				return func(this, a_stream, a_unk2, a_forceSRGB, a_allowDegrade);
			}

			/**
			 * A new empty texture array of a_count textures of a_header's size, format and mip count.
			 */
			[[nodiscard]] Texture* CreateTextureArrayEmpty(TextureHeader& a_header, std::uint32_t a_count)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateTextureArrayEmpty);
				static REL::Relocation<func_t> func{ REL::RelocationID(1308995, 2276936) };  // VR: tested
				return func(this, a_header, a_count);
			}

			/**
			 * Copies a_texture's mips into slice a_index of a_array (all six faces of a cube array), under the renderer's
			 * lock.
			 */
			void AddTextureToArray(Texture* a_texture, Texture* a_array, std::uint32_t a_index)
			{
				using func_t = decltype(&BSGraphics::Renderer::AddTextureToArray);
				static REL::Relocation<func_t> func{ REL::RelocationID(1122439, 2276938) };  // VR: tested
				return func(this, a_texture, a_array, a_index);
			}

			/**
			 * Maps subresource 0 of a_texture on the current context's D3D11 context; true when Map succeeded.
			 * UnmapTexture gives it back.
			 */
			bool MapTexture(Texture* a_texture, REX::W32::D3D11_MAP a_map, REX::W32::D3D11_MAPPED_SUBRESOURCE& a_access)
			{
				using func_t = decltype(&BSGraphics::Renderer::MapTexture);
				static REL::Relocation<func_t> func{ REL::RelocationID(1366848, 2276920) };  // VR: tested
				return func(this, a_texture, a_map, a_access);
			}

			void UnmapTexture(Texture* a_texture)
			{
				using func_t = decltype(&BSGraphics::Renderer::UnmapTexture);
				static REL::Relocation<func_t> func{ REL::RelocationID(835184, 2276921) };  // VR: checked
				return func(this, a_texture);
			}

			/**
			 * Sets the vertex, hull, domain and pixel shaders on the current context's D3D11 context at once (null unbinds
			 * one), and records them in the context's shadow state.
			 */
			void SetShaders(VertexShader* a_vertexShader, HullShader* a_hullShader, DomainShader* a_domainShader, PixelShader* a_pixelShader)
			{
				using func_t = decltype(&BSGraphics::Renderer::SetShaders);
				static REL::Relocation<func_t> func{ REL::VariantID(894905, 2276942, 0x1D92C00) };  // VR: tested
				return func(this, a_vertexShader, a_hullShader, a_domainShader, a_pixelShader);
			}

			/**
			 * Whether a_texture may drop mips: degradable (flags3 bit 0), texture degrading on, at least 512 wide or high,
			 * more than one mip, and not a cube map.
			 */
			[[nodiscard]] bool CanTextureDegrade(Texture* a_texture)
			{
				using func_t = decltype(&BSGraphics::Renderer::CanTextureDegrade);
				static REL::Relocation<func_t> func{ REL::RelocationID(674041, 2277274) };  // VR: tested
				return func(this, a_texture);
			}

			/**
			 * Has the resource creator drop a degradable a_texture to mip a_mipLevel when it targets a lower one; returns
			 * a_texture. a_unused isn't read on any runtime.
			 */
			Texture* TextureDegrade(Texture* a_texture, std::uint32_t a_mipLevel, bool a_unused)
			{
				using func_t = decltype(&BSGraphics::Renderer::TextureDegrade);
				static REL::Relocation<func_t> func{ REL::RelocationID(34422, 2277278) };  // VR: tested
				return func(this, a_texture, a_mipLevel, a_unused);
			}

			/**
			 * Sets the texture load level of the calling thread (a thread-local value the texture loaders read).
			 */
			void SetTextureLoadLevel(std::uint32_t a_level)
			{
				using func_t = decltype(&BSGraphics::Renderer::SetTextureLoadLevel);
				static REL::Relocation<func_t> func{ REL::RelocationID(79052, 2277268) };  // VR: tested
				return func(this, a_level);
			}

			/**
			 * The texture streamer's texture from a_desc's header, with its stream data when the texture streams (Texture
			 * flags3 bit 0). a_unused isn't read on VR.
			 */
			[[nodiscard]] Texture* CreateStreamingTexture(BSTextureStreamer::NativeDesc<TextureHeader>& a_desc, bool a_unused, bool a_forceSRGB, BSTextureStreamer::ChunkReadDesc& a_readDesc, bool a_allowDegrade)
			{
				using func_t = decltype(&Renderer::CreateStreamingTexture);
				static REL::Relocation<func_t> func{ REL::RelocationID(917602, 2276914) };  // VR: checked
				return func(this, a_desc, a_unused, a_forceSRGB, a_readDesc, a_allowDegrade);
			}

			/**
			 * Fills a_readDesc for a slice of the array texture a_texture from a_desc's chunks; true. a_slice isn't read
			 * on VR.
			 */
			bool CreateStreamingTextureArraySlice(Texture* a_texture, BSTextureStreamer::NativeDesc<TextureHeader>& a_desc, BSTextureStreamer::ChunkReadDesc& a_readDesc, std::uint32_t a_slice)
			{
				using func_t = decltype(&Renderer::CreateStreamingTextureArraySlice);
				static REL::Relocation<func_t> func{ REL::RelocationID(165734, 2276937) };  // VR: tested
				return func(this, a_texture, a_desc, a_readDesc, a_slice);
			}

			/**
			 * A texture's stream data from the global heap: a count of 1, a_dataFileIndex, a_numChunks, then the
			 * a_numChunks chunk descriptions and sizes (a_chunkSizes). Its layout isn't declared: the index and count are bytes
			 * at 4 and 5 and the chunks start at 8, except on 1.11.x (a 2-byte index at 4, the count at 6, the chunks from 0xC).
			 */
			[[nodiscard]] void* CreateTextureStreamData(BSTextureStreamer::ChunkDesc* a_chunks, std::uint32_t* a_chunkSizes, std::uint32_t a_numChunks, std::uint32_t a_dataFileIndex)
			{
				using func_t = decltype(&Renderer::CreateTextureStreamData);
				static REL::Relocation<func_t> func{ REL::RelocationID(279232, 2277265) };  // VR: tested
				return func(this, a_chunks, a_chunkSizes, a_numChunks, a_dataFileIndex);
			}

			/**
			 * A console step of the texture streamer: empty on every runtime.
			 */
			void FinishStreamingTexture(Texture* a_texture)
			{
				using func_t = decltype(&Renderer::FinishStreamingTexture);
				static REL::Relocation<func_t> func{ REL::RelocationID(1435741, 2721504) };  // VR: tested
				return func(this, a_texture);
			}

			/**
			 * A console step of the texture streamer: empty on every runtime.
			 */
			void FinishStreamingTextureUpgrade(Texture* a_texture)
			{
				using func_t = decltype(&Renderer::FinishStreamingTextureUpgrade);
				static REL::Relocation<func_t> func{ REL::RelocationID(1178229, 2721541) };  // VR: tested
				return func(this, a_texture);
			}

			/**
			 * The lowest mip a texture may degrade to: 3 for every texture on every runtime.
			 */
			[[nodiscard]] std::uint32_t GetTextureMaxDegradeLevel(Texture* a_texture)
			{
				using func_t = decltype(&Renderer::GetTextureMaxDegradeLevel);
				static REL::Relocation<func_t> func{ REL::RelocationID(1170498, 2277263) };  // VR: tested
				return func(this, a_texture);
			}

			/**
			 * Loads a_texture's next mips from a_stream when it streams, isn't upgrading and wants a higher mip
			 * (targetMipLevel above byte 0x3E), within the streamer's memory budget.
			 */
			void LoadUpgradeTextureDataFromStream(Texture* a_texture, BSResourceNiBinaryStream* a_stream)
			{
				using func_t = decltype(&Renderer::LoadUpgradeTextureDataFromStream);
				static REL::Relocation<func_t> func{ REL::RelocationID(23557, 2277271) };  // VR: checked
				return func(this, a_texture, a_stream);
			}

			/**
			 * Reads a slice of the array texture a_texture from a_stream; whether it did.
			 */
			bool ReadStreamingTextureDataToArraySlice(Texture* a_texture, BSTextureStreamer::Stream& a_stream, std::uint32_t a_slice)
			{
				using func_t = decltype(&Renderer::ReadStreamingTextureDataToArraySlice);
				static REL::Relocation<func_t> func{ REL::VariantID(9669, 2277272, 0x1DBFCE0) };  // VR: checked
				return func(this, a_texture, a_stream, a_slice);
			}

			/**
			 * A console step of the texture streamer: empty on every runtime.
			 */
			void RemoveTextureArraySlice(Texture* a_texture, std::uint32_t a_slice)
			{
				using func_t = decltype(&Renderer::RemoveTextureArraySlice);
				static REL::Relocation<func_t> func{ REL::RelocationID(670349, 2721507) };  // VR: tested
				return func(this, a_texture, a_slice);
			}

			/**
			 * Sets a_texture's byte 0x3E (flags2) to a_mipLevel and a_result to a_texture; true. a_arg3 isn't read.
			 */
			bool TextureUpgrade(Texture* a_texture, std::uint32_t a_mipLevel, bool a_arg3, Texture*& a_result)
			{
				using func_t = decltype(&Renderer::TextureUpgrade);
				static REL::Relocation<func_t> func{ REL::RelocationID(1285207, 2277275, 1285207, 4492438) };  // VR: tested
				return func(this, a_texture, a_mipLevel, a_arg3, a_result);
			}

			/**
			 * Runs a_shader with a_x * a_y * a_z thread groups on the current context: sets the compute shader and its
			 * constant buffer, then dispatches. For the thread that draws.
			 */
			void RunComputeShader(ComputeShader* a_shader, std::uint32_t a_x, std::uint32_t a_y, std::uint32_t a_z)
			{
				using func_t = decltype(&BSGraphics::Renderer::RunComputeShader);
				static REL::Relocation<func_t> func{ REL::RelocationID(1108829, 2276940) };  // VR: tested
				return func(this, a_shader, a_x, a_y, a_z);
			}

			/**
			 * Sets the current context's scissor rectangle: a_width x a_height from (a_left, a_top). For the thread that
			 * draws.
			 */
			void RasterStateSetScissorRect(std::uint32_t a_left, std::uint32_t a_top, std::uint32_t a_width, std::uint32_t a_height)
			{
				using func_t = decltype(&BSGraphics::Renderer::RasterStateSetScissorRect);
				static REL::Relocation<func_t> func{ REL::RelocationID(339884, 2276960) };  // VR: tested
				return func(this, a_left, a_top, a_width, a_height);
			}

			/**
			 * The bytes of a_texture's data, 0 for null: a streamed texture's chunks from its loaded level on, any other
			 * texture's mips (from its header) times its array size.
			 */
			[[nodiscard]] std::uint32_t GetTextureDataSize(Texture* a_texture)
			{
				using func_t = decltype(&BSGraphics::Renderer::GetTextureDataSize);
				static REL::Relocation<func_t> func{ REL::RelocationID(1059794, 2276930) };  // VR: tested
				return func(this, a_texture);
			}

			/**
			 * A new 3D texture made from the 2D DDS image a_stream reads.
			 */
			[[nodiscard]] Texture* Create3DTextureFrom2D(BSResourceNiBinaryStream& a_stream)
			{
				using func_t = decltype(&BSGraphics::Renderer::Create3DTextureFrom2D);
				static REL::Relocation<func_t> func{ REL::RelocationID(942664, 2277270) };  // VR: tested
				return func(this, a_stream);
			}

			/**
			 * A new texture (reference count 1) from the image file a_path in a_format (BMP, JPG and PNG through WIC, TGA,
			 * DDS); a_unorderedAccess also makes an unordered access view in unk10. Null when the file doesn't load.
			 */
			[[nodiscard]] Texture* CreateTextureFromFile(const char* a_path, TextureFileFormat a_format, bool a_unorderedAccess)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateTextureFromFile);
				static REL::Relocation<func_t> func{ REL::VariantID(344293, 2276918, 0x1D918E0) };  // VR: tested
				return func(this, a_path, a_format, a_unorderedAccess);
			}

			/**
			 * A new texture (reference count 1) with a shader resource view and an unordered access view of the texture
			 * of data.renderTargets[a_target], a platform target.
			 */
			[[nodiscard]] Texture* CreateTextureFromRenderTarget(std::uint32_t a_target)
			{
				using func_t = decltype(&BSGraphics::Renderer::CreateTextureFromRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(292216, 2276916, 0x1D915F0) };  // VR: tested
				return func(this, a_target);
			}

			/**
			 * Copies the texture of platform render target a_source into the texture a_destination's shader resource
			 * view shows, on the current context. For the thread that draws. The reference GetResource adds to that texture
			 * is never given back, so it outlives DestroyRenderTarget.
			 */
			void CopyRenderTargetToRenderTargetCopy(std::uint32_t a_source, std::uint32_t a_destination)
			{
				using func_t = decltype(&BSGraphics::Renderer::CopyRenderTargetToRenderTargetCopy);
				static REL::Relocation<func_t> func{ REL::VariantID(792928, 2277004, 0x1D9A2B0) };  // VR: tested
				return func(this, a_source, a_destination);
			}

			/**
			 * Resizes a window's swap chain and frame buffer to its client area when their sizes differ.
			 */
			void WindowSizeChanged(std::uint32_t a_window)
			{
				using func_t = decltype(&Renderer::WindowSizeChanged);
				static REL::Relocation<func_t> func{ REL::RelocationID(212827, 2276824) };  // VR: checked
				return func(this, a_window);
			}

			/**
			 * Sets a window's display mode again (full screen, size, refresh rate) after a change of either.
			 */
			void ResetWindow(std::uint32_t a_window)
			{
				using func_t = decltype(&Renderer::ResetWindow);
				static REL::Relocation<func_t> func{ REL::RelocationID(796949, 2276825) };  // VR: checked
				return func(this, a_window);
			}

			/**
			 * The engine's CreateTextureArrayEmpty(Texture*, uint): a new empty texture array of a_count textures of a_texture's size,
			 * format and mip count. Null when a_count is 0.
			 */
			[[nodiscard]] Texture* CreateTextureArrayLike(Texture* a_texture, std::uint32_t a_count)
			{
				using func_t = decltype(&Renderer::CreateTextureArrayLike);
				static REL::Relocation<func_t> func{ REL::RelocationID(1056734, 2276934) };  // VR: tested
				return func(this, a_texture, a_count);
			}

			/**
			 * A pixel shader's constant buffer of a level, mapped for writing on the current context. For the thread that draws.
			 */
			[[nodiscard]] ConstantGroup* GetShaderConstantGroup(PixelShader* a_shader, ConstantGroupLevel a_level)
			{
				using func_t = decltype(&Renderer::GetShaderConstantGroup);
				static REL::Relocation<func_t> func{ REL::VariantID(266527, 2317224, 0x27DA170) };  // VR: checked
				return func(this, a_shader, a_level);
			}

			/**
			 * DrawTriShape with other indices; null takes the shape's own. For the thread that draws.
			 */
			void DrawTriShapeIndexed(TriShape* a_shape, std::uint32_t a_startIndex, std::uint32_t a_numTriangles, IndexBuffer* a_indexBuffer)
			{
				using func_t = decltype(&Renderer::DrawTriShapeIndexed);
				static REL::Relocation<func_t> func{ REL::VariantID(1533773, 2276847, 0x1D8E9D0) };  // VR: tested
				return func(this, a_shape, a_startIndex, a_numTriangles, a_indexBuffer);
			}

			/**
			 * DrawTriShape for a shape with 32-bit indices. For the thread that draws.
			 */
			void DrawTriShapeLargeIndices(TriShape* a_shape, std::uint32_t a_startIndex, std::uint32_t a_numTriangles)
			{
				using func_t = decltype(&Renderer::DrawTriShapeLargeIndices);
				static REL::Relocation<func_t> func{ REL::VariantID(815221, 2276848, 0x1D8EB40) };  // VR: checked
				return func(this, a_shape, a_startIndex, a_numTriangles);
			}

			/**
			 * Draws a shape a_instanceCount times, with one entry of a_instances each; a_vertexDesc describes both streams together.
			 * Null for a_instances when the shader reads them itself. For the thread that draws.
			 */
			void DrawInstancedTriShape(TriShape* a_shape, std::uint32_t a_startIndex, std::uint32_t a_numTriangles, std::uint32_t a_instanceCount, std::uint64_t a_vertexDesc, VertexBuffer* a_instances)
			{
				using func_t = decltype(&Renderer::DrawInstancedTriShape);
				static REL::Relocation<func_t> func{ REL::VariantID(1240292, 2276849, 0x1D8ECA0) };  // VR: tested
				return func(this, a_shape, a_startIndex, a_numTriangles, a_instanceCount, a_vertexDesc, a_instances);
			}

			/**
			 * The engine's GetTextureDimensions with five arguments: a texture's size, its mip levels and its array size.
			 */
			void GetTextureDimensionsAndMips(Texture* a_texture, std::uint32_t& a_width, std::uint32_t& a_height, std::uint32_t& a_mipLevels, std::uint32_t& a_arraySize)
			{
				using func_t = decltype(&Renderer::GetTextureDimensionsAndMips);
				static REL::Relocation<func_t> func{ REL::RelocationID(1246550, 2276928) };  // VR: tested
				return func(this, a_texture, a_width, a_height, a_mipLevels, a_arraySize);
			}

			/**
			 * Copies a rectangle of a texture to the same place in another, on the current context.
			 * CHANGED: the source comes first. The two had each other's name.
			 */
			void CopyTexture(Texture* a_source, Texture* a_target, std::uint32_t a_x, std::uint32_t a_y, std::uint32_t a_width, std::uint32_t a_height)
			{
				using func_t = decltype(&Renderer::CopyTexture);
				static REL::Relocation<func_t> func{ REL::RelocationID(1007733, 2276922) };  // VR: checked
				return func(this, a_source, a_target, a_x, a_y, a_width, a_height);
			}

			/**
			 * A pixel shader read from a shader file; null when the stream is bad.
			 */
			[[nodiscard]] PixelShader* CreatePixelShaderFromStream(BSIStream* a_stream)
			{
				using func_t = decltype(&Renderer::CreatePixelShaderFromStream);
				static REL::Relocation<func_t> func{ REL::RelocationID(957517, 2276951) };  // VR: tested
				return func(this, a_stream);
			}

			/**
			 * A vertex shader read from a shader file; null when the stream is bad.
			 */
			[[nodiscard]] VertexShader* CreateVertexShaderFromStream(BSIStream* a_stream)
			{
				using func_t = decltype(&Renderer::CreateVertexShaderFromStream);
				static REL::Relocation<func_t> func{ REL::RelocationID(348901, 2276943) };  // VR: checked
				return func(this, a_stream);
			}

			/**
			 * A compute shader read from a shader file; null when the stream is bad.
			 */
			[[nodiscard]] ComputeShader* CreateComputeShaderFromStream(BSIStream* a_stream)
			{
				using func_t = decltype(&Renderer::CreateComputeShaderFromStream);
				static REL::Relocation<func_t> func{ REL::RelocationID(664229, 2276955) };  // VR: checked
				return func(this, a_stream);
			}

			/**
			 * FO4VR's: whether this frame's draws mask what the headset's lenses don't show. The flat games have no such function.
			 */
			[[nodiscard]] bool GetHiddenAreaMeshEnabled()
			{
				using func_t = decltype(&Renderer::GetHiddenAreaMeshEnabled);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D979E0) };  // VR: checked
				return func(this);
			}

			/**
			 * FO4VR's: masks what the lenses don't show in the depth and stencil target that is set. The name is ours.
			 */
			void DrawHiddenAreaMesh()
			{
				using func_t = decltype(&Renderer::DrawHiddenAreaMesh);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D97650) };  // VR: checked
				return func(this);
			}

			/**
			 * Renderer data for a shape from vertex data and 16-bit indices: two new buffers (the vertices' stride from a_vertexDesc,
			 * a_vertexDataSize as in the overload above) and a reference count of 1.
			 */
			[[nodiscard]] TriShape* CreateTriShape(std::uint32_t& a_vertexDataSize, const void* a_vertices, std::uint64_t a_vertexDesc, const std::uint16_t* a_indices, std::uint32_t a_indexCount)
			{
				using func_t = TriShape* (Renderer::*)(std::uint32_t&, const void*, std::uint64_t, const std::uint16_t*, std::uint32_t);
				static REL::Relocation<func_t> func{ REL::RelocationID(99624, 2276842) };  // VR: tested
				return func(this, a_vertexDataSize, a_vertices, a_vertexDesc, a_indices, a_indexCount);
			}

			/**
			 * A new texture of 8 bit RGBA without mipmaps, all zero, with a reference count of 1.
			 */
			[[nodiscard]] Texture* CreateEmptyTexture(std::uint32_t a_width, std::uint32_t a_height)
			{
				using func_t = decltype(&Renderer::CreateEmptyTexture);
				static REL::Relocation<func_t> func{ REL::VariantID(1024513, 2276912, 0x1D91390) };  // VR: tested
				return func(this, a_width, a_height);
			}

			/**
			 * Frees an occlusion query and the D3D query it holds.
			 */
			void DestroyOcclusionQuery(OcclusionQuery* a_query)
			{
				using func_t = decltype(&Renderer::DestroyOcclusionQuery);
				static REL::Relocation<func_t> func{ REL::RelocationID(685800, 2276962) };  // VR: checked
				return func(this, a_query);
			}

			/**
			 * Makes a camera's matrices, position and part of the screen the ones to draw with.
			 */
			void SetCameraState(const CameraStateData* a_camera, const NiRect<float>* a_viewport, float a_minDepth, float a_maxDepth)
			{
				using func_t = decltype(&Renderer::SetCameraState);
				static REL::Relocation<func_t> func{ REL::VariantID(1105256, 0, 0x1DAA860) };  // VR: tested
				return func(this, a_camera, a_viewport, a_minDepth, a_maxDepth);
			}

			/**
			 * Notes the render target of a slot in the shadow state; SetDirtyRenderTargets sets it. a_mode: 0 clears it
			 * first, 3 keeps it, 4 copies its content back. The name is ours. 1.10.984 and later have it inlined.
			 */
			void SetRenderTarget(void* a_state, std::uint32_t a_slot, std::uint32_t a_target, std::uint32_t a_mode)
			{
				using func_t = decltype(&Renderer::SetRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1373587, 0, 0x1DBD380) };  // VR: checked
				return func(this, a_state, a_slot, a_target, a_mode);
			}

			/**
			 * Copies a dynamic shape's vertices to the graphics card, once a frame, and sets its two vertex streams. FO4VR
			 * only; the name is ours.
			 */
			static void SetupDynamicTriShape(BSDynamicTriShape* a_shape)
			{
				using func_t = decltype(&Renderer::SetupDynamicTriShape);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1DA7420) };  // VR: tested
				return func(a_shape);
			}

			/**
			 * Sets the constant buffers that every shader shares again, after another library has changed the graphics
			 * card's state. Renderer::ResetState and Main::Swap call it. FO4VR only; the name is ours.
			 */
			static void RebindConstantBuffers()
			{
				using func_t = decltype(&Renderer::RebindConstantBuffers);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D94C10) };  // VR: checked
				return func();
			}

			/**
			 * Lets go of the buffers and textures a recorded draw holds, before its memory is freed.
			 */
			void CleanupCommandBuffer(BSGraphics::CommandBuffer* a_buffer)
			{
				using func_t = decltype(&Renderer::CleanupCommandBuffer);
				static REL::Relocation<func_t> func{ REL::VariantID(1544902, 2276988, 0) };  // VR: broken (VR has none)
				return func(this, a_buffer);
			}

			/**
			 * Plays a recorded draw back. The first argument, the renderer, isn't read.
			 */
			static void ProcessCommandBuffer(void* a_unused, BSGraphics::CommandBuffer* a_buffer)
			{
				using func_t = decltype(&Renderer::ProcessCommandBuffer);
				static REL::Relocation<func_t> func{ REL::VariantID(673619, 2276979, 0) };  // VR: broken (VR has none)
				return func(a_unused, a_buffer);
			}

			/**
			 * Copies textures to places in another one, on the processor. Nothing calls it.
			 */
			void CopyTexturesOffline(Texture* a_target, std::uint32_t a_count, Texture** a_sources, std::int32_t* a_x, std::int32_t* a_y)
			{
				using func_t = decltype(&Renderer::CopyTexturesOffline);
				static REL::Relocation<func_t> func{ REL::VariantID(44671, 2276941, 0x1D929A0) };  // VR: checked
				return func(this, a_target, a_count, a_sources, a_x, a_y);
			}

			/**
			 * Draws lines from a shape's buffers.
			 */
			void DrawLineShape(LineShape* a_shape, std::uint32_t a_lines)
			{
				using func_t = decltype(&Renderer::DrawLineShape);
				static REL::Relocation<func_t> func{ REL::VariantID(38328, 2276861, 0x1D8F8A0) };  // VR: checked
				return func(this, a_shape, a_lines);
			}

			/**
			 * Draws the collected depth pass: opaque objects, then alpha tested ones. DrawWorld gives the first person's camera
			 * and depths, then the world's; the other callers null, null, 0, 1, 0, 1. The flat games don't read the renderer.
			 */
			void DoZPrePass(const NiCamera* a_firstCamera, const NiCamera* a_secondCamera, float a_firstDepthNear, float a_firstDepthFar, float a_secondDepthNear, float a_secondDepthFar)
			{
				using func_t = decltype(&Renderer::DoZPrePass);
				static REL::Relocation<func_t> func{ REL::VariantID(1491502, 2276973, 0x1D955E0) };  // VR: checked
				return func(this, a_firstCamera, a_secondCamera, a_firstDepthNear, a_firstDepthFar, a_secondDepthNear, a_secondDepthFar);
			}

			/**
			 * Makes a larger texture in the place of a streamed one that has lost mips, and says which parts of its file
			 * are to be read for it. False when there is nothing to do. The first argument, the renderer, isn't read.
			 */
			[[nodiscard]] static bool StreamingTextureUpgrade(void* a_unused, Texture* a_texture, std::uint32_t a_degradeLevel, bool a_force, Texture*& a_newTexture, BSTextureStreamer::ChunkDesc* a_chunks, BSTextureStreamer::ChunkReadDesc& a_read)
			{
				using func_t = decltype(&Renderer::StreamingTextureUpgrade);
				static REL::Relocation<func_t> func{ REL::RelocationID(580617, 2277276) };  // VR: tested
				return func(a_unused, a_texture, a_degradeLevel, a_force, a_newTexture, a_chunks, a_read);
			}

			/**
			 * Writes the constant buffer every shader reads once a frame.
			 */
			void SetPerFrameConstants()
			{
				using func_t = decltype(&Renderer::SetPerFrameConstants);
				static REL::Relocation<func_t> func{ REL::VariantID(1434298, 2276957, 0x1D93910) };  // VR: tested
				return func(this);
			}

			/**
			 * How many pixels a query has seen, or -1 while the graphics card isn't done with it. a_wait waits until it is; a_flush lets the
			 * call send off what the card still has to do.
			 */
			[[nodiscard]] std::uint32_t GetOcclusionQueryResults(OcclusionQuery* a_query, bool a_wait, bool a_flush)
			{
				using func_t = decltype(&Renderer::GetOcclusionQueryResults);
				static REL::Relocation<func_t> func{ REL::RelocationID(1030798, 2276965) };  // VR: checked
				return func(this, a_query, a_wait, a_flush);
			}

			/**
			 * FO4VR's: whether anything may be drawn for both eyes. The game clears it while it draws the scope's picture. The name is ours.
			 */
			void SetStereoAllowed(bool a_allowed)
			{
				using func_t = decltype(&Renderer::SetStereoAllowed);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D94750) };  // VR: tested
				return func(this, a_allowed);
			}

			/**
			 * FO4VR's: whether the next draws are for both eyes: each is then drawn as two instances, one in each half of the target. Put
			 * back what GetStereo gave. Pushed work uses RenderSubmissionThread::QueueSetStereo. The name is ours.
			 */
			void SetStereo(bool a_stereo)
			{
				using func_t = decltype(&Renderer::SetStereo);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D94760) };  // VR: tested
				return func(this, a_stereo);
			}

			/**
			 * FO4VR's: what SetStereo has set. The name is ours.
			 */
			[[nodiscard]] bool GetStereo()
			{
				using func_t = decltype(&Renderer::GetStereo);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D94770) };  // VR: tested
				return func(this);
			}

			/**
			 * FO4VR's: whether the next draw is for both eyes: SetStereo and SetStereoAllowed are both on. The name is ours.
			 */
			[[nodiscard]] bool IsDrawingStereo()
			{
				using func_t = decltype(&Renderer::IsDrawingStereo);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D94780) };  // VR: tested
				return func(this);
			}

			/**
			 * FO4VR's: whether the player looks through a scope. Main::Swap then draws the world once more, for the scope's picture. The
			 * name is ours.
			 */
			void SetScoped(bool a_scoped)
			{
				using func_t = decltype(&Renderer::SetScoped);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D947A0) };  // VR: tested
				return func(this, a_scoped);
			}

			/**
			 * FO4VR's: what SetScoped has set. The name is ours.
			 */
			[[nodiscard]] bool GetScoped()
			{
				using func_t = decltype(&Renderer::GetScoped);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D947B0) };  // VR: tested
				return func(this);
			}

			/**
			 * FO4VR's: whether the scope's picture is being drawn. Main::Swap sets it around that draw. The name is ours.
			 */
			void SetScopePass(bool a_scopePass)
			{
				using func_t = decltype(&Renderer::SetScopePass);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D947C0) };  // VR: tested
				return func(this, a_scopePass);
			}

			/**
			 * FO4VR's: whether the scope's picture is being drawn, into render targets and a depth target of its own, and not the
			 * headset's. The name is ours.
			 */
			[[nodiscard]] bool GetScopePass()
			{
				using func_t = decltype(&Renderer::GetScopePass);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D947D0) };  // VR: tested
				return func(this);
			}

			/**
			 * FO4VR's: sets unk05. Main::Swap clears it before the scope's picture and sets it after; DrawWorld::End clears it.
			 */
			void SetUnk05(bool a_unk)
			{
				using func_t = decltype(&Renderer::SetUnk05);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D947E0) };  // VR: tested
				return func(this, a_unk);
			}

			/**
			 * FO4VR's: unk05, which DrawWorld::Begin and MainAccumulate ask, among others: they do part of their work only when it is set.
			 */
			[[nodiscard]] bool GetUnk05()
			{
				using func_t = decltype(&Renderer::GetUnk05);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1D947F0) };  // VR: tested
				return func(this);
			}

			// members
			bool skipNextPresent;  // 00
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			bool stereoAllowed;  // 01 - SetStereoAllowed. RENAMED: was unk01
			bool stereo;         // 02 - SetStereo. RENAMED: was unk02
			bool scoped;         // 03 - SetScoped. RENAMED: was unk03
			bool scopePass;      // 04 - SetScopePass. RENAMED: was unk04
			bool unk05;          // 05 - SetUnk05
#endif
			ResetRenderTargets_t resetRenderTargets;  // 08
			RendererData         data;                // 10
		};
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(Renderer) == 0x25D0);
#endif

		class Context
		{
		public:
			/**
			 * The context's constant group of a_level for a_shader: its buffer is the context's buffer the shader's group
			 * names, or none with the thread's scratch data when the shader has no such group.
			 */
			ConstantGroup& GetConstantBuffer(PixelShader* a_shader, ConstantGroupLevel a_level)
			{
				using func_t = decltype(&BSGraphics::Context::GetConstantBuffer);
				static REL::Relocation<func_t> func{ REL::VariantID(339438, 2276809, 0x1D8BE10) };  // VR: tested
				return func(this, a_shader, a_level);
			}

			REX::W32::ID3D11DeviceContext* deferredContext;  // 0000 - null for a context that draws with the immediate one (VR's main)
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			// VR's constant buffers take 0x370 more bytes, in a layout not mapped yet; from shadowState on the members are
			// flat's, with smaller shadow states (VR 0x1D8BD00, the constructor, against OG 792233).
			std::byte           unk0008[0x1ED8];          // 0008
			RendererShadowState shadowState;              // 1EE0
			RendererShadowState lastDrawCallShadowState;  // 2610
#else
			REX::W32::ID3D11Buffer* shaderConstantBuffer[541];                 // 0008
			REX::W32::ID3D11Buffer* vertexShaderConstantBufferTechnique[20];   // 10F0
			REX::W32::ID3D11Buffer* vertexShaderConstantBufferMaterial[10];    // 1190
			REX::W32::ID3D11Buffer* vertexShaderConstantBufferGeometry[28];    // 11E0
			REX::W32::ID3D11Buffer* hullShaderConstantBufferTechnique[20];     // 12C0
			REX::W32::ID3D11Buffer* hullShaderConstantBufferMaterial[10];      // 1360
			REX::W32::ID3D11Buffer* hullShaderConstantBufferGeometry[20];      // 13B0
			REX::W32::ID3D11Buffer* domainShaderConstantBufferTechnique[20];   // 1450
			REX::W32::ID3D11Buffer* domainShaderConstantBufferMaterial[10];    // 14F0
			REX::W32::ID3D11Buffer* domainShaderConstantBufferGeometry[20];    // 1540
			REX::W32::ID3D11Buffer* pixelShaderConstantBufferTechnique[36];    // 15E0
			REX::W32::ID3D11Buffer* pixelShaderConstantBufferMaterial[20];     // 1700
			REX::W32::ID3D11Buffer* pixelShaderConstantBufferGeometry[40];     // 17A0
			REX::W32::ID3D11Buffer* computeShaderConstantBufferTechnique[20];  // 18E0
			REX::W32::ID3D11Buffer* computeShaderConstantBufferMaterial[20];   // 1980
			REX::W32::ID3D11Buffer* computeShaderConstantBufferGeometry[34];   // 1A20
			REX::W32::ID3D11Buffer* alphaTestConstantBuffer;                   // 1B30
			REX::W32::ID3D11Buffer* perFrameConstantBuffer;                    // 1B38
			REX::W32::ID3D11Buffer* computeConstantBuffer;                     // 1B40
			REX::W32::ID3D11Buffer* instanceTransformConstantBuffer;           // 1B48
			ConstantGroup           miscConstantGroup;                         // 1B50
			RendererShadowState     shadowState;                               // 1B70
			RendererShadowState     lastDrawCallShadowState;                   // 2480
#endif
			REX::W32::ID3D11Buffer*                                 dynamicVertexBuffer[8];            // 2D90, VR 2D40
			REX::W32::ID3D11Query*                                  dynamicVertexBufferAvailQuery[8];  // 2DD0, VR 2D80
			std::int32_t                                            dynamicVertexBufferAvail[8];       // 2E10, VR 2DC0
			std::uint32_t                                           currentDynamicVertexBuffer;        // 2E30, VR 2DE0
			std::uint32_t                                           currentDynamicVertexBufferOffset;  // 2E34, VR 2DE4
			REX::W32::ID3D11Buffer*                                 sharedParticleIndexBuffer;         // 2E38, VR 2DE8
			REX::W32::ID3D11Buffer*                                 sharedParticleStaticBuffer;        // 2E40, VR 2DF0
			ConstantGroup                                           vertexConstantBuffersA[3];         // 2E48, VR 2DF8
			ConstantGroup                                           pixelConstantBuffersA[3];          // 2E90, VR 2E40
			ConstantGroup                                           domainConstantBuffersA[3];         // 2ED8, VR 2E88
			ConstantGroup                                           hullConstantBuffersA[3];           // 2F20, VR 2ED0
			ConstantGroup                                           computeConstantBuffersA[3];        // 2F68, VR 2F18
			BSTHashMap<std::uint64_t, REX::W32::ID3D11InputLayout*> inputLayoutMap;                    // 2FB0, VR 2F60
			REX::W32::ID3D11InputLayout*                            particleShaderInputLayout;         // 2FE0, VR 2F90
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(Context) == 0x2FA0);
#else
		static_assert(sizeof(Context) == 0x2FF0);
#endif

		/**
		 * The context the calling thread draws with: the one SetCurrentContext gave it, else the main context. Flat keeps
		 * the current one per thread (TLS +0xB20); VR keeps one for the whole game in a global, set by any thread.
		 */
		[[nodiscard]] inline Context* GetCurrentContext()
		{
			static REL::Relocation<Context**> main{ REL::VariantID(33539, 2704428, 0x6235AC0) };  // VR: tested
			if (REL::Module::IsVR()) {
				static REL::Relocation<Context**> current{ REL::VariantOffset(0, 0, 0x6235AC8) };  // VR: tested
				return *current ? *current : *main;
			}
			static REL::Relocation<std::uint32_t*> tlsIndex{ REL::RelocationID(842564, 2787938) };
			const auto                             slots = reinterpret_cast<const std::uintptr_t*>(__readgsqword(0x58));
			auto* const                            current = *reinterpret_cast<Context* const*>(slots[*tlsIndex] + 0xB20);
			return current ? current : *main;
		}

		struct Vertex
		{
			enum Attribute : std::uint8_t
			{
				VA_POSITION = 0x0,
				VA_TEXCOORD0 = 0x1,
				VA_TEXCOORD1 = 0x2,
				VA_NORMAL = 0x3,
				VA_BINORMAL = 0x4,
				VA_COLOR = 0x5,
				VA_SKINNING = 0x6,
				VA_LANDDATA = 0x7,
				VA_EYEDATA = 0x8,

				VA_COUNT = 9
			};

			enum Flags : std::uint16_t
			{
				VF_VERTEX = 1 << VA_POSITION,
				VF_UV = 1 << VA_TEXCOORD0,
				VF_UV_2 = 1 << VA_TEXCOORD1,
				VF_NORMAL = 1 << VA_NORMAL,
				VF_TANGENT = 1 << VA_BINORMAL,
				VF_COLORS = 1 << VA_COLOR,
				VF_SKINNED = 1 << VA_SKINNING,
				VF_LANDDATA = 1 << VA_LANDDATA,
				VF_EYEDATA = 1 << VA_EYEDATA,
				VF_FULLPREC = 0x400
			};

			enum Masks : std::uint64_t
			{
				DESC_MASK_VERT = 0xFFFFFFFFFFFFFFF0,
				DESC_MASK_UVS = 0xFFFFFFFFFFFFFF0F,
				DESC_MASK_NBT = 0xFFFFFFFFFFFFF0FF,
				DESC_MASK_SKCOL = 0xFFFFFFFFFFFF0FFF,
				DESC_MASK_DATA = 0xFFFFFFFFFFF0FFFF,
				DESC_MASK_OFFSET = 0xFFFFFF0000000000,
				DESC_MASK_FLAGS = ~(DESC_MASK_OFFSET)
			};
		};

		class VertexDesc
		{
		public:
			[[nodiscard]] bool HasFlag(Vertex::Flags a_flag) const
			{
				return ((desc >> 44) & a_flag) != 0;
			}

			void SetFlag(Vertex::Flags a_flag)
			{
				desc |= (static_cast<uint64_t>(a_flag) << 44);
			}

			void ClearFlag(Vertex::Flags a_flag)
			{
				desc &= ~(static_cast<uint64_t>(a_flag) << 44);
			}

			[[nodiscard]] std::uint32_t GetAttributeOffset(Vertex::Attribute a_attribute) const
			{
				return (desc >> (4 * static_cast<uint8_t>(a_attribute) + 2)) & 0x3C;
			}

			void SetAttributeOffset(Vertex::Attribute a_attribute, std::uint32_t a_offset)
			{
				if (a_attribute != Vertex::Attribute::VA_POSITION) {
					const uint64_t lhs = static_cast<uint64_t>(a_offset) << (4 * static_cast<uint8_t>(a_attribute) + 2);
					const uint64_t rhs = desc & ~static_cast<uint64_t>(15 << (4 * static_cast<uint8_t>(a_attribute) + 4));

					desc = lhs | rhs;
				}
			}

			void ClearAttributeOffsets()
			{
				desc &= Vertex::Masks::DESC_MASK_OFFSET;
			}

			[[nodiscard]] Vertex::Flags GetFlags() const
			{
				return static_cast<Vertex::Flags>((desc & Vertex::Masks::DESC_MASK_OFFSET) >> 44);
			}

			void SetFlags(Vertex::Flags a_flags)
			{
				desc |= (static_cast<uint64_t>(a_flags) << 44) | (desc & Vertex::Masks::DESC_MASK_FLAGS);
			}

			[[nodiscard]] std::uint32_t GetSize()
			{
				return (desc & 0xF) * 4;
			}

			// members
			std::uint64_t desc;  // 00
		};
		static_assert(sizeof(VertexDesc) == 0x8);

		struct TriShape
		{
			VertexDesc    vertexDesc;    // 00
			VertexBuffer* vertexBuffer;  // 08
			IndexBuffer*  indexBuffer;   // 10
			std::uint32_t uiRefCount;    // 18
		};
		static_assert(sizeof(TriShape) == 0x20);

		/**
		 * What Renderer::CreateDynamicLineShape makes: a TriShape and this frame's part of the shared dynamic vertex ring,
		 * which MapDynamicLineShapeDynamicData takes and DrawDynamicLineShape gives back (offset -1 outside them).
		 */
		struct DynamicLineShape :
			public TriShape  // 00
		{
			// members
			std::uint32_t dynamicDataOffset;   // 20 - into the ring buffer, -1 while not mapped
			std::uint32_t dynamicDataSize;     // 24 - the dynamic vertices' bytes: their stride times the vertex count
			std::uint32_t dynamicBufferIndex;  // 28 - the ring buffer Map took, -1 before the first
		};
		static_assert(sizeof(DynamicLineShape) == 0x30);

		/**
		 * What Renderer::GetDynamicTriShapeStaticDataAccess and GetTriShapeDataAccess return: the CPU copies of a shape's
		 * vertices and indices. The renderer makes it and frees it (ReleaseTriShapeDataAccess); its size isn't known.
		 */
		struct TriShapeDataAccess
		{
			void*         unk00;         // 00 - null when vertexData and indexData are the buffers' own copies (Buffer::data)
			std::uint64_t unk08;         // 08
			VertexBuffer* vertexBuffer;  // 10
			IndexBuffer*  indexBuffer;   // 18
			std::uint32_t unk20;         // 20
			void*         vertexData;    // 28
			void*         indexData;     // 30
		};
		static_assert(offsetof(TriShapeDataAccess, indexData) == 0x30);

		class DynamicTriShapeData
		{
		public:
			// members
			VertexBuffer* vertexBuffer;  // 00
			std::uint32_t dataStride;    // 08
		};
		static_assert(sizeof(DynamicTriShapeData) == 0x10);

		class DynamicTriShapeDrawData
		{
		public:
			// members
			REX::W32::ID3D11Buffer* buffer;  // 00
			std::uint32_t           offset;  // 08
		};
		static_assert(sizeof(DynamicTriShapeDrawData) == 0x10);

		class OcclusionQuery
		{
		public:
			// members
			REX::W32::ID3D11Query* occlusionQuery;  // 00
			std::uint32_t          inUse;           // 08
		};
		static_assert(sizeof(OcclusionQuery) == 0x10);

		struct FogStateType
		{
		public:
			// members
			NiPoint4 rangeData;         // 00
			NiColor  nearLowColor;      // 10
			float    power;             // 1C
			NiColor  nearHighColor;     // 20
			float    clamp;             // 2C
			NiColor  farLowColor;       // 30
			float    highDensityScale;  // 3C
			NiColor  farHighColor;      // 40
			float    padding;           // 4C
			NiPoint4 highLowRangeData;  // 50
		};
		static_assert(sizeof(FogStateType) == 0x60);

		struct ViewData
		{
		public:
			// members
			NiRect<float> viewPort;                       // 000
			NiPoint2      viewDepthRange;                 // 010
			__m128        viewUp;                         // 020
			__m128        viewRight;                      // 030
			__m128        viewDir;                        // 040
			__m128        viewMat[4];                     // 050
			__m128        projMat[4];                     // 090
			__m128        viewProjMat[4];                 // 0D0
			__m128        viewProjUnjittered[4];          // 110
			__m128        currentViewProjUnjittered[4];   // 150
			__m128        previousViewProjUnjittered[4];  // 190
			__m128        inv1stPersonProjMat[4];         // 1D0
		};
		static_assert(sizeof(ViewData) == 0x210);

		struct CameraStateData
		{
		public:
			// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			ViewData        camViewData[2];        // 000 - by eye
			NiPoint3        posAdjust[2];          // 420 - the eye's place
			NiPoint3        currentPosAdjust[2];   // 438
			NiPoint3        previousPosAdjust[2];  // 450 - the eye's place in the last frame
			const NiCamera* referenceCamera;       // 468
			bool            useJitter;             // 470
#else
			ViewData        camViewData;        // 000
			NiPoint3        posAdjust;          // 210
			NiPoint3        currentPosAdjust;   // 21C
			NiPoint3        previousPosAdjust;  // 228
			const NiCamera* referenceCamera;    // 238
			bool            useJitter;          // 240
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(CameraStateData) == 0x480);
#else
		static_assert(sizeof(CameraStateData) == 0x250);
#endif

		class State
		{
		public:
			[[nodiscard]] static State* GetSingleton()
			{
				static REL::Relocation<State*> singleton{ REL::RelocationID(600795, 2704621) };
				return singleton.get();
			}

			/**
			 * A camera's matrices, row-vector: the view (rotation only, its columns a_right, a_up and a_dir), the
			 * projection from a_frustum (orthographic when it says so), and a_viewProj = a_view * a_proj.
			 */
			void CalculateCameraViewProj(__m128 (&a_view)[4], __m128 (&a_proj)[4], __m128 (&a_viewProj)[4], NiPoint3& a_dir, NiPoint3& a_up, NiPoint3& a_right, NiFrustum& a_frustum)
			{
				using func_t = decltype(&BSGraphics::State::CalculateCameraViewProj);
				static REL::Relocation<func_t> func{ REL::VariantID(610009, 2277090, 0x1DA8E60) };  // VR: tested
				return func(this, a_view, a_proj, a_viewProj, a_dir, a_up, a_right, a_frustum);
			}

			/**
			 * A member on the running game, as GetMember(&State::taaState). 1.10.984 and later have taaState,
			 * taaDisableCounter and trijuiceState 4 bytes further on (AC, B0, B4), so those read directly are 1.10.163's
			 * and VR's only; the members around them don't move.
			 */
			template <class T>
			[[nodiscard]] T& GetMember(T State::*a_member) noexcept
			{
				return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
			}

			template <class T>
			[[nodiscard]] const T& GetMember(T State::*a_member) const noexcept
			{
				return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
			}

			/**
			 * Moves the TAA jitter (offsetX, offsetY) to the next of its 8 steps while taaState is on and taaDisableCounter is 0, else
			 * zeroes it. Once a frame, from DrawWorld::Begin.
			 */
			void UpdateTemporalData()
			{
				using func_t = decltype(&State::UpdateTemporalData);
				static REL::Relocation<func_t> func{ REL::VariantID(376068, 2277095, 0x1DAA1B0) };  // VR: tested
				return func(this);
			}

			/**
			 * Makes a camera the one the next draws use: its matrices (its cached ones, see CacheCameraData) go into the shadow
			 * state's view data. For the frame's draw.
			 */
			void SetCameraData(const NiCamera* a_camera, bool a_useJitter, float a_minDepth, float a_maxDepth)
			{
				using func_t = decltype(&State::SetCameraData);
				static REL::Relocation<func_t> func{ REL::VariantID(185153, 2277087, 0x1DA8BF0) };  // VR: tested
				return func(this, a_camera, a_useJitter, a_minDepth, a_maxDepth);
			}

			/**
			 * Computes a camera's matrices into cameraDataCache, a new entry the first time. A cached camera keeps last frame's
			 * matrices, which motion vectors need; the camera's destructor drops the entry.
			 */
			void CacheCameraData(const NiCamera* a_camera, bool a_useJitter)
			{
				using func_t = decltype(&State::CacheCameraData);
				static REL::Relocation<func_t> func{ REL::VariantID(969049, 2277088, 0x1DA8C40) };  // VR: tested
				return func(this, a_camera, a_useJitter);
			}

			/**
			 * Makes every cached camera's current matrices its previous ones. The game does it once a frame.
			 */
			void UpdateAllPreviousFrameCameraData()
			{
				using func_t = decltype(&State::UpdateAllPreviousFrameCameraData);
				static REL::Relocation<func_t> func{ REL::RelocationID(875771, 2277089) };  // VR: tested
				return func(this);
			}

			/**
			 * The view data of cameraState for one eye; the flat games have only eye 0.
			 */
			[[nodiscard]] ViewData& GetViewData(std::uint32_t a_eye = 0) noexcept
			{
				return REL::RelocateMember<ViewData>(this, 0x160 + static_cast<std::ptrdiff_t>(a_eye) * 0x210);
			}

			/**
			 * commitTexturesOnCreation, right on FO4VR too: its cameraState is larger, one ViewData per eye.
			 */
			[[nodiscard]] bool& GetCommitTexturesOnCreation() noexcept { return REL::RelocateMember<bool>(this, 0x3B0, 0x5E0); }

			/**
			 * immediateTextureLoads, right on FO4VR too: its cameraState is larger, one ViewData per eye.
			 */
			[[nodiscard]] bool& GetImmediateTextureLoads() noexcept { return REL::RelocateMember<bool>(this, 0x3B1, 0x5E1); }

			/**
			 * Sets the part of the render target the next draws cover, from 0 to 1 each way as a camera's port. For the frame's draw.
			 */
			void SetCameraViewPort(const NiRect<float>* a_rect, float a_minDepth, float a_maxDepth)
			{
				using func_t = decltype(&State::SetCameraViewPort);
				static REL::Relocation<func_t> func{ REL::VariantID(36372, 2277092, 0x1DA9200) };  // VR: tested
				return func(this, a_rect, a_minDepth, a_maxDepth);
			}

			/**
			 * What is kept of a camera's matrices for the frame, null when it hasn't been drawn with yet. 1.10.984 and
			 * later have it inlined.
			 */
			[[nodiscard]] CameraStateData* FindCameraStateData(const NiCamera* a_camera, bool a_jitter)
			{
				using func_t = decltype(&State::FindCameraStateData);
				static REL::Relocation<func_t> func{ REL::VariantID(279742, 0, 0x1DAAF30) };  // VR: tested
				return func(this, a_camera, a_jitter);
			}

			/**
			 * Works out a camera's matrices for the renderer, without keeping them: what CacheCameraData puts into its cache.
			 */
			void BuildCameraStateData(CameraStateData& a_data, const NiCamera& a_camera, bool a_useJitter) const
			{
				using func_t = decltype(&State::BuildCameraStateData);
				static REL::Relocation<func_t> func{ REL::VariantID(2424, 2277097, 0x1DAA370) };  // VR: tested
				return func(this, a_data, a_camera, a_useJitter);
			}

			// members, at 1.10.163's and VR's offsets
			std::uint32_t                                 currentFrame;                      // 000
			float                                         offsetX;                           // 004
			float                                         offsetY;                           // 008
			std::uint32_t                                 currentFrameOffset;                // 00C
			std::uint32_t                                 previousFrameOffset;               // 010
			FogStateType                                  fogState;                          // 014
			REX::EnumSet<MultiSampleLevel, std::uint32_t> multiSample;                       // 074
			std::uint32_t                                 backBufferWidth;                   // 078
			std::uint32_t                                 backBufferHeight;                  // 07C
			std::uint32_t                                 screenWidth;                       // 080
			std::uint32_t                                 screenHeight;                      // 084
			NiRect<float>                                 frameBufferViewport;               // 088
			std::uint32_t                                 frameCount;                        // 098
			std::uint32_t                                 frameID;                           // 09C
			bool                                          insideFrame;                       // 0A0
			bool                                          letterbox;                         // 0A1
			bool                                          allowDepthBufferAsTexture;         // 0A2
			bool                                          shadows;                           // 0A3
			bool                                          compiledShaderThisFrame;           // 0A4
			REX::EnumSet<TAA_STATE, std::uint32_t>        taaState;                          // 0A8
			std::uint32_t                                 taaDisableCounter;                 // 0AC
			std::uint32_t                                 trijuiceState;                     // 0B0
			NiPointer<NiTexture>                          defaultTextureBlack;               // 0B8
			NiPointer<NiTexture>                          defaultTextureWhite;               // 0C0
			NiPointer<NiTexture>                          defaultTextureGrey;                // 0C8
			NiPointer<NiTexture>                          defaultHeightMap;                  // 0D0
			NiPointer<NiTexture>                          defaultReflectionCubeMap;          // 0D8
			NiPointer<NiTexture>                          defaultFaceDetailMap;              // 0E0
			NiPointer<NiTexture>                          defaultHighFreqNormalMap;          // 0E8
			NiPointer<NiTexture>                          defaultTexEffectMap;               // 0F0
			NiPointer<NiTexture>                          defaultTextureWhiteNoiseMap;       // 0F8
			NiPointer<NiTexture>                          defaultTextureWhiteNoiseMapSmall;  // 100
			NiPointer<NiTexture>                          defaultTextureNormalMap;           // 108
			NiPointer<NiTexture>                          defaultTextureDiffuseMap;          // 110
			NiPointer<NiTexture>                          defaultSplineMap;                  // 118
			NiPointer<NiTexture>                          defaultTextureDissolvePattern;     // 120
			Texture*                                      defaultImagespaceLUT;              // 128
			NiPointer<NiTexture>                          rotatedPoissonDiscLookupMap;       // 130
			std::uint32_t                                 presentImmediateThreshold;         // 138
			std::uint32_t                                 presentFlag;                       // 13C
			BSTArray<CameraStateData>                     cameraDataCache;                   // 140
			CameraStateData                               cameraState;                       // 160
			bool                                          commitTexturesOnCreation;          // 3B0 (VR 5E0)
			bool                                          immediateTextureLoads;             // 3B1 (VR 5E1)

		private:
			[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
			{
				const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
#ifdef FALLOUT_CROSS_VR
				if (REL::Module::IsVR() && offset >= 0x3B0) {  // VR's cameraState is larger, one ViewData per eye
					return offset + 0x230;
				}
#endif
				return offset + (REL::Module::IsNG() && offset >= 0xA8 && offset < 0xB4 ? 4 : 0);
			}
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(offsetof(State, commitTexturesOnCreation) == 0x5E0);
#else
		static_assert(sizeof(State) == 0x3C0);
#endif

		struct RenderTargetProperties
		{
		public:
			// members
			std::uint32_t width;                   // 00
			std::uint32_t height;                  // 04
			Format        format;                  // 08
			std::uint32_t multiSample;             // 0C
			bool          copyable;                // 10
			bool          supportUnorderedAccess;  // 11
			bool          allowMipGeneration;      // 12
			bool          forceLinear;             // 13
			std::int32_t  mipLevel;                // 14
			std::uint32_t textureTarget;           // 18
			bool          enableFastClear;         // 1C
		};
		static_assert(sizeof(RenderTargetProperties) == 0x20);

		struct DepthStencilTargetProperties
		{
		public:
			// members
			std::uint32_t width;           // 00
			std::uint32_t height;          // 04
			std::uint32_t arraySize;       // 08
			std::uint32_t multiSample;     // 0C
			std::int32_t  alias;           // 10
			bool          sampleable;      // 14
			bool          htile;           // 15
			bool          stencil;         // 16
			bool          use16BitsDepth;  // 17
		};
		static_assert(sizeof(DepthStencilTargetProperties) == 0x18);

		struct CubeMapRenderTargetProperties
		{
		public:
			// members
			std::uint32_t width;           // 00
			std::uint32_t height;          // 04
			Format        format;          // 08
			std::uint32_t multiSample;     // 0C
			bool          sampleable;      // 10
			std::int32_t  alias;           // 14
			std::int32_t  _360Alias;       // 18
			std::int32_t  _360Group;       // 1C
			std::int32_t  _360TileHeight;  // 20
		};
		static_assert(sizeof(CubeMapRenderTargetProperties) == 0x24);

		class RenderTargetManager
		{
		public:
			using Create_T = void (*)();

			[[nodiscard]] static RenderTargetManager* GetSingleton()
			{
				static REL::Relocation<RenderTargetManager*> singleton{ REL::RelocationID(1508457, 2666735) };
				return singleton.get();
			}

			/**
			 * The persistency word of each logical render target: the low byte how Acquire makes its target (0 pooled, 1
			 * dedicated: made with the slot, Acquire and Release do nothing; 2 on demand: Acquire makes, Release destroys); a high byte set keeps it on Release.
			 */
			[[nodiscard]] static std::uint16_t* GetRenderTargetPersistency()
			{
				static REL::Relocation<std::uint16_t*> table{ REL::RelocationID(1433638, 2704708) };  // VR: tested
				return table.get();
			}

			/**
			 * The handle of each logical render target: a pooled target's {int platform; int references; int owner slot}, -1 for a
			 * dedicated slot, null while it has none.
			 */
			[[nodiscard]] static std::uintptr_t* GetRenderTargetHandles()
			{
				static REL::Relocation<std::uintptr_t*> table{ REL::RelocationID(597836, 2704695) };  // VR: checked
				return table.get();
			}

			/**
			 * The persistency word of each logical depth stencil target: the low byte how Acquire makes its target (0 pooled, 1
			 * dedicated: made with the slot, Acquire and Release do nothing; 2 on demand: Acquire makes, Release destroys); a high byte set keeps it on Release.
			 */
			[[nodiscard]] static std::uint16_t* GetDepthStencilTargetPersistency()
			{
				static REL::Relocation<std::uint16_t*> table{ REL::RelocationID(589459, 2704711) };  // VR: checked
				return table.get();
			}

			/**
			 * The handle of each logical depth stencil target: a pooled target's {int platform; int references; int owner slot}, -1 for a
			 * dedicated slot, null while it has none.
			 */
			[[nodiscard]] static std::uintptr_t* GetDepthStencilTargetHandles()
			{
				static REL::Relocation<std::uintptr_t*> table{ REL::RelocationID(383514, 2704696) };  // VR: checked
				return table.get();
			}

			/**
			 * The persistency word of each logical cube map target: the low byte how Acquire makes its target (0 pooled, 1
			 * dedicated: made with the slot, Acquire and Release do nothing; 2 on demand: Acquire makes, Release destroys); a high byte set keeps it on Release.
			 */
			[[nodiscard]] static std::uint16_t* GetCubeMapRenderTargetPersistency()
			{
				static REL::Relocation<std::uint16_t*> table{ REL::RelocationID(1247572, 2704723) };  // VR: checked
				return table.get();
			}

			/**
			 * The handle of each logical cube map target: a pooled target's {int platform; int references; int owner slot}, null
			 * while it has none. Unlike colour and depth (-1), a dedicated cube keeps a null handle: its CreateX writes only the ID.
			 */
			[[nodiscard]] static std::uintptr_t* GetCubeMapRenderTargetHandles()
			{
				static REL::Relocation<std::uintptr_t*> table{ REL::VariantID(378223, 2704694, 0x65A3AD8) };  // VR: checked
				return table.get();
			}

			void SetEnableDynamicResolution(bool a_enableDynamicResolution)
			{
				using func_t = decltype(&RenderTargetManager::SetEnableDynamicResolution);
				static REL::Relocation<func_t> func{ REL::VariantID(116947, 2277197, 0x1DBA2D0) };  // VR: tested
				return func(this, a_enableDynamicResolution);
			}

			// The platform's target behind a logical one, which is the place in RendererData::renderTargets.
			[[nodiscard]] std::uint32_t GetPlatformTargetFromRenderTarget(std::int32_t a_target) const
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::GetPlatformTargetFromRenderTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(149236, 2277230) };  // VR: tested
				return func(this, a_target);
			}

			// The same for RendererData::depthStencilTargets.
			[[nodiscard]] std::uint32_t GetPlatformTargetFromDepthStencilTarget(std::int32_t a_target) const
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::GetPlatformTargetFromDepthStencilTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1026498, 2277231, 0x1DBB4F0) };  // VR: tested
				return func(this, a_target);
			}

			// Puts a logical render target in a slot of the output, -1 for none. For the thread that draws, as the two below.
			void SetCurrentRenderTarget(std::uint32_t a_slot, std::int32_t a_target, SetRenderTargetMode a_mode)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetCurrentRenderTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(1502425, 2277188) };  // VR: tested
				return func(this, a_slot, a_target, a_mode);
			}

			/**
			 * Makes logical depth target a_target the current one, its views of slice a_slice; the next draw binds it (read-only
			 * views after SetTextureDepth / SetTextureStencil). There is no "none": -1 reads the word before the ID table.
			 */
			void SetCurrentDepthStencilTarget(std::int32_t a_target, SetRenderTargetMode a_mode, std::uint32_t a_slice)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetCurrentDepthStencilTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(704517, 2277189, 0x1DB9E40) };  // VR: tested
				return func(this, a_target, a_mode, a_slice);
			}

			/**
			 * Sets the default viewport and applies no target: the camera's view port on the size of the current target, scaled by
			 * dynamic resolution while useDynamicResolutionViewportAsDefaultViewport is on. It only marks the viewport as changed: that
			 * and the current targets reach D3D11 with the next draw.
			 * RENAMED: was ApplyRenderTargets, though it applies none.
			 */
			void SetCurrentViewportDefault()
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetCurrentViewportDefault);
				static REL::Relocation<func_t> func{ REL::VariantID(158420, 2277192, 0x1DB9F80) };  // VR: tested
				return func(this);
			}

			[[deprecated("Use SetCurrentViewportDefault: it only sets the viewport, no target")]] void ApplyRenderTargets()
			{
				SetCurrentViewportDefault();
			}

			// Takes the render target a_target for the caller, making its texture when it has none; ReleaseRenderTarget gives it back.
			// For the thread that draws, or under Renderer::Lock.
			void AcquireRenderTarget(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::AcquireRenderTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(1468639, 2277219) };  // VR: tested
				return func(this, a_target);
			}

			void ReleaseRenderTarget(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::ReleaseRenderTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(1374956, 2277220) };  // VR: tested
				return func(this, a_target);
			}

			void AcquireDepthStencil(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::AcquireDepthStencil);
				static REL::Relocation<func_t> func{ REL::RelocationID(1015879, 2277221) };  // VR: tested
				return func(this, a_target);
			}

			void ReleaseDepthStencil(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::ReleaseDepthStencil);
				static REL::Relocation<func_t> func{ REL::RelocationID(922599, 2277222) };  // VR: tested
				return func(this, a_target);
			}

			// Whether the render target has a texture now: its renderTargetID isn't -1.
			[[nodiscard]] bool QIsAcquiredRenderTarget(std::int32_t a_target) const
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::QIsAcquiredRenderTarget);
				static REL::Relocation<func_t> func{ REL::RelocationID(110930, 2277225) };  // VR: tested
				return func(this, a_target);
			}

			[[nodiscard]] bool QIsAcquiredDepthStencil(std::int32_t a_target) const
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::QIsAcquiredDepthStencil);
				static REL::Relocation<func_t> func{ REL::RelocationID(988205, 2277226) };  // VR: tested
				return func(this, a_target);
			}

			// The width of the render target bound to the current context, else the back buffer's; 0 with neither.
			[[nodiscard]] std::uint32_t QCurrentRenderTargetWidth() const
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::QCurrentRenderTargetWidth);
				static REL::Relocation<func_t> func{ REL::RelocationID(838590, 2277180) };  // VR: tested
				return func(this);
			}

			[[nodiscard]] std::uint32_t QCurrentRenderTargetHeight() const
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::QCurrentRenderTargetHeight);
				static REL::Relocation<func_t> func{ REL::RelocationID(745539, 2277181) };  // VR: verified
				return func(this);
			}

			// The depth stencil target of the shadow map array.
			[[nodiscard]] std::int32_t QShadowMapArrayDepthStencil() const
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::QShadowMapArrayDepthStencil);
				static REL::Relocation<func_t> func{ REL::VariantID(638475, 2277185, 0x1DB9CF0) };  // VR: checked
				return func(this);
			}

			// Binds the render target's texture to the pixel shader's texture slot a_slot. For the thread that draws.
			void SetTextureRenderTarget(std::uint32_t a_slot, std::int32_t a_target, bool a_copy)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetTextureRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1433009, 2277198, 0x1DBA300) };  // VR: tested
				return func(this, a_slot, a_target, a_copy);
			}

			// Binds the depth of the depth stencil target to the pixel shader's texture slot a_slot. For the thread that draws.
			void SetTextureDepth(std::uint32_t a_slot, std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetTextureDepth);
				static REL::Relocation<func_t> func{ REL::VariantID(182949, 2277200, 0x1DBA470) };  // VR: tested
				return func(this, a_slot, a_target);
			}

			// A new texture with a copy of the render target, made on the immediate context.
			Texture* SaveRenderTargetToTexture(std::int32_t a_target, bool a_unk2, bool a_unk3, Usage a_usage)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SaveRenderTargetToTexture);
				static REL::Relocation<func_t> func{ REL::RelocationID(950217, 2277215) };  // VR: tested
				return func(this, a_target, a_unk2, a_unk3, a_usage);
			}

			/**
			 * Copies a render target's texture into a_texture, on the immediate context: the whole resource with a_wholeResource, else the
			 * first subresource alone. a_unk4 isn't read.
			 */
			void CopyRenderTargetToTexture(std::int32_t a_target, Texture* a_texture, bool a_wholeResource, bool a_unk4)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::CopyRenderTargetToTexture);
				static REL::Relocation<func_t> func{ REL::VariantID(1561984, 2277216, 0x1DBAD20) };  // VR: tested
				return func(this, a_target, a_texture, a_wholeResource, a_unk4);
			}

			void GenerateMipsForRenderTarget(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::GenerateMipsForRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(591200, 2277218, 0x1DBAD70) };  // VR: tested
				return func(this, a_target);
			}

			// Binds the stencil of the depth stencil target to the pixel shader's texture slot a_slot. For the thread that draws.
			void SetTextureStencil(std::uint32_t a_slot, std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetTextureStencil);
				static REL::Relocation<func_t> func{ REL::VariantID(1219526, 2277202, 0x1DBA5D0) };  // VR: tested
				return func(this, a_slot, a_target);
			}

			/**
			 * Writes the render target's texture to the file a_path in a_format, under the renderer's lock.
			 */
			void SaveRenderTargetToFile(std::int32_t a_target, char* a_path, TextureFileFormat a_format, bool a_saveAlpha)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SaveRenderTargetToFile);
				static REL::Relocation<func_t> func{ REL::RelocationID(1216468, 2277214) };  // VR: tested
				return func(this, a_target, a_path, a_format, a_saveAlpha);
			}

			// Destroys every target the manager made; the game does it as the renderer shuts down or resizes.
			void DestroyRenderTargets()
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::DestroyRenderTargets);
				static REL::Relocation<func_t> func{ REL::RelocationID(456166, 2277229) };  // VR: checked
				return func(this);
			}

			// Sets every target ID to -1 but the first render target's and depth stencil target's (0, the frame buffer's),
			// as the renderer starts.
			void InitializeTargets()
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::InitializeTargets);
				static REL::Relocation<func_t> func{ REL::RelocationID(1199591, 2277232) };  // VR: checked
				return func(this);
			}

			// Binds the cube map render target's texture to the pixel shader's texture slot a_slot. For the thread that draws.
			void SetTextureCubeMap(std::uint32_t a_slot, std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetTextureCubeMap);
				static REL::Relocation<func_t> func{ REL::VariantID(673807, 2277204, 0x1DBA730) };  // VR: tested
				return func(this, a_slot, a_target);
			}

			/**
			 * Binds the render target's texture (its copy with a_copy) to the vertex shader's texture slot a_slot, with
			 * a_addressMode. For the thread that draws.
			 */
			void SetVSTextureRenderTarget(std::uint32_t a_slot, std::int32_t a_target, TextureAddressMode a_addressMode, bool a_copy)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetVSTextureRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1457821, 2277205, 0x1DBA7B0) };  // VR: tested
				return func(this, a_slot, a_target, a_addressMode, a_copy);
			}

			// Binds the depth of the depth stencil target to the vertex shader's texture slot a_slot, with a_addressMode.
			void SetVSTextureDepthStencil(std::uint32_t a_slot, std::int32_t a_target, TextureAddressMode a_addressMode)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetVSTextureDepthStencil);
				static REL::Relocation<func_t> func{ REL::VariantID(127698, 2277206, 0x1DBA890) };  // VR: tested
				return func(this, a_slot, a_target, a_addressMode);
			}

			// Binds the render target's texture (its copy with a_copy) to the compute shader's texture slot a_slot.
			void SetCSTextureRenderTarget(std::uint32_t a_slot, std::int32_t a_target, bool a_copy)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetCSTextureRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1243900, 2277209, 0x1DBAA80) };  // VR: tested
				return func(this, a_slot, a_target, a_copy);
			}

			// Binds the depth of the depth stencil target to the compute shader's texture slot a_slot.
			void SetCSTextureDepthStencil(std::uint32_t a_slot, std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetCSTextureDepthStencil);
				static REL::Relocation<func_t> func{ REL::VariantID(1323047, 2277210, 0x1DBAB10) };  // VR: tested
				return func(this, a_slot, a_target);
			}

			// Binds the render target's unordered access view to the compute shader's slot a_slot; -1, or a slot not acquired,
			// unbinds it. The view reaches D3D11 at the next dispatch.
			void SetCSUnorderedAccessTarget(std::uint32_t a_slot, std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SetCSUnorderedAccessTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(963898, 2277211, 0x1DBAB90) };  // VR: tested
				return func(this, a_slot, a_target);
			}

			// Copies the render target's image to the clipboard, through the renderer.
			void CopyRenderTargetToClipboard(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::CopyRenderTargetToClipboard);
				static REL::Relocation<func_t> func{ REL::RelocationID(1295596, 2277217) };  // VR: tested
				return func(this, a_target);
			}

			// Takes the cube map render target for the caller, making its texture when it has none; ReleaseCubemap gives it
			// back. As AcquireRenderTarget, but on a dedicated cube (persistency 1, as the engine makes logical cube 0) both
			// count a reference in its null handle and crash: give the slot a handle first.
			void AcquireCubemap(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::AcquireCubemap);
				static REL::Relocation<func_t> func{ REL::VariantID(563587, 2277223, 0x1DBAFB0) };  // VR: tested
				return func(this, a_target);
			}

			void ReleaseCubemap(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::ReleaseCubemap);
				static REL::Relocation<func_t> func{ REL::VariantID(469959, 2277224, 0x1DBB020) };  // VR: tested
				return func(this, a_target);
			}

			/**
			 * A console step for a depth stencil target: empty on every runtime.
			 */
			void DecompressDepthStencilTarget(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::DecompressDepthStencilTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(338650, 2721522, 0x1DBAC80) };  // VR: tested
				return func(this, a_target);
			}

			/**
			 * A console step for a depth stencil target: empty on every runtime.
			 */
			void ResummarizeHTileDepthStencilTarget(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::ResummarizeHTileDepthStencilTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(777723, 2721523, 0x1DBAC90) };  // VR: tested
				return func(this, a_target);
			}

			/**
			 * A console step for a depth stencil target: empty on every runtime.
			 */
			void SyncDepthTarget(std::int32_t a_target)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SyncDepthTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(17249, 2721525, 0x1DBB130) };  // VR: tested
				return func(this, a_target);
			}

			/**
			 * A console step for a render target: empty on every runtime.
			 */
			void SyncRenderTarget(std::int32_t a_target, std::uint32_t a_arg2)
			{
				using func_t = decltype(&BSGraphics::RenderTargetManager::SyncRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1161223, 2721524, 0x1DBB120) };  // VR: tested
				return func(this, a_target, a_arg2);
			}

			/**
			 * A member on the running game, as GetMember(&RenderTargetManager::dynamicWidthRatio). 1.10.984 and later have
			 * the members behind depthStencilTargetData elsewhere and in another order, so read directly they are
			 * 1.10.163's, and VR's in a VR build. depthStencilTargetData has GetDepthStencilTargetData() instead.
			 */
			template <class T>
			[[nodiscard]] T& GetMember(T RenderTargetManager::*a_member) noexcept
			{
				return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
			}

			template <class T>
			[[nodiscard]] const T& GetMember(T RenderTargetManager::*a_member) const noexcept
			{
				return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
			}

			/**
			 * The properties of a depth stencil target on the running game: each is 4 bytes longer from 1.10.984 on.
			 */
			[[nodiscard]] const DepthStencilTargetProperties& GetDepthStencilTargetData(std::uint32_t a_target) const noexcept
			{
				return REL::RelocateMember<const DepthStencilTargetProperties>(this, (REL::Module::IsVR() ? 0x1200 : 0xC80) + static_cast<std::ptrdiff_t>(a_target) * (REL::Module::IsNG() ? 0x1C : 0x18));
			}

			/**
			 * Makes one face of a cube map render target the output, -1 for none. For the thread that draws.
			 */
			void SetCurrentCubeMapRenderTarget(std::int32_t a_target, SetRenderTargetMode a_mode, std::uint32_t a_face)
			{
				using func_t = decltype(&RenderTargetManager::SetCurrentCubeMapRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1049522, 2277190, 0x1DB9EA0) };  // VR: checked
				return func(this, a_target, a_mode, a_face);
			}

			/**
			 * SetCurrentViewportDefault for the whole of the targets: dynamic resolution doesn't scale the viewport.
			 */
			static void SetCurrentViewportForceToRenderTargetDimensions()
			{
				using func_t = decltype(&RenderTargetManager::SetCurrentViewportForceToRenderTargetDimensions);
				static REL::Relocation<func_t> func{ REL::VariantID(1208720, 2277193, 0x1DB9FE0) };  // VR: checked
				return func();
			}

			/**
			 * Sets useDynamicResolutionViewportAsDefaultViewport: whether SetCurrentViewportDefault scales the viewport by dynamic resolution.
			 */
			void SetUseDynamicResolutionViewportAsDefaultViewport(bool a_use)
			{
				using func_t = decltype(&RenderTargetManager::SetUseDynamicResolutionViewportAsDefaultViewport);
				static REL::Relocation<func_t> func{ REL::VariantID(676851, 2277194, 0x1DBA030) };  // VR: tested
				return func(this, a_use);
			}

			/**
			 * Sets a logical cube map target up, once, as the renderer starts; a_persistency as in GetCubeMapRenderTargetPersistency.
			 */
			void CreateCubeMapRenderTarget(std::int32_t a_target, const CubeMapRenderTargetProperties& a_properties, std::uint8_t a_persistency)
			{
				using func_t = decltype(&RenderTargetManager::CreateCubeMapRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1397856, 2277178, 0x1DB98F0) };  // VR: checked
				return func(this, a_target, a_properties, a_persistency);
			}

			/**
			 * Sets a logical depth stencil target up, once, as the renderer starts; a_persistency as in
			 * GetDepthStencilTargetPersistency. 1.10.984 and later read one more flag behind the properties: it is false here.
			 */
			void CreateDepthStencilTarget(std::int32_t a_target, const DepthStencilTargetProperties& a_properties, std::uint8_t a_persistency)
			{
				using func_t = decltype(&RenderTargetManager::CreateDepthStencilTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(1159619, 2277177, 0x1DB96E0) };  // VR: checked

				struct Properties : DepthStencilTargetProperties
				{
					bool unk18 = false;  // 18
				};
				static_assert(sizeof(Properties) == 0x1C);
				const Properties properties{ a_properties };
				return func(this, a_target, properties, a_persistency);
			}

			/**
			 * The engine's other SetTextureRenderTarget: also sets the slot's address mode. For the thread that draws.
			 */
			void SetTextureRenderTargetAddressMode(std::uint32_t a_slot, std::int32_t a_target, TextureAddressMode a_addressMode, bool a_copy)
			{
				using func_t = decltype(&RenderTargetManager::SetTextureRenderTargetAddressMode);
				static REL::Relocation<func_t> func{ REL::VariantID(1513035, 2277199, 0x1DBA390) };  // VR: checked
				return func(this, a_slot, a_target, a_addressMode, a_copy);
			}

			/**
			 * Works out the share of the render targets that is drawn into, from the frame's time and from how much the
			 * camera has moved. The name is ours.
			 */
			void UpdateDynamicResolution(const NiPoint3& a_position, const NiPoint3& a_lastPosition, const NiPoint3& a_angle, const NiPoint3& a_lastAngle)
			{
				using func_t = decltype(&RenderTargetManager::UpdateDynamicResolution);
				static REL::Relocation<func_t> func{ REL::VariantID(1115215, 2277195, 0x1DBA040) };  // VR: checked
				return func(this, a_position, a_lastPosition, a_angle, a_lastAngle);
			}

			/**
			 * Describes a render target. a_persistency 1 makes it now and keeps it; 0 takes one of the same description
			 * out of a pool while it is used.
			 */
			void CreateRenderTarget(std::int32_t a_target, const RenderTargetProperties& a_properties, std::uint8_t a_persistency)
			{
				using func_t = decltype(&RenderTargetManager::CreateRenderTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(43433, 2277176, 0x1DB94B0) };  // VR: checked
				return func(this, a_target, a_properties, a_persistency);
			}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			// members
			RenderTargetProperties        renderTargetData[144];                          // 0000
			DepthStencilTargetProperties  depthStencilTargetData[17];                     // 1200
			CubeMapRenderTargetProperties cubeMapRenderTargetData[1];                     // 1398
			std::uint32_t                 renderTargetID[144];                            // 13BC
			std::uint32_t                 depthStencilTargetID[17];                       // 15FC
			std::uint32_t                 cubeMapRenderTargetID[1];                       // 1640
			bool                          unk1644[32];                                    // 1644 - which of the render targets 112 to 143 are taken
			float                         dynamicWidthRatio;                              // 1664
			float                         dynamicHeightRatio;                             // 1668
			float                         lowestWidthRatio;                               // 166C
			float                         lowestHeightRatio;                              // 1670
			float                         ratioIncreasePerSeconds;                        // 1674
			float                         ratioDecreasePerSeconds;                        // 1678
			float                         movementDelta;                                  // 167C
			bool                          increaseResolution;                             // 1680
			bool                          freezeResolution;                               // 1681
			bool                          updateResolutionOnlyWhenMoving;                 // 1682
			bool                          useDynamicResolutionViewportAsDefaultViewport;  // 1683
			bool                          isDynamicResolutionCurrentlyActivated;          // 1684
			std::uint32_t                 nbFramePause;                                   // 1688
			std::uint32_t                 nbFramesSinceLastIncrease;                      // 168C
			BSTAtomicValue<std::uint32_t> dynamicResolutionDisabled;                      // 1690
			Create_T                      create;                                         // 1698
#else
			// members, at 1.10.163's offsets
			RenderTargetProperties        renderTargetData[100];                          // 000
			DepthStencilTargetProperties  depthStencilTargetData[12];                     // C80
			CubeMapRenderTargetProperties cubeMapRenderTargetData[1];                     // DA0
			std::uint32_t                 renderTargetID[100];                            // DC4
			std::uint32_t                 depthStencilTargetID[12];                       // F54
			std::uint32_t                 cubeMapRenderTargetID[1];                       // F84
			float                         dynamicWidthRatio;                              // F88
			float                         dynamicHeightRatio;                             // F8C
			float                         lowestWidthRatio;                               // F90
			float                         lowestHeightRatio;                              // F94
			float                         ratioIncreasePerSeconds;                        // F98
			float                         ratioDecreasePerSeconds;                        // F9C
			float                         movementDelta;                                  // FA0
			bool                          increaseResolution;                             // FA4
			bool                          freezeResolution;                               // FA5
			bool                          updateResolutionOnlyWhenMoving;                 // FA6
			bool                          useDynamicResolutionViewportAsDefaultViewport;  // FA7
			bool                          isDynamicResolutionCurrentlyActivated;          // FA8
			std::uint32_t                 nbFramePause;                                   // FAC
			std::uint32_t                 nbFramesSinceLastIncrease;                      // FB0
			BSTAtomicValue<std::uint32_t> dynamicResolutionDisabled;                      // FB4
			Create_T                      create;                                         // FB8
#endif

		private:
			[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
			{
				const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
				return offset;
#else
                struct Moved
                {
                    std::ptrdiff_t from;  // 1.10.163's offset
                    std::ptrdiff_t ng;    // how much further 1.10.984 and later have the members from there on
                    std::ptrdiff_t vr;
                };
                static constexpr Moved moved[]{
                    { 0xC80, 0x00, 0x580 },  // depthStencilTargetData
                    { 0xDA0, 0x30, 0x5F8 },  // cubeMapRenderTargetData, renderTargetID
                    { 0xF54, 0x30, 0x6A8 },  // depthStencilTargetID
                    { 0xF84, 0x30, 0x6BC },  // cubeMapRenderTargetID
                    { 0xF88, 0x30, 0x6DC },  // dynamicWidthRatio to ratioDecreasePerSeconds
                    { 0xFA0, 0x3C, 0x6DC },  // movementDelta to freezeResolution
                    { 0xFA6, 0x3D, 0x6DC },  // updateResolutionOnlyWhenMoving to isDynamicResolutionCurrentlyActivated
                    { 0xFAC, 0x24, 0x6DC },  // nbFramePause, nbFramesSinceLastIncrease
                    { 0xFB4, 0x34, 0x6DC },  // dynamicResolutionDisabled
                    { 0xFB8, 0x38, 0x6E0 },  // create
                };
                std::ptrdiff_t further = 0;
                for (const auto& [from, ng, vr] : moved) {
                    if (offset >= from) {
                        further = REL::Module::IsVR() ? vr : REL::Module::IsNG() ? ng :
						                                                                                0;
                    }
                }
                return offset + further;
#endif
			}
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(RenderTargetManager) == 0x16A0);
#else
		static_assert(sizeof(RenderTargetManager) == 0xFC0);
#endif

		/**
		 * The rasterizer states by fill mode (solid, wireframe), cull mode (none, back, front), depth bias (0 to 8) and scissor test.
		 */
		using RasterStateTable = REX::W32::ID3D11RasterizerState* [2][3][9][2];
		static_assert(sizeof(RasterStateTable) == 0x360);

		/**
		 * The sampler states by address mode, filter mode (nearest, bilinear, trilinear, anisotropic, comparison) and lowest mip.
		 */
		using SamplerStateTable = REX::W32::ID3D11SamplerState* [4][5][16];
		static_assert(sizeof(SamplerStateTable) == 0xA00);

		/**
		 * Every rasterizer state the game draws with, made as the renderer starts.
		 */
		[[nodiscard]] inline RasterStateTable& GetRasterStateTable()
		{
			static REL::Relocation<RasterStateTable*> data{ REL::RelocationID(1297949, 2704453) };  // VR: tested
			return *data;
		}

		/**
		 * Every sampler state the game binds, made as the renderer starts. Put another state (with a reference) in a slot to change
		 * how the game samples, a mip bias for instance.
		 */
		[[nodiscard]] inline SamplerStateTable& GetSamplerStateTable()
		{
			static REL::Relocation<SamplerStateTable*> data{ REL::RelocationID(44312, 2704455) };  // VR: tested
			return *data;
		}

		/**
		 * Hands what changed in the shadow state to D3D11: the targets, viewport, states and textures. Each draw calls it; call it
		 * before a draw of your own on the context. FO4VR hands on nothing when the state is the one it handed on last, so what you set in
		 * D3D11 yourself has to be put back.
		 */
		inline void SetDirtyStates(bool a_outputStateOnly, bool a_compute)
		{
			using func_t = decltype(&SetDirtyStates);
			static REL::Relocation<func_t> func{ REL::VariantID(1557284, 2277017, 0x1D9B5D0) };  // VR: tested
			return func(a_outputStateOnly, a_compute);
		}

		/**
		 * Writes a D3D11 texture to a file, under the renderer's lock. It doesn't say whether that worked.
		 */
		inline void SaveD3D11TextureToFile(REX::W32::ID3D11Texture2D* a_texture, const char* a_path, TextureFileFormat a_format, bool a_saveAlpha, bool a_noConversion)
		{
			using func_t = decltype(&SaveD3D11TextureToFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(146224, 2277032) };  // VR: tested
			return func(a_texture, a_path, a_format, a_saveAlpha, a_noConversion);
		}

		/**
		 * Makes the texture of a description from a texture archive, without its pixels, and fills a_chunkRead (a
		 * BSTextureStreamer::ChunkReadDesc whose sizes has room for every chunk) with what is to be read for it. That is every
		 * chunk, but with a_allowDegrade a flat texture from 512 pixels on starts at a later one while the game may lower textures.
		 */
		[[nodiscard]] inline bool CreateStreamingDDSTexture(BSTextureStreamer::NativeDesc<TextureHeader>& a_desc, Texture** a_texture, bool a_forceSRGB, void* a_chunkRead, bool a_allowDegrade)
		{
			using func_t = decltype(&CreateStreamingDDSTexture);
			static REL::Relocation<func_t> func{ REL::RelocationID(823682, 2277293) };  // VR: tested
			return func(a_desc, a_texture, a_forceSRGB, a_chunkRead, a_allowDegrade);
		}

		/**
		 * Takes a texture's memory out of the count the game's texture streaming keeps.
		 */
		inline void UnregisterD3DTexture(REX::W32::ID3D11Texture2D* a_texture)
		{
			using func_t = decltype(&UnregisterD3DTexture);
			static REL::Relocation<func_t> func{ REL::VariantID(602032, 2277288, 0x1DC0D30) };  // VR: tested
			return func(a_texture);
		}

		/**
		 * Adds a texture's memory to the count the game's texture streaming keeps.
		 */
		inline void RegisterD3DTexture(REX::W32::ID3D11Texture2D* a_texture)
		{
			using func_t = decltype(&RegisterD3DTexture);
			static REL::Relocation<func_t> func{ REL::RelocationID(788672, 2277287) };  // VR: tested
			return func(a_texture);
		}

		/**
		 * One opaque draw of the depth pass (GetZPrePassDraws).
		 */
		struct ZPrePassDrawData
		{
		public:
			// members
			TriShape*              shape;      // 00
			const NiTransform*     world;      // 08
			BSGeometrySegmentData* segments;   // 10 - or null: the whole shape is drawn
			std::uint32_t          unk18;      // 18 - from the pass' technique field; the index count of a draw without segments
			std::uint16_t          cullMode;   // 1C - 0 for a two-sided surface, else 1
			std::uint16_t          depthBias;  // 1E
		};
		static_assert(sizeof(ZPrePassDrawData) == 0x20);

		/**
		 * One alpha tested draw of the depth pass (GetAlphaTestZPrePassDraws).
		 */
		struct AlphaTestZPrePassDrawData :
			public ZPrePassDrawData  // 00
		{
		public:
			// members
			NiTexture*       diffuse;    // 20
			NiAlphaProperty* alpha;      // 28
			float            uv[4];      // 30 - the texture coordinates' offset and scale
			std::uint32_t    clampMode;  // 40 - of the texture
		};
		static_assert(sizeof(AlphaTestZPrePassDrawData) == 0x48);

		/**
		 * How many entries of GetZPrePassDraws are in use this frame. It can count past the 16,384 there are: the ones
		 * past them are not kept.
		 */
		[[nodiscard]] inline std::uint32_t& GetZPrePassDrawCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(844802, 2704458, 0x60F3D10) };  // VR: tested
			return *data;
		}

		/**
		 * How many entries of GetFirstPersonZPrePassDraws are in use this frame. It can count past the 16,384 there are:
		 * the ones past them are not kept.
		 */
		[[nodiscard]] inline std::uint32_t& GetFirstPersonZPrePassDrawCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(163482, 2704459, 0x60F3D14) };  // VR: checked
			return *data;
		}

		/**
		 * How many entries of GetAlphaTestZPrePassDraws are in use this frame. It can count past the 16,384 there are: the
		 * ones past them are not kept.
		 */
		[[nodiscard]] inline std::uint32_t& GetAlphaTestZPrePassDrawCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(1064092, 2704460, 0x60F3D18) };  // VR: checked
			return *data;
		}

		/**
		 * How many entries of GetFirstPersonAlphaTestZPrePassDraws are in use this frame. It can count past the 16,384
		 * there are: the ones past them are not kept.
		 */
		[[nodiscard]] inline std::uint32_t& GetFirstPersonAlphaTestZPrePassDrawCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(382658, 2704461, 0x60F3D1C) };  // VR: checked
			return *data;
		}

		/**
		 * The 16,384 entries of the depth pass' opaque draws.
		 */
		[[nodiscard]] inline ZPrePassDrawData* GetZPrePassDraws()
		{
			static REL::Relocation<ZPrePassDrawData*> data{ REL::VariantID(1503321, 2704464, 0x60F3D30) };  // VR: checked
			return data.get();
		}

		/**
		 * The same for the first person's.
		 */
		[[nodiscard]] inline ZPrePassDrawData* GetFirstPersonZPrePassDraws()
		{
			static REL::Relocation<ZPrePassDrawData*> data{ REL::VariantID(548629, 2704465, 0x6173D30) };  // VR: checked
			return data.get();
		}

		/**
		 * The 16,384 entries of the depth pass' alpha tested draws.
		 */
		[[nodiscard]] inline AlphaTestZPrePassDrawData* GetAlphaTestZPrePassDraws()
		{
			static REL::Relocation<AlphaTestZPrePassDrawData*> data{ REL::VariantID(297801, 2704578, 0x623E700) };  // VR: checked
			return data.get();
		}

		/**
		 * The same for the first person's.
		 */
		[[nodiscard]] inline AlphaTestZPrePassDrawData* GetFirstPersonAlphaTestZPrePassDraws()
		{
			static REL::Relocation<AlphaTestZPrePassDrawData*> data{ REL::VariantID(919131, 2704589, 0x635E700) };  // VR: checked
			return data.get();
		}

		/**
		 * How many merged instance draws the depth pass has this frame.
		 */
		[[nodiscard]] inline std::uint32_t& GetMergeInstancedZPrePassDrawCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(1283533, 2704462, 0x60F3D20) };  // VR: checked
			return *data;
		}

		/**
		 * How many alpha tested merged instance draws the depth pass has this frame.
		 */
		[[nodiscard]] inline std::uint32_t& GetMergeInstancedAlphaTestZPrePassDrawCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(602241, 2704463, 0x60F3D24) };  // VR: checked
			return *data;
		}

		/**
		 * Gives the graphics card the render targets, the depth buffer and the viewport that have changed since the
		 * last draw, and clears those that ask for it. Every draw calls it. For the frame's own draw.
		 */
		inline void SetDirtyRenderTargets()
		{
			using func_t = decltype(&SetDirtyRenderTargets);
			static REL::Relocation<func_t> func{ REL::VariantID(361475, 2277016, 0x1D9B190) };  // VR: checked
			return func();
		}

		/**
		 * Makes the raster states GetRasterStateTable has, once as the renderer starts.
		 */
		inline void CreateRasterStateObjects()
		{
			using func_t = decltype(&CreateRasterStateObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(286739, 2277495) };  // VR: checked
			return func();
		}

		/**
		 * Makes an empty texture array and its shader view.
		 */
		[[nodiscard]] inline Texture* CreateTextureArrayHelper(REX::W32::D3D11_TEXTURE2D_DESC& a_desc, const TextureHeader& a_header)
		{
			using func_t = decltype(&CreateTextureArrayHelper);
			static REL::Relocation<func_t> func{ REL::RelocationID(864559, 2277031) };  // VR: checked
			return func(a_desc, a_header);
		}

		/**
		 * Draws one alpha tested shape of the depth pass. The last four are what the shape before it has set.
		 */
		inline void RenderAlphaTestZPrePass(const RendererShadowState& a_state, const AlphaTestZPrePassDrawData& a_data, std::uint64_t& a_vertexDesc, std::uint16_t& a_cullMode, std::uint16_t& a_depthBiasMode, REX::W32::ID3D11SamplerState** a_sampler)
		{
			using func_t = decltype(&RenderAlphaTestZPrePass);
			static REL::Relocation<func_t> func{ REL::VariantID(767228, 2277053, 0x1DA0710) };  // VR: checked
			return func(a_state, a_data, a_vertexDesc, a_cullMode, a_depthBiasMode, a_sampler);
		}

		/**
		 * Draws one opaque shape of the depth pass. The last three are what the shape before it has set.
		 */
		inline void RenderZPrePass(const RendererShadowState& a_state, const ZPrePassDrawData& a_data, std::uint64_t& a_vertexDesc, std::uint16_t& a_cullMode, std::uint16_t& a_depthBiasMode)
		{
			using func_t = decltype(&RenderZPrePass);
			static REL::Relocation<func_t> func{ REL::VariantID(901559, 2277052, 0x1DA03D0) };  // VR: checked
			return func(a_state, a_data, a_vertexDesc, a_cullMode, a_depthBiasMode);
		}

		/**
		 * The bytes of the textures that are loaded, by their sizes.
		 */
		[[nodiscard]] inline std::size_t& GetTextureMemoryUsed()
		{
			static REL::Relocation<std::size_t*> data{ REL::RelocationID(495855, 2704734) };  // VR: tested
			return *data;
		}

		/**
		 * When GetTextureMemoryUsed reaches it no texture is made sharper: the graphics card's own memory less 640 MB, set when the device
		 * is made. As a std::size_t it is huge for a card with less.
		 */
		[[nodiscard]] inline std::size_t& GetTextureMemoryLimit()
		{
			static REL::Relocation<std::size_t*> data{ REL::RelocationID(610992, 2666768) };  // VR: tested
			return *data;
		}
	};

	namespace BSShaderTechniqueIDMap
	{
		template <class T>
		struct HashPolicy
		{
			[[nodiscard]] std::uint32_t operator()(const T a_shader) const noexcept
			{
				assert(a_shader != nullptr);
				return a_shader->id;
			}
		};

		template <class T>
		struct ComparePolicy
		{
			[[nodiscard]] bool operator()(const T a_lhs, const T a_rhs) const noexcept
			{
				assert(a_lhs != nullptr);
				assert(a_rhs != nullptr);
				return a_lhs->id == a_rhs->id;
			}
		};

		template <class T>
		using MapType = BSTSet<T, HashPolicy<T>, ComparePolicy<T>>;
	}

	namespace BSGraphics::Utility
	{
		/**
         * A new BSDynamicTriShape with a_shape's geometry, whose vertices a caller can then change; null when a_shape
         * has no geometry data. F4SE calls it on a face's BSTriShape.
         */
		inline BSDynamicTriShape* ConvertBSTriShapeToBSDynamicTriShape(BSTriShape* a_shape, NiDefaultAVObjectPalette* a_palette)
		{
			using func_t = decltype(&ConvertBSTriShapeToBSDynamicTriShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(540109, 2277120) };  // VR: tested
			return func(a_shape, a_palette);
		}

		/**
		 * Writes the vertices of a particle system for the graphics card, turned to the camera and sorted.
		 */
		inline void PackDynamicParticleData(std::uint32_t a_vertexCount, NiParticles* a_particles, void* a_dest)
		{
			using func_t = decltype(&PackDynamicParticleData);
			static REL::Relocation<func_t> func{ REL::VariantID(854665, 2277107, 0x1DACD00) };  // VR: checked
			return func(a_vertexCount, a_particles, a_dest);
		}
	}

	namespace BSGraphics
	{
		/**
		 * Waits until the buffer, made on another thread, is there on the graphics card; with a_escalate it is made before the others.
		 * The engine calls it before each use.
		 */
		inline void WaitBufferUntilReady(Buffer* a_buffer, bool a_escalate)
		{
			using func_t = decltype(&WaitBufferUntilReady);
			static REL::Relocation<func_t> func{ REL::RelocationID(21070, 2276803) };  // VR: tested
			return func(a_buffer, a_escalate);
		}
	}

	namespace BSTextureStreamer
	{
		/**
		 * A class of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) StreamDetailI
		{
		public:
			static constexpr auto RTTI{ RTTI::BSTextureStreamer__StreamDetailI };
			static constexpr auto VTABLE{ VTABLE::BSTextureStreamer__StreamDetailI };

			// add
			virtual ~StreamDetailI();       // 00
			virtual void Unk_01() = 0;      // 01
			virtual void Unk_02() = 0;      // 02
			virtual void Unk_03() = 0;      // 03
			virtual void Unk_04() = 0;      // 04
			virtual void Unk_05() = 0;      // 05
			virtual void Unk_06() = 0;      // 06
			virtual bool InitStream() = 0;  // 07
			virtual void Unk_08() = 0;      // 08
			virtual bool Reset() = 0;       // 09
			virtual void Unk_0A() = 0;      // 0A
			virtual void Unk_0B() = 0;      // 0B
			virtual bool Inflate() = 0;     // 0C

			// members
			std::uint8_t unk08[0x8];  // 08
		};
		static_assert(sizeof(StreamDetailI) == 0x10);

		/**
		 * A StreamDetailI of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) zlibStreamDetail :
			public BSTextureStreamer::StreamDetailI  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSTextureStreamer__zlibStreamDetail };
			static constexpr auto VTABLE{ VTABLE::BSTextureStreamer__zlibStreamDetail };

			// members
			std::uint8_t unk10[0x58];  // 10
		};
		static_assert(sizeof(zlibStreamDetail) == 0x68);
	}
}
