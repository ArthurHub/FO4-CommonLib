#pragma once

#include "RE/Bethesda/BSThread.h"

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
