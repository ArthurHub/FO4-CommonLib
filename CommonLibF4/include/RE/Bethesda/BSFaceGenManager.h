#pragma once

namespace RE
{
	class TESNPC;

	/**
	 * Builds and keeps the heads of NPCs. Its fields are not mapped.
	 */
	class BSFaceGenManager
	{
	public:
		BSFaceGenManager() = delete;
		BSFaceGenManager(const BSFaceGenManager&) = delete;
		BSFaceGenManager& operator=(const BSFaceGenManager&) = delete;

		/**
		 * Whether a_npc's head comes from its precalculated FaceGen files instead of being built from its record.
		 */
		[[nodiscard]] static bool CheckNPCUsesPreCalcFace(TESNPC* a_npc)
		{
			using func_t = decltype(&BSFaceGenManager::CheckNPCUsesPreCalcFace);
			static REL::Relocation<func_t> func{ REL::RelocationID(969238, 2209308) };  // VR: checked
			return func(a_npc);
		}
	};
}
