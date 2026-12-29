#pragma once

#include "RE/Bethesda/BGSCharacterMorph.h"
#include "RE/Bethesda/BGSCharacterTint.h"
#include "RE/Bethesda/BGSHeadPart.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSModelDB.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTexture.h"

namespace RE
{
	enum class SEX : std::uint32_t;
	class BSGeometry;

	class Actor;
	class BGSHeadPart;
	class BSFaceGenNiNode;
	class TESObjectREFR;
	class NiAVObject;
	class NiColorA;

	/**
	 * The event the looks menu sends to its BSTEventSink<LooksMenuEvent> sinks (GameScript::MenuEventHandler).
	 */
	class LooksMenuEvent
	{
	public:
		enum class EventType;

		// members
		EventType type;  // 0
	};
	static_assert(sizeof(LooksMenuEvent) == 0x4);

	class Actor;
	class BGSColorForm;
	class BGSTextureSet;
	class BSInputEnableLayer;
	class ChargenCharacterUpdateEvent;
	class TESNPC;

	namespace BSFaceGenUtils
	{
		// The face customization textures of an NPC being edited, made by BSFaceGenManager.
		class FaceGenData :
			public BSIntrusiveRefCounted  // 000
		{
		public:
			F4_HEAP_REDEFINE_NEW(FaceGenData);

			FaceGenData() = default;
			FaceGenData(const FaceGenData&) = delete;

			/**
			 * The engine's destructor also lets hairLookupTexture's handle go.
			 */
			~FaceGenData()
			{
				dtor();
				stl::memzero(this);
			}

			FaceGenData& operator=(const FaceGenData&) = delete;

			/**
			 * Lets the textures go and zeroes the counters.
			 */
			void Reset()
			{
				using func_t = decltype(&FaceGenData::Reset);
				static REL::Relocation<func_t> func{ REL::RelocationID(706094, 2209499) };  // VR: tested
				return func(this);
			}

			// members
			NiPointer<NiTexture> textures[4];                       // 008 - BSTextureArray::StaticTextureIndexed
			std::byte            hairLookupTexture[0x30 - 0x28]{};  // 028 - BSResource::RHandleType
			std::uint32_t        layerCount;                        // 030
			std::uint32_t        lru[128];                          // 034
			std::uint32_t        stamp;                             // 234

		private:
			void dtor()
			{
				using func_t = decltype(&FaceGenData::dtor);
				static REL::Relocation<func_t> func{ REL::RelocationID(481807, 2209337) };  // VR: checked
				return func(this);
			}
		};
		static_assert(sizeof(FaceGenData) == 0x238);

		/**
		 * Builds a_npc's face customization textures from a_tints into a_data at once: it starts the build, waits for the
		 * textures to load (a Sleep loop, no timeout) and renders them. With a null a_data it builds into a FaceGenData of
		 * its own and releases it. a_forceMaxLayers is StartFaceCustomizationGenerationForNPC's.
		 */
		inline bool GenerateFaceCustomizationForNPC(TESNPC& a_npc, BSTArray<BGSCharacterTint::Entry*>& a_tints, FaceGenData* a_data, bool a_forceMaxLayers)
		{
			using func_t = decltype(&GenerateFaceCustomizationForNPC);
			static REL::Relocation<func_t> func{ REL::RelocationID(1198179, 2209523) };  // VR: tested
			return func(a_npc, a_tints, a_data, a_forceMaxLayers);
		}

		/**
		 * Starts building a_npc's face customization textures from a_tints into a_data (its stamp goes up by one) and says
		 * whether it did. a_customizationBuffer is the build's scratch buffer (0x1400 bytes, 8-aligned) the render step reads; both callers
		 * pass 0 for a_loadingPriority. With a_forceMaxLayers the texture arrays get 128 layers in place of as many as the face has.
		 */
		inline bool StartFaceCustomizationGenerationForNPC(TESNPC& a_npc, BSTArray<BGSCharacterTint::Entry*>& a_tints, FaceGenData& a_data, void* a_customizationBuffer, std::uint32_t a_loadingPriority, bool a_forceMaxLayers)
		{
			using func_t = decltype(&StartFaceCustomizationGenerationForNPC);
			static REL::Relocation<func_t> func{ REL::RelocationID(1436335, 2209525) };  // VR: tested
			return func(a_npc, a_tints, a_data, a_customizationBuffer, a_loadingPriority, a_forceMaxLayers);
		}

		/**
		 * Writes a_color as the tint of every skin-tinted geometry under a_root (BSLightingShaderMaterialSkinTint).
		 */
		inline void UpdateBodyTintColorsOnScene(NiAVObject* a_root, NiColorA& a_color)
		{
			using func_t = decltype(&UpdateBodyTintColorsOnScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(49935, 2209540) };  // VR: tested
			return func(a_root, a_color);
		}

		/**
		 * Puts a_npc's face customization textures on the face geometry under a_root.
		 */
		inline void UpdateFaceCustomizationTexturesOnScene(NiAVObject* a_root, TESNPC* a_npc, bool a_unk3, bool a_unk4)
		{
			using func_t = decltype(&UpdateFaceCustomizationTexturesOnScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(927505, 2209541) };  // VR: checked
			return func(a_root, a_npc, a_unk3, a_unk4);
		}

		/**
		 * Tints the skin under a_root with the player's blended skin tone.
		 */
		inline void ApplyBlendedSkinTintToObject(NiAVObject* a_root)
		{
			using func_t = decltype(&ApplyBlendedSkinTintToObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(724640, 2209549) };  // VR: tested
			return func(a_root);
		}

		/**
		 * Gives a loaded head part's shape its material: the tints, the skin's texture set and the face customization, which is
		 * queued. a_pending (a customization of the character editor's) may be null.
		 */
		inline void PrepareHeadPartForShaders(BSFaceGenNiNode* a_faceNode, BGSHeadPart* a_headPart, TESNPC* a_npc, void* a_pending)
		{
			using func_t = decltype(&PrepareHeadPartForShaders);
			static REL::Relocation<func_t> func{ REL::RelocationID(1434907, 2209538) };  // VR: checked
			return func(a_faceNode, a_headPart, a_npc, a_pending);
		}

		/**
		 * Puts a head part and its extra parts on a loaded actor's face, without changing the NPC.
		 */
		inline void AddHeadPartOnActor(Actor* a_actor, BGSHeadPart* a_headPart)
		{
			using func_t = decltype(&AddHeadPartOnActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(913780, 2209545) };  // VR: tested
			return func(a_actor, a_headPart);
		}

		/**
		 * Takes a head part off a loaded actor's face, without changing the NPC.
		 */
		inline void RemoveHeadPartOnActor(Actor* a_actor, BGSHeadPart* a_headPart)
		{
			using func_t = decltype(&RemoveHeadPartOnActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1511806, 2209546) };  // VR: tested
			return func(a_actor, a_headPart);
		}

		/**
		 * Highlights an actor's hair and beard as the character editor does. RemoveHairHighlight ends it.
		 */
		inline void HighlightHair(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&HighlightHair);
			static REL::Relocation<func_t> func{ REL::RelocationID(410768, 2209554) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * Ends HighlightHair.
		 */
		inline void RemoveHairHighlight(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&RemoveHairHighlight);
			static REL::Relocation<func_t> func{ REL::RelocationID(611347, 2209552) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * The size of the scratch buffer StartFaceCustomizationGenerationForNPC and RenderFaceCustomizationTextures take.
		 */
		[[nodiscard]] inline std::uint32_t QCustomizationBufferSize()
		{
			using func_t = decltype(&QCustomizationBufferSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(997515, 2209524) };  // VR: checked
			return func();
		}

		/**
		 * Whether the textures a started build waits for are loaded. Asking keeps their loads going.
		 */
		[[nodiscard]] inline bool PollFaceCustomizationLoads(FaceGenData& a_data)
		{
			using func_t = decltype(&PollFaceCustomizationLoads);
			static REL::Relocation<func_t> func{ REL::RelocationID(114103, 2209526) };  // VR: tested
			return func(a_data);
		}

		/**
		 * Draws a build whose textures are loaded into its own textures, with the buffer it was started with. For the thread that
		 * holds the renderer.
		 */
		inline void RenderFaceCustomizationTextures(FaceGenData& a_data, void* a_buffer)
		{
			using func_t = decltype(&RenderFaceCustomizationTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(459377, 2209527) };  // VR: checked
			return func(a_data, a_buffer);
		}

		/**
		 * Gives the face meshes under a node the textures the face menu has painted.
		 */
		struct UpdateFaceCustomizationTexturesFunctor
		{
		public:
			/**
			 * Gives one mesh its diffuse, normal and gloss textures from the menu's render targets, when it is a face. The
			 * engine's operator().
			 */
			[[nodiscard]] std::int32_t Apply(BSGeometry* a_geometry)
			{
				using func_t = decltype(&UpdateFaceCustomizationTexturesFunctor::Apply);
				static REL::Relocation<func_t> func{ REL::VariantID(308794, 2209592, 0x681A80) };  // VR: checked
				return func(this, a_geometry);
			}

			// members
			TESNPC* npc;                         // 00
			bool    forceNewTextures;            // 08
			bool    updateTextureFilenamesOnly;  // 09
		};

		/**
		 * Makes an NPC's head: from its file when the game may use it, else from its head parts. Nothing for a race
		 * without heads.
		 */
		inline void CreateHeadHelper(TESNPC* a_npc, NiPointer<BSFaceGenNiNode>& a_head, void* a_handle, bool a_unk4, bool a_unk5, void* a_unk6)
		{
			using func_t = decltype(&CreateHeadHelper);
			static REL::Relocation<func_t> func{ REL::RelocationID(159356, 2209355) };  // VR: tested
			return func(a_npc, a_head, a_handle, a_unk4, a_unk5, a_unk6);
		}

		/**
		 * Gives the skin under a node the NPC's body color.
		 */
		inline void UpdateBodyTintHelper(TESNPC* a_npc, NiAVObject* a_root)
		{
			using func_t = decltype(&UpdateBodyTintHelper);
			static REL::Relocation<func_t> func{ REL::RelocationID(825803, 2209372) };  // VR: checked
			return func(a_npc, a_root);
		}

		/**
		 * The region of the face a ray hits, which the face menu's cursor points at: a_region is read out of a_mask, a
		 * square of a_maskSize by the texture's coordinates. The result says what kind of shape was hit.
		 */
		[[nodiscard]] inline std::uint32_t PickFaceRegion(TESObjectREFR* a_ref, const NiPoint3& a_origin, const NiPoint3& a_direction, std::uint32_t& a_region, BSTArray<std::uint8_t>& a_mask, std::uint32_t a_maskSize, bool a_pickHair)
		{
			using func_t = decltype(&PickFaceRegion);
			static REL::Relocation<func_t> func{ REL::RelocationID(803970, 2209550) };  // VR: checked
			return func(a_ref, a_origin, a_direction, a_region, a_mask, a_maskSize, a_pickHair);
		}

		/**
		 * Morphs a head part's shape to an NPC's face and attaches it to the head.
		 */
		inline void PrepareHeadPart(BSFaceGenNiNode* a_head, BGSHeadPart* a_part, TESNPC* a_npc, bool a_chargen)
		{
			using func_t = decltype(&PrepareHeadPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(840416, 2209534) };  // VR: tested
			return func(a_head, a_part, a_npc, a_chargen);
		}

		/**
		 * Makes the head of an NPC from its baked model, whose handle a_handle holds. False when there is none.
		 */
		[[nodiscard]] inline bool BuildHeadNodeForNPC(TESNPC* a_npc, NiPointer<BSFaceGenNiNode>& a_head, ModelDBHandle& a_handle)
		{
			using func_t = decltype(&BuildHeadNodeForNPC);
			static REL::Relocation<func_t> func{ REL::RelocationID(615787, 2209533) };  // VR: tested
			return func(a_npc, a_head, a_handle);
		}

		/**
		 * The path of an NPC's baked face texture: Textures\\Actors\\Character\\FaceCustomization\\<plugin>\\<ID>_d,
		 * _msn or _s for the types 0, 1 and 7. The name is ours.
		 */
		[[nodiscard]] inline bool GetFaceCustomizationTextureFileName(TESNPC* a_npc, char* a_path, std::uint32_t a_size, std::uint32_t a_type)
		{
			using func_t = decltype(&GetFaceCustomizationTextureFileName);
			static REL::Relocation<func_t> func{ REL::VariantID(1464710, 2207434, 0x5A02D0) };  // VR: checked
			return func(a_npc, a_path, a_size, a_type);
		}
	}

	namespace NonMorphFaceManagement
	{
		// A handle to an actor's face animation that isn't done with morphs; HighProcessData keeps one.
		class InstanceData
		{
		public:
			// members
			void* instanceData;  // 00
		};
		static_assert(sizeof(InstanceData) == 0x8);
	}

	// The character editor's state, for the NPC LooksMenu edits: its presets, the regions of the face and their
	// sliders, and the undo points. LooksMenu makes one as it opens.
	class BGSChargenUtils :
		public BSTEventSource<ChargenCharacterUpdateEvent>  // 000
	{
	public:
		enum class EditMode;
		enum class UndoType;

		struct AxisRemappingData
		{
		public:
			// members
			std::int32_t axisMap[6];  // 00
		};
		static_assert(sizeof(AxisRemappingData) == 0x18);

		struct UndoData
		{
		public:
			struct Vec3
			{
			public:
				// members
				float x;  // 00
				float y;  // 04
				float z;  // 08
			};
			static_assert(sizeof(Vec3) == 0x0C);

			struct Transform
			{
			public:
				// members
				Vec3  pos;    // 00
				Vec3  rot;    // 0C
				float scale;  // 18
			};
			static_assert(sizeof(Transform) == 0x1C);

			// members
			UndoType      type;             // 00
			std::uint32_t targetID;         // 04
			float         featureModifier;  // 08
			union
			{
				Vec3          weight;
				Transform     transform;
				std::uint32_t featureIndex;
			};                                                   // 0C
			BGSCharacterTint::Entries        tintEntries;        // 28
			BSTHashMap<std::uint32_t, float> morphSliderValues;  // 40
		};
		static_assert(sizeof(UndoData) == 0x70);

		/**
		 * Copies a character preset (characterPresets' index) onto the edited NPC and sets lastCharacterPreset; the
		 * change shows at the next update (needsFullUpdate).
		 */
		void CopyFromCharacterPreset(std::uint32_t a_presetIndex)
		{
			using func_t = decltype(&BGSChargenUtils::CopyFromCharacterPreset);
			static REL::Relocation<func_t> func{ REL::RelocationID(257228, 2227269) };  // VR: tested
			return func(this, a_presetIndex);
		}

		/**
		 * The editor of the character the LooksMenu edits now: the game keeps two (VR and flat alike) and an index into
		 * them, which every LooksMenu function reads. Null before a LooksMenu has made one.
		 */
		[[nodiscard]] static BGSChargenUtils* GetCurrent()
		{
			static REL::Relocation<BGSChargenUtils**> editors{ REL::RelocationID(933771, 2696603, 933771, 4803944) };  // VR: tested
			static REL::Relocation<std::uint32_t*>    index{ REL::RelocationID(229165, 2696597, 229165, 4803938) };    // VR: tested
			return editors.get()[*index];
		}

		/**
		 * Sets the edited NPC's body weights (thin, muscular, large), which show at the next update.
		 */
		void SetWeight(const NiPoint3& a_weight)
		{
			using func_t = decltype(&BGSChargenUtils::SetWeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(243433, 2227273) };  // VR: tested
			return func(this, a_weight);
		}

		/**
		 * Gives the edited NPC the head part at a_index of headParts[a_type] in place of the one of that type; past the end, none.
		 */
		void SetHeadPart(BGSHeadPart::HeadPartType a_type, std::uint32_t a_index)
		{
			using func_t = decltype(&BGSChargenUtils::SetHeadPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(39956, 2227288) };  // VR: tested
			return func(this, a_type, a_index);
		}

		/**
		 * Gives the edited NPC the skin of a_index in complexions; nothing past the end.
		 */
		void SetComplexion(std::uint32_t a_index)
		{
			using func_t = decltype(&BGSChargenUtils::SetComplexion);
			static REL::Relocation<func_t> func{ REL::VariantID(319852, 2227285, 0xCF4B40) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * Sets how much of a preset of a face region (a bone region's ID) the edited NPC has, from 0 to 1.
		 */
		void SetFacialMorphPresetValue(std::uint32_t a_region, std::uint32_t a_preset, float a_value)
		{
			using func_t = decltype(&BGSChargenUtils::SetFacialMorphPresetValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(44655, 2227308) };  // VR: tested
			return func(this, a_region, a_preset, a_value);
		}

		/**
		 * What the character generation is opened for. Its values are not mapped.
		 */
		enum class EditMode : std::uint32_t;

		/**
		 * Makes the NPC in the face menu the other sex, with the default head parts of its race. Nothing when it is
		 * that already.
		 */
		void ChangeSex(SEX a_sex)
		{
			using func_t = decltype(&BGSChargenUtils::ChangeSex);
			static REL::Relocation<func_t> func{ REL::VariantID(723837, 2227266, 0xCF3FD0) };  // VR: checked
			return func(this, a_sex);
		}

		/**
		 * The place in the weight triangle of the face menu for thin, muscular and large weights.
		 */
		[[nodiscard]] static bool ConvertWeightToTriangleCoord(NiPoint2& a_coord, const NiPoint3& a_weight)
		{
			using func_t = decltype(&BGSChargenUtils::ConvertWeightToTriangleCoord);
			static REL::Relocation<func_t> func{ REL::RelocationID(1345474, 0) };  // VR: tested
			return func(a_coord, a_weight);
		}

		/**
		 * One frame of the character generation: the edited actor's camera, light and queued changes.
		 */
		void DoUpdate()
		{
			using func_t = decltype(&BGSChargenUtils::DoUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(32312, 2227340) };  // VR: checked
			return func(this);
		}

		/**
		 * Opens the character generation for a reference.
		 */
		void Initialize(TESObjectREFR* a_ref, EditMode a_mode)
		{
			using func_t = decltype(&BGSChargenUtils::Initialize);
			static REL::Relocation<func_t> func{ REL::RelocationID(891619, 2227262) };  // VR: checked
			return func(this, a_ref, a_mode);
		}

		// members
		Actor*                                                                            targetActor;                                                // 058
		TESNPC*                                                                           targetNPC;                                                  // 060
		TESNPC*                                                                           cacheNPC;                                                   // 068
		const BSTArray<TESNPC*>*                                                          characterPresets;                                           // 070
		BSTArray<BGSColorForm*>                                                           hairColors;                                                 // 078
		const BSTArray<BGSTextureSet*>*                                                   complexions;                                                // 090
		BSTArray<BGSHeadPart*>                                                            headParts[10];                                              // 098
		BSTHashMap<std::uint32_t, AxisRemappingData>                                      facialBoneRegionAxisRemapping;                              // 188
		BSTHashMap<std::uint32_t, std::uint32_t>                                          textureValueToFacialBoneRegionMap;                          // 1B8
		BSTHashMap<std::uint32_t, std::int32_t>                                           sliderAxisMapping;                                          // 1E8
		BSTHashMap<std::uint32_t, const BGSCharacterMorph::Group*>                        regionIDToMorphGroupMap;                                    // 218
		BSTHashMap<std::uint32_t, const BGSCharacterTint::Template::Group*>               regionIDToTintGroupMap;                                     // 248
		BSTHashMap<BGSHeadPart::HeadPartType, std::uint32_t>                              headPartTypeToRegionIDMap;                                  // 278
		BSTHashMap<std::uint32_t, LooksMenuEvent::EventType>                              regionIDToEventTypeMap;                                     // 2A8
		BSTArray<const BGSCharacterMorph::Group*>                                         morphGroups;                                                // 2D8
		BSTHashMap<const BGSCharacterMorph::Group*, BSTArray<BGSCharacterMorph::Preset>*> morphPresets;                                               // 2F0
		BSTArray<const BGSCharacterTint::Template::Group*>                                facePartCustomizationGroups;                                // 320
		BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*>*>                     facePartCustomizationGroupEntries;                          // 338
		const BGSCharacterTint::Template::Palette*                                        skinToneCustomizationPalette;                               // 350
		BSTArray<const BGSCharacterTint::Template::Group*>                                faceExtraGroups;                                            // 358
		BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*>*>                     faceExtraEntries;                                           // 370
		std::uint32_t                                                                     tempFaceExtra;                                              // 388
		UndoData                                                                          undoData;                                                   // 390
		UndoData                                                                          saveData;                                                   // 400
		UndoData                                                                          detailUndoData;                                             // 470
		BSTHashMap<BSFixedString, float>                                                  morphSliderDeltas;                                          // 4E0
		std::uint32_t                                                                     lastCharacterPreset;                                        // 510
		bool                                                                              needsCustomizationUpdate;                                   // 514
		bool                                                                              needsFaceUpdate;                                            // 515
		bool                                                                              needsBodyUpdate;                                            // 516
		bool                                                                              needsMorphUpdate;                                           // 517
		bool                                                                              needsFullUpdate;                                            // 518
		bool                                                                              playableOnly;                                               // 519
		std::byte                                                                         pad51A[0x520 - 0x51A];                                      // 51A
		std::byte                                                                         characterCustomizationTextureArraysHandles[0x540 - 0x520];  // 520 - BSResource::RHandleType[4]
		BSTSmartPointer<BSFaceGenUtils::FaceGenData>                                      customizationData;                                          // 540
	};
	static_assert(sizeof(BGSChargenUtils) == 0x548);
	static_assert(offsetof(BGSChargenUtils, characterCustomizationTextureArraysHandles) == 0x520);

	// The character editor (the mirror, the surgeon, the barber). Only its first members are known.
	class __declspec(novtable) LooksMenu :
		public GameMenuBase,                              // 000
		public BSTEventSink<ChargenCharacterUpdateEvent>  // 0E0
	{
	public:
		static constexpr auto RTTI{ RTTI::LooksMenu };
		static constexpr auto VTABLE{ VTABLE::LooksMenu };
		static constexpr auto MENU_NAME{ "LooksMenu"sv };

		// Sets up the menu's bone regions from its movie.
		void InitializeBoneRegions()
		{
			using func_t = decltype(&LooksMenu::InitializeBoneRegions);
			static REL::Relocation<func_t> func{ REL::RelocationID(513878, 2223356) };  // VR: tested
			return func(this);
		}

		/**
		 * SetHeadPart of the current editor, kept for later while the face still loads. False when a_index is the part's already.
		 */
		bool ChangeHeadPart(BGSHeadPart::HeadPartType a_type, std::uint32_t a_index)
		{
			using func_t = decltype(&LooksMenu::ChangeHeadPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(1520095, 2223357) };  // VR: tested
			return func(this, a_type, a_index);
		}

		/**
		 * SetFacialMorphPresetValue of the current editor for its chosen preset, kept for later while the face still loads.
		 */
		void ChangePresetIntensity(std::uint32_t a_region, float a_value)
		{
			using func_t = decltype(&LooksMenu::ChangePresetIntensity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1240279, 2223358) };  // VR: tested
			return func(this, a_region, a_value);
		}

		/**
		 * Turns the camera round the body by a_delta of its whole way, which goes from 0 to 1. The game's function works on
		 * the menu's global actor and doesn't read the menu it is called on.
		 */
		void MoveAroundBody(float a_delta)
		{
			using func_t = decltype(&LooksMenu::MoveAroundBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(639497, 2223361) };  // VR: verified
			return func(this, a_delta);
		}

		/**
		 * Turns the edited character's head by the two angles. VR has no such function.
		 */
		void MoveHead(float a_yaw, float a_pitch)
		{
			using func_t = decltype(&LooksMenu::MoveHead);
			static REL::Relocation<func_t> func{ REL::VariantID(1423371, 2223362, 0) };  // VR: broken (VR has none)
			return func(this, a_yaw, a_pitch);
		}

		/**
		 * Moves the face menu's sculpting cursor to a place on the screen, kept inside its margin. 1.11.240's takes
		 * one argument more: it is not bound there.
		 */
		void MoveSculptCursor(float a_x, float a_y)
		{
			using func_t = decltype(&LooksMenu::MoveSculptCursor);
			static REL::Relocation<func_t> func{ REL::RelocationID(187054, 2223363, 187054, 0) };  // VR: checked
			return func(this, a_x, a_y);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool unkE8;  // VR 0E8 - false when made
#endif
		BSTSmartPointer<BSInputEnableLayer> inputLayer;                   // 0E8, VR 0F0
		LooksInputRepeatHandler             inputRepeatHandler;           // 0F0, VR 0F8
		void*                               bracketExtents;               // 138, VR 140 - std::unique_ptr<BSGFxShaderFXTarget>
		std::byte                           facePickMask[0x150 - 0x140];  // 140, VR 148
		std::uint32_t                       currentRegionID;              // 150, VR 158
		std::uint32_t                       lastRegionID;                 // 154, VR 15C
		struct QueuedPresetIntensity
		{
		public:
			// members
			std::uint32_t region;     // 00 - the face region, -1 for none
			float         intensity;  // 04
		};
		QueuedPresetIntensity                                queuedPresetIntensityChange[2];  // 158, VR 160
		BSTHashMap<BGSHeadPart::HeadPartType, std::uint32_t> queuedHeadPartChange[2];         // 168
		std::uint32_t                                        queuedEyeColorChange[2];         // 1C8 - the eyes head part's index, -1 for none
		std::uint32_t                                        queuedHairColorChange[2];        // 1D0 - the index, -1 for none
		std::uint32_t                                        queuedSkinColorChange[2];        // 1D8 - the index, -1 for none
		std::uint32_t                                        queuedSave[2];                   // 1E0 - the undo step to store: its type (8 for none) and value
		NiPointer<TESObjectREFR>                             lookTarget;                      // 1E8
		NiPointer<TESObjectREFR>                             mirrorTarget;                    // 1F0
		std::int64_t                                         lastFaceUpdateTime;              // 1F8
		float                                                lookAtOnGain;                    // 200
		bool                                                 dirtyArray[2];                   // 204
		bool                                                 changesCanceled;                 // 206
		bool                                                 queueHeadtracking;               // 207
		bool                                                 motionBlurActive;                // 208
		bool                                                 leftMouseDrag;                   // 209
		bool                                                 rightMouseDrag;                  // 20A
		float                                                oldMousePosition[2];             // 20C
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(LooksMenu) == 0x220);
#else
	static_assert(sizeof(LooksMenu) == 0x218);
#endif
}
