#pragma once

#include "RE/Bethesda/BSGraphics.h"

namespace RE
{
	namespace ScreenShot
	{
		/**
		 * Writes a render target to the file a_path. A null a_path takes the next free screenshot name, if screenshots are
		 * allowed (bAllowScreenShot), and tells the HUD. The game saves target 63 (VR: 68), after an ImageSpaceManager::Copy to it.
		 */
		inline void TakeScreenShot(const char* a_path, BSGraphics::TextureFileFormat a_format, std::uint32_t a_renderTarget)
		{
			using func_t = decltype(&ScreenShot::TakeScreenShot);
			static REL::Relocation<func_t> func{ REL::RelocationID(919230, 2229158) };  // VR: checked
			return func(a_path, a_format, a_renderTarget);
		}
	}
}
