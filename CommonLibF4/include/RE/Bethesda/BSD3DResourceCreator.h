#pragma once

#include "RE/Bethesda/BSGraphics.h"
#include "RE/Bethesda/BSThread.h"
#include "REX/W32/D3D11.h"

namespace RE
{
	/**
	 * The renderer's resource thread (RendererData::resourceCreator): it makes and copies D3D11 resources for the other
	 * threads, such as a texture's dropped mips (Renderer::TextureDegrade). Its members aren't mapped.
	 */
	class __declspec(novtable) BSD3DResourceCreator :
		public BSThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSD3DResourceCreator };
		static constexpr auto VTABLE{ VTABLE::BSD3DResourceCreator };

		/**
		 * A buffer the resource thread shall make: its size, its kind and what is copied into it. Its fields are not mapped.
		 */
		struct BufferCreationRequest;

		/**
		 * Queues a buffer, whose data is copied, and returns it at once: the resource thread fills it in later.
		 */
		[[nodiscard]] BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest& a_request, void* a_data)
		{
			using func_t = decltype(&BSD3DResourceCreator::AddBufferToCreate);
			static REL::Relocation<func_t> func{ REL::RelocationID(604491, 2277417) };  // VR: tested
			return func(this, a_request, a_data);
		}

		/**
		 * Queues the shader view of a buffer that is made already.
		 */
		void AddSRVToCreate(BSGraphics::Buffer* a_buffer)
		{
			using func_t = decltype(&BSD3DResourceCreator::AddSRVToCreate);
			static REL::Relocation<func_t> func{ REL::RelocationID(788160, 2277422) };  // VR: checked
			return func(this, a_buffer);
		}

		/**
		 * Makes one queued buffer. The resource thread's own.
		 */
		void CreateBufferRequested(BufferCreationRequest& a_request)
		{
			using func_t = decltype(&BSD3DResourceCreator::CreateBufferRequested);
			static REL::Relocation<func_t> func{ REL::VariantID(1579954, 2277441, 0x1DD4050) };  // VR: tested
			return func(this, a_request);
		}

		/**
		 * Makes one queued shader view. The resource thread's own.
		 */
		void CreateSRVRequested(BSGraphics::Texture* a_texture)
		{
			using func_t = decltype(&BSD3DResourceCreator::CreateSRVRequested);
			static REL::Relocation<func_t> func{ REL::VariantID(858265, 2277448, 0x1DD4980) };  // VR: tested
			return func(this, a_texture);
		}

		/**
		 * Copies the data of the buffers that were made and wait for it. Nothing when another thread has the lock.
		 */
		void Flush(REX::W32::ID3D11DeviceContext* a_context)
		{
			using func_t = decltype(&BSD3DResourceCreator::Flush);
			static REL::Relocation<func_t> func{ REL::RelocationID(1210092, 2277436) };  // VR: checked
			return func(this, a_context);
		}

		/**
		 * The frame's part of the work: copies the data of the buffers that were made, waiting for the lock, then what is left of the textures.
		 */
		void FrameUpdate(REX::W32::ID3D11DeviceContext* a_context)
		{
			using func_t = decltype(&BSD3DResourceCreator::FrameUpdate);
			static REL::Relocation<func_t> func{ REL::VariantID(1130247, 2277435, 0x1DD3A90) };  // VR: checked
			return func(this, a_context);
		}

		/**
		 * Lets one queued buffer go. The resource thread's own.
		 */
		void ReleaseBufferRequested(BSGraphics::Buffer* a_buffer)
		{
			using func_t = decltype(&BSD3DResourceCreator::ReleaseBufferRequested);
			static REL::Relocation<func_t> func{ REL::RelocationID(1283253, 2277450) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * Keeps a texture until the graphics card is done with it, then releases it.
		 */
		void AddTextureToRelease(BSGraphics::Texture* a_texture)
		{
			using func_t = decltype(&BSD3DResourceCreator::AddTextureToRelease);
			static REL::Relocation<func_t> func{ REL::RelocationID(639849, 2277429) };  // VR: tested
			return func(this, a_texture);
		}

		/**
		 * Queues a constant buffer that never changes. Returns its record, 0x20 bytes that aren't mapped, at once: the resource thread
		 * fills it in later.
		 */
		[[nodiscard]] void* AddImmutableConstantBufferToCreate(const BufferCreationRequest& a_request, const void* a_data)
		{
			using func_t = decltype(&BSD3DResourceCreator::AddImmutableConstantBufferToCreate);
			static REL::Relocation<func_t> func{ REL::VariantID(497314, 2277418, 0x1DD2DE0) };  // VR: checked
			return func(this, a_request, a_data);
		}

		/**
		 * Keeps a buffer until the graphics card is done with it, then releases it.
		 */
		void AddBufferToRelease(BSGraphics::Buffer* a_buffer)
		{
			using func_t = decltype(&BSD3DResourceCreator::AddBufferToRelease);
			static REL::Relocation<func_t> func{ REL::RelocationID(1278677, 2277426) };  // VR: tested
			return func(this, a_buffer);
		}

		// members (OG 1550816 / VR 0x1DD26D0, the constructor; 0x99180 allocated, VR 0x98CC0)
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte unk50[0x98C70];  // 50
#else
		std::byte unk50[0x99130];  // 50
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSD3DResourceCreator) == 0x98CC0);
#else
	static_assert(sizeof(BSD3DResourceCreator) == 0x99180);
#endif
}
