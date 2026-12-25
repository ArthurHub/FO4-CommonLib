#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	class BGSHeadPart;
	class BGSTextureSet;
	class BSFaceGenNiNode;
	class BSLightingShaderProperty;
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
			static REL::Relocation<func_t> func{ REL::RelocationID(969238, 2209308) };  // VR: tested
			return func(a_npc);
		}

		/**
		 * The manager, or null before the game has made it.
		 */
		[[nodiscard]] static BSFaceGenManager* GetSingleton()
		{
			static REL::Relocation<BSFaceGenManager**> data{ REL::RelocationID(1472720, 2689027, 1472720, 4796313) };  // VR: checked
			return *data;
		}

		/**
		 * Moves the queued face customizations one step on: starts a build, polls its loads, renders it and puts it on the face.
		 * Once a frame from Main::Swap; it takes the renderer's lock itself. The loading screen's thread passes true, which
		 * 1.10.163 and FO4VR don't read.
		 */
		void UpdatePendingCustomizationTextures(bool a_loadingScreen)
		{
			using func_t = decltype(&BSFaceGenManager::UpdatePendingCustomizationTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(1221878, 2209309) };  // VR: checked
			return func(this, a_loadingScreen);
		}

		/**
		 * ApplyCharGenMorphToHeadPart for every head part of an NPC (the alternate list's, where it uses one).
		 */
		void ApplyCharGenMorphToHead(BSFaceGenNiNode* a_faceNode, TESNPC* a_npc, const BSFixedString& a_morph, float a_value)
		{
			using func_t = decltype(&BSFaceGenManager::ApplyCharGenMorphToHead);
			static REL::Relocation<func_t> func{ REL::RelocationID(840925, 2209302) };  // VR: checked
			return func(this, a_faceNode, a_npc, a_morph, a_value);
		}

		/**
		 * Adds a character generation morph with a weight to one head part's shape under a face node.
		 */
		void ApplyCharGenMorphToHeadPart(BSFaceGenNiNode* a_faceNode, BGSHeadPart* a_headPart, const BSFixedString& a_morph, float a_value)
		{
			using func_t = decltype(&BSFaceGenManager::ApplyCharGenMorphToHeadPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(561286, 2209304) };  // VR: checked
			return func(this, a_faceNode, a_headPart, a_morph, a_value);
		}

		/**
		 * Puts the texture of one slot of a texture set (-1: of all slots) on a head part's property.
		 */
		void OverrideHeadPartTextures(BGSTextureSet* a_textureSet, BSLightingShaderProperty* a_property, std::uint32_t a_slot, bool a_unk4)
		{
			using func_t = decltype(&BSFaceGenManager::OverrideHeadPartTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(1158923, 2209306) };  // VR: checked
			return func(this, a_textureSet, a_property, a_slot, a_unk4);
		}
	};
}
