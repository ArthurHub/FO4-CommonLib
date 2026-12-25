#pragma once

#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	/**
	 * The engine's grass: one object, made at start-up. Only the fields up to 81 are known, so the class can't be made or
	 * copied here, and has no size check.
	 */
	class BGSGrassManager
	{
	public:
		BGSGrassManager() = delete;
		BGSGrassManager(const BGSGrassManager&) = delete;
		BGSGrassManager& operator=(const BGSGrassManager&) = delete;

		/**
		 * Null until the start-up makes it.
		 */
		[[nodiscard]] static BGSGrassManager* GetSingleton()
		{
			static REL::Relocation<BGSGrassManager**> singleton{ REL::RelocationID(347939, 2689083, 347939, 4796369) };  // VR: checked
			return *singleton;
		}

		/**
		 * Sets enabled. true counts only while bDrawShaderGrass:Grass is on and fGrassStartFadeDistance:Grass is at least 0.5
		 * above fGrassMinStartFadeDistance:Grass, else it is false too. The console's ToggleGrass also hides grassNode, and
		 * loads or removes the cells' grass.
		 */
		void SetEnabled(bool a_enabled)
		{
			using func_t = decltype(&BGSGrassManager::SetEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(331518, 2193861) };  // VR: checked
			return func(this, a_enabled);
		}

		// members (the same on every runtime)
		std::byte         unk00[0x60];  // 00
		NiPointer<NiNode> grassNode;    // 60 - the node ToggleGrass hides (its culled flag says whether grass is shown)
		std::byte         unk68[0x18];  // 68
		bool              enabled;      // 80 - see SetEnabled
	};
	static_assert(offsetof(BGSGrassManager, grassNode) == 0x60);
	static_assert(offsetof(BGSGrassManager, enabled) == 0x80);
}
