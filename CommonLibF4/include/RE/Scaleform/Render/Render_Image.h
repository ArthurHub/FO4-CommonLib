#pragma once

#include "RE/Scaleform/Kernel/SF_Memory.h"
#include "REX/W32/D3D11.h"

namespace RE
{
	namespace Scaleform::Render
	{
		class Image;
	}

	namespace Scaleform::Render
	{
		/**
		 * A RefCountBaseV of the engine's. It adds no fields.
		 */
		class __declspec(novtable) ImageBase :
			public Scaleform::RefCountBaseV<Scaleform::Render::Image, 3>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__Render__ImageBase };
			static constexpr auto VTABLE{ VTABLE::Scaleform__Render__ImageBase };

			// override (Scaleform::RefCountBaseV<Scaleform::Render::Image, 3>)
			~ImageBase() override;  // 00

			// add
			virtual void Unk_03();      // 03
			virtual void Unk_04() = 0;  // 04
			virtual void Unk_05() = 0;  // 05
			virtual void Unk_06();      // 06
			virtual void Unk_07() = 0;  // 07
			virtual void Unk_08();      // 08
			virtual void Unk_09() = 0;  // 09
			virtual void Unk_0A();      // 0A
		};
		static_assert(sizeof(ImageBase) == 0x10);

		/**
		 * A NewOverrideBase of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) MappedTextureBase :
			public Scaleform::NewOverrideBase<72>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__Render__MappedTextureBase };
			static constexpr auto VTABLE{ VTABLE::Scaleform__Render__MappedTextureBase };

			// add
			virtual void Unk_00();      // 00
			virtual void Unk_01() = 0;  // 01
			virtual void Unk_02();      // 02

			// members
			std::uint8_t unk08[0xD0];  // 08
		};
		static_assert(sizeof(MappedTextureBase) == 0xD8);

		/**
		 * Only what is nested in it is declared.
		 */
		class RenderBuffer
		{
		public:
			class RenderTargetData;
		};

		/**
		 * What a renderer keeps for a render target.
		 */
		class __declspec(novtable) RenderBuffer::RenderTargetData :
			public Scaleform::NewOverrideBase<72>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__Render__RenderBuffer__RenderTargetData };
			static constexpr auto VTABLE{ VTABLE::Scaleform__Render__RenderBuffer__RenderTargetData };

			// add
			virtual ~RenderTargetData();  // 00

			// members
			RenderBuffer* buffer;              // 08 - the target it belongs to
			void*         depthStencilBuffer;  // 10 - a counted reference
			std::uint64_t cacheID;             // 18
		};
		static_assert(sizeof(RenderBuffer::RenderTargetData) == 0x20);

		/**
		 * An ImageBase of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Image :
			public Scaleform::Render::ImageBase  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__Render__Image };
			static constexpr auto VTABLE{ VTABLE::Scaleform__Render__Image };

			// add
			virtual void Unk_0B();      // 0B
			virtual void Unk_0C() = 0;  // 0C
			virtual void Unk_0D();      // 0D
			virtual void Unk_0E();      // 0E
			virtual void Unk_0F();      // 0F
			virtual void Unk_10();      // 10
			virtual void Unk_11();      // 11
			virtual void Unk_12();      // 12
			virtual void Unk_13();      // 13
			virtual void Unk_14();      // 14
			virtual void Unk_15();      // 15
			virtual void Unk_16();      // 16
			virtual void Unk_17();      // 17
			virtual void Unk_18();      // 18
			virtual void Unk_19();      // 19

			// members
			std::uint8_t unk10[0x18];  // 10
		};
		static_assert(sizeof(Image) == 0x28);

		/**
		 * An Image of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) TextureImage :
			public Scaleform::Render::Image  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__Render__TextureImage };
			static constexpr auto VTABLE{ VTABLE::Scaleform__Render__TextureImage };

			// members
			std::uint8_t unk28[0x10];  // 28
		};
		static_assert(sizeof(TextureImage) == 0x38);
	}

	namespace Scaleform::Render::D3D1x
	{
		/**
		 * A MappedTextureBase of the engine's. It adds no fields.
		 */
		class __declspec(novtable) MappedTexture :
			public Scaleform::Render::MappedTextureBase  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__Render__D3D1x__MappedTexture };
			static constexpr auto VTABLE{ VTABLE::Scaleform__Render__D3D1x__MappedTexture };
		};
		static_assert(sizeof(MappedTexture) == 0xD8);

		/**
		 * The Direct3D views of a render target.
		 */
		class __declspec(novtable) RenderTargetData :
			public Scaleform::Render::RenderBuffer::RenderTargetData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__Render__D3D1x__RenderTargetData };
			static constexpr auto VTABLE{ VTABLE::Scaleform__Render__D3D1x__RenderTargetData };

			// members
			REX::W32::ID3D11RenderTargetView* renderTargetView;  // 20
			REX::W32::ID3D11DepthStencilView* depthStencilView;  // 28
		};
		static_assert(sizeof(RenderTargetData) == 0x30);
	}
}
