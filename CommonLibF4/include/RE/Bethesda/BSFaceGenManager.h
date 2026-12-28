#pragma once

#include "RE/Bethesda/BGSChargenUtils.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSTriShape;
	class NiAVObject;
	class QueuedFile;

	class BGSHeadPart;
	class BGSTextureSet;
	class BSFaceGenNiNode;
	class BSFaceGenPendingHeadData;
	class BSLightingShaderProperty;
	class NiCamera;
	class TESNPC;

	/**
	 * Builds and keeps the heads of NPCs.
	 */
	class BSFaceGenManager
	{
	public:
		/**
		 * One request for an NPC's face textures: they are built, put on the node, and the callback is called.
		 */
		struct PendingCustomizationData
		{
		public:
			// members
			TESNPC*                   npc;                                 // 00
			NiPointer<NiAVObject>     node;                                // 08
			BSFaceGenPendingHeadData* pendingHeadData;                     // 10
			void (*onComplete)(void*);                                     // 18
			void*                                        onCompleteArg;    // 20
			bool                                         refreshBodyTint;  // 28 - the body gets its tint again as well
			bool                                         unk29;            // 29 - UpdateFaceCustomizationTexturesOnScene's last argument
			bool                                         synchronous;      // 2A
			BSTSmartPointer<BSFaceGenUtils::FaceGenData> faceGenData;      // 30
		};
		static_assert(sizeof(PendingCustomizationData) == 0x38);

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
			static REL::Relocation<BSFaceGenManager**> data{ REL::RelocationID(1472720, 2689027, 1472720, 4796313) };  // VR: tested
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
		void OverrideHeadPartTextures(BGSTextureSet* a_textureSet, BSLightingShaderProperty* a_property, std::uint32_t a_slot, bool a_forceDefault)
		{
			using func_t = decltype(&BSFaceGenManager::OverrideHeadPartTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(1158923, 2209306) };  // VR: checked
			return func(this, a_textureSet, a_property, a_slot, a_forceDefault);
		}

		/**
		 * The actor base the character menu shows a woman with. The face functions put it in the place of the player's.
		 */
		[[nodiscard]] static TESNPC* GetFemaleDummyNPC()
		{
			static REL::Relocation<TESNPC**> data{ REL::VariantID(579951, 2692123, 0x5A3C418, 4799415) };  // VR: tested
			return *data;
		}

		/**
		 * The actor base the character menu shows a man with.
		 */
		[[nodiscard]] static TESNPC* GetMaleDummyNPC()
		{
			static REL::Relocation<TESNPC**> data{ REL::VariantID(626647, 2692121, 0x5A3C3E0, 4799413) };  // VR: tested
			return *data;
		}

		/**
		 * The face morphs' strength of each actor base whose intensity isn't 1. 1.10.984 and later don't have it (address
		 * 0 there).
		 */
		[[nodiscard]] static BSTHashMap<TESNPC*, float>& GetMorphIntensities()
		{
			static REL::Relocation<BSTHashMap<TESNPC*, float>*> data{ REL::VariantID(993772, 0, 0x373CCF0), -0x8 };  // VR: tested
			return *data;
		}

		using Callback_t = void(void* a_data);

		/**
		 * Puts a face shape's vertices back to those of its base morph, before morphs are applied again. The first
		 * argument, the manager, isn't read.
		 */
		static void RefreshMeshFromBaseMorphExtraData(void* a_unused, BSTriShape* a_shape)
		{
			using func_t = decltype(&BSFaceGenManager::RefreshMeshFromBaseMorphExtraData);
			static REL::Relocation<func_t> func{ REL::RelocationID(775390, 2209300) };  // VR: checked
			return func(a_unused, a_shape);
		}

		/**
		 * The tint textures of a face are ready: puts them on the head's shapes and calls the caller's callbacks. The
		 * first argument, the manager, isn't read.
		 */
		static void OnFinishUpdateCustomization(void* a_unused, PendingCustomizationData& a_data)
		{
			using func_t = decltype(&BSFaceGenManager::OnFinishUpdateCustomization);
			static REL::Relocation<func_t> func{ REL::RelocationID(1215801, 2209318) };  // VR: checked
			return func(a_unused, a_data);
		}

		/**
		 * Asks for the textures of the face menu's presets.
		 */
		void PreLoadPresetsTextures(const BSTSmartPointer<BSFaceGenUtils::FaceGenData>& a_faceGen, TESNPC* a_npc, BSTArray<TESNPC*>* a_presets, std::uint32_t a_index)
		{
			using func_t = decltype(&BSFaceGenManager::PreLoadPresetsTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(988899, 2209298) };  // VR: checked
			return func(this, a_faceGen, a_npc, a_presets, a_index);
		}

		/**
		 * Queues the making of an NPC's tint textures (skin, make-up, scars) for a head. The callbacks get a_data, one
		 * as it is queued, one when the textures are done.
		 */
		void QueueCustomizationTexturesForNPC(TESNPC* a_npc, NiAVObject* a_head, bool a_updateBodyTint, bool a_initialize, BSFaceGenPendingHeadData* a_pending, Callback_t* a_onQueued, Callback_t* a_onFinish, void* a_data, const BSTSmartPointer<BSFaceGenUtils::FaceGenData>& a_faceGen)
		{
			using func_t = void (*)(BSFaceGenManager*, TESNPC*, NiAVObject*, bool, bool, BSFaceGenPendingHeadData*, Callback_t*, Callback_t*, void*, const BSTSmartPointer<BSFaceGenUtils::FaceGenData>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1336045, 2209317) };  // VR: checked
			return func(this, a_npc, a_head, a_updateBodyTint, a_initialize, a_pending, a_onQueued, a_onFinish, a_data, a_faceGen);
		}

		/**
		 * The same without data of a head that is still loading.
		 */
		void QueueCustomizationTexturesForNPC(TESNPC* a_npc, NiAVObject* a_head, bool a_updateBodyTint, bool a_initialize, Callback_t* a_onDone, Callback_t* a_onCancel, void* a_data, const BSTSmartPointer<BSFaceGenUtils::FaceGenData>& a_faceGen)
		{
			using func_t = void (*)(BSFaceGenManager*, TESNPC*, NiAVObject*, bool, bool, Callback_t*, Callback_t*, void*, const BSTSmartPointer<BSFaceGenUtils::FaceGenData>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(47366, 2209315) };  // VR: checked
			return func(this, a_npc, a_head, a_updateBodyTint, a_initialize, a_onDone, a_onCancel, a_data, a_faceGen);
		}

		/**
		 * Queues the models and textures of an NPC's head parts as children of a loading task. a_priority is an
		 * IO_TASK_PRIORITY. The first argument, the manager, isn't read.
		 */
		static void QueueHeadParts(void* a_unused, TESNPC* a_npc, std::uint32_t a_priority, QueuedFile* a_parent)
		{
			using func_t = decltype(&BSFaceGenManager::QueueHeadParts);
			static REL::Relocation<func_t> func{ REL::RelocationID(1211128, 2209307) };  // VR: checked
			return func(a_unused, a_npc, a_priority, a_parent);
		}

		// members
		std::uint8_t           unk0000;                      // 0000
		bool                   disableCustomFaceGeneration;  // 0001 - bDisableCustomFaceGeneration's value
		std::uint32_t          numActorsAllowedToMorph;      // 0004 - uiNumActorsAllowedToMorph's value
		BSNonReentrantSpinLock overflowLock;                 // 0008 - for overflowQueue
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte messageQueue[0x2F80 - 0x000C];  // 000C - a ring of requests
#else
		std::byte messageQueue[0x3180 - 0x000C];  // 000C - a ring of requests
#endif
		std::byte                                    overflowQueue[0x38];         // 3180, VR 2F80 (200 lower from here on) - requests that found the ring full
		PendingCustomizationData                     current;                     // 31B8 - the request being worked on
		PendingCustomizationData                     next;                        // 31F0
		BSSpinLock                                   pendingCustomizationLock;    // 3228 - held while UpdatePendingCustomizationTextures runs
		void*                                        customizationBuffer;         // 3230 - StartFaceCustomizationGenerationForNPC's scratch buffer
		BSFaceGenUtils::FaceGenData                  faceGenData;                 // 3238 - the textures current is built into
		TESNPC*                                      preloadedNPC;                // 3470 - whose textures preloadedFaceGenData has
		BSTSmartPointer<BSFaceGenUtils::FaceGenData> preloadedFaceGenData;        // 3478
		BSTArray<TESNPC*>                            npcs;                        // 3480 - the presets whose textures are loaded ahead
		std::int32_t                                 presetCursor;                // 3498 - the preset in work, -1 for none
		std::uint32_t                                presetStartIndex;            // 349C
		std::uint32_t                                state;                       // 34A0 - the step current is at, 0 for idle
		bool                                         emotions;                    // 34A4, VR 32A4 - faces show emotions; true when made
		NiCamera*                                    camera;                      // 34A8
		std::byte                                    faceGenModelMap[0x40];       // 34B0 - BSFaceGenModelMap
		bool                                         proceduralEyeBlinking;       // 34F0, VR 32F0 - true when made
		std::int32_t                                 cycleControlID;              // 34F4, VR 32F4
		bool                                         playerIsGeneratingTextures;  // 34F8, VR 32F8
		bool                                         lastRequestWasPlayer;        // 34F9
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(BSFaceGenManager, faceGenData) == 0x3038);
#else
	static_assert(offsetof(BSFaceGenManager, faceGenData) == 0x3238);
#endif
}
