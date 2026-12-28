#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/TESCondition.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	class TESTopicInfo;

	class Actor;
	class BGSLoadFormBuffer;
	class BGSSaveFormBuffer;
	class BGSScene;
	class TESFile;
	class BGSKeyword;
	class BGSSoundDescriptorForm;
	class BGSSoundOutput;
	class BSInputEnableLayer;
	class TESCondition;
	class TESPackage;
	class TESQuest;
	class TESTopic;

	class __declspec(novtable) BGSSceneAction
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSceneAction };
		static constexpr auto VTABLE{ VTABLE::BGSSceneAction };

		struct STARTSCENEACTIONDATA
		{
			BGSScene*     pScene;
			std::uint16_t sceneStartPhase;
			TESQuest*     parentQuest;
			TESCondition  sceneConditions;
		};

		enum SCENE_ACTION_PLAYER_RESPONSE_TYPE : std::uint32_t
		{
			kPositive = 0,
			kNegative = 1,
			kNeutral = 2,
			kQuestion = 3,
			kTotal = 4,
			kNone
		};

		enum SCENE_ACTION_TYPE : std::uint32_t
		{
			kDialogue = 0,
			kPackage = 1,
			kTimer = 2,
			kPlayerDialogue = 3,
			kStartScene = 4,
			kNPCResponse = 5,
			kRadio = 6,
		};

		enum class Flag
		{
			kPlayerUseDialogueSubtypePositive = 1 << 7,
			kPlayerUseDialogueSubtypeNegative = 1 << 8,
			kPlayerUseDialogueSubtypeNeutral = 1 << 9,
			kUseDialogueSubtype = 1 << 10,
			kPlayerUseDialogueSubtypeQuestion = 1 << 11,
			kFaceTaget = 1 << 15,
			kHeadTrackPlayer = 1 << 17,
			kIngoreForCompletion = 1 << 19,
			kCameraSpeakerTarget = 1 << 21
		};

		enum class Status
		{
			kStopped,
			kRunning,
			kComplete
		};

		virtual ~BGSSceneAction();  // 00

		// add
		virtual bool              Load(TESFile* a_file);                                                // 01 RENAMED: was Unk_01
		virtual void              InitItem(BGSScene* a_scene);                                          // 02 RENAMED: was Unk_02
		virtual void              OnDelete();                                                           // 03 RENAMED: was Unk_03
		virtual void              ClearData();                                                          // 04 RENAMED: was Unk_04
		virtual void              Copy(BGSSceneAction* a_source);                                       // 05 RENAMED: was Unk_05
		virtual bool              QIsLooping(void);                                                     // 06
		virtual bool              QFaceHeadTrackTarget(const BGSScene* scene);                          // 07
		virtual SCENE_ACTION_TYPE GetActionType() const = 0;                                            // 08
		virtual bool              QActionCanEnd();                                                      // 09
		virtual bool              IsPackageActive(BGSScene* scene, TESPackage* package, Actor* actor);  // 0A
		virtual void              LoadGame(BGSScene* a_scene, BGSLoadFormBuffer* a_buffer);             // 0B RENAMED: was Unk_0B
		virtual void              SaveGame(BGSSaveFormBuffer* a_buffer);                                // 0C RENAMED: was Unk_0C
		virtual void              Revert(BGSLoadFormBuffer* a_buffer);                                  // 0D RENAMED: was Unk_0D
		virtual void              InitLoadGame(BGSScene* a_scene, BGSLoadFormBuffer* a_buffer);         // 0E RENAMED: was Unk_0E
		virtual void              Unk_0F(void);                                                         // 0F
		virtual void              Unk_10(void);                                                         // 10
		virtual float             GetActionPercentDone(BGSScene* a_scene);                              // 11 RENAMED: was Unk_11
		virtual void              StartAction(BGSScene* scene);                                         // 12
		virtual void              EndAction(BGSScene* scene);                                           // 13
		virtual void              CleanUpActionActor(BGSScene* a_scene);                                // 14 CHANGED: took no argument
		virtual void              UpdateAction(BGSScene* scene);                                        // 15

		/**
		* A new action of a_type, made the way the scene record's loader makes one; the caller owns it.
		*/
		[[nodiscard]] static BGSSceneAction* CreateAction(SCENE_ACTION_TYPE a_type)
		{
			using func_t = decltype(&BGSSceneAction::CreateAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(172900, 2206939) };  // VR: tested
			return func(a_type);
		}

		// members
		std::uint32_t                      actorID;     // 08
		std::uint16_t                      startPhase;  // 0C
		std::uint16_t                      endPhase;    // 0E
		REX::EnumSet<Flag, std::uint32_t>  flags;       // 10
		REX::EnumSet<Status, std::uint8_t> status;      // 14
		std::uint32_t                      uniqueID;    // 18
	};
	static_assert(sizeof(BGSSceneAction) == 0x20);

	class __declspec(novtable) BGSSceneActionDialogue :
		public BGSSceneAction
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSceneActionDialogue };
		static constexpr auto VTABLE{ VTABLE::BGSSceneActionDialogue };

		// members
		TESTopic*                           topic;                 // 20
		float                               maxLoopTime;           // 28
		float                               minLoopTime;           // 2C
		BSTArray<std::uint32_t>             headTrackTargetA;      // 30
		float                               currentLoopTimer;      // 48
		BGSKeyword*                         pAnimFaceArchType;     // 50
		BGSKeyword*                         pSubtypeKeyword;       // 58
		BGSSoundOutput*                     outputModel;           // 60
		BSTSmartPointer<BSInputEnableLayer> pInputLayer;           // 68
		std::uint32_t                       headTargetValue;       // 74
		float                               headTrackChangeTimer;  // 78
	};
	static_assert(sizeof(BGSSceneActionDialogue) == 0x78);

	class __declspec(novtable) BGSSceneActionConversationBase :
		public BGSSceneAction
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSceneActionConversationBase };
		static constexpr auto VTABLE{ VTABLE::BGSSceneActionConversationBase };

		TESTopic*               responseTopics[4];            // 20
		BGSKeyword*             pResponseSubtypeKeywords[4];  // 40
		BGSSoundOutput*         pOutputModel;                 // 60
		BSTArray<std::uint32_t> headTrackTargetA;             // 68
		std::uint32_t           headTargetValue;              // 80
		float                   headTrackChangeTimer;         // 84
		TESTopic*               currentTopic;                 // 88
	};
	static_assert(sizeof(BGSSceneActionConversationBase) == 0x90);

	class __declspec(novtable) BGSSceneActionPlayerDialogue :
		public BGSSceneActionConversationBase
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSceneActionPlayerDialogue };
		static constexpr auto VTABLE{ VTABLE::BGSSceneActionPlayerDialogue };  // RENAMED: was VTABlE

		std::uint64_t                     dialogueTarget;                  // 90
		TESTopic*                         pNPCResponseTopics[4];           // 98
		BGSKeyword*                       pNPCResponseSubtypeKeywords[4];  // B8
		TESTopic*                         pTopic;                          // D8
		SCENE_ACTION_PLAYER_RESPONSE_TYPE playerInput;                     // E0

		/**
		 * The info the action gives for a response type (kTotal takes playerInput): the player's line where a_target is the
		 * player, else the NPC's answer, from the topics or subtype keywords of that type. Null where none applies.
		 */
		TESTopicInfo* GetCurrentTopicInfo(BGSScene* a_parentScene, TESObjectREFR* a_target, SCENE_ACTION_PLAYER_RESPONSE_TYPE a_type)
		{
			using func_t = decltype(&BGSSceneActionPlayerDialogue::GetCurrentTopicInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(781358, 2196825) };  // VR: tested
			return func(this, a_parentScene, a_target, a_type);
		}

		/**
		 * Resets the speech challenge state of each of the action's four response topics.
		 */
		void ResetSpeechChallengeInfo()
		{
			using func_t = decltype(&BGSSceneActionPlayerDialogue::ResetSpeechChallengeInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1102187, 2196818) };  // VR: checked
			return func(this);
		}
	};
	static_assert(sizeof(BGSSceneActionPlayerDialogue) == 0xE8);

	class __declspec(novtable) BGSSceneActionNPCResponseDialogue :
		public BGSSceneActionConversationBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSceneActionNPCResponseDialogue };
		static constexpr auto VTABLE{ VTABLE::BGSSceneActionNPCResponseDialogue };
	};
	static_assert(sizeof(BGSSceneActionNPCResponseDialogue) == 0x90);

	class __declspec(novtable) BGSSceneActionStartScene :
		public BGSSceneAction
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSceneActionStartScene };
		static constexpr auto VTABLE{ VTABLE::BGSSceneActionStartScene };  // RENAMED: was VTABlE

		BSTArray<STARTSCENEACTIONDATA*> scenesA;              // 20
		BGSScene*                       scene;                // 38
		std::uint16_t                   sceneStartPhase;      // 40
		bool                            endSceneSayGreeting;  // 42
	};
	static_assert(sizeof(BGSSceneActionStartScene) == 0x48);

	class __declspec(novtable) BGSSceneActionTimer :
		public BGSSceneAction
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSceneActionTimer };
		static constexpr auto VTABLE{ VTABLE::BGSSceneActionTimer };  // RENAMED: was VTABlE

		float seconds;         // 20
		float minSeconds;      // 24
		float timer;           // 28
		bool  scriptEndRun;    // 2C
		bool  runEnd;          // 2D
		float currentSeconds;  // 30
	};
	static_assert(sizeof(BGSSceneActionTimer) == 0x38);

	class __declspec(novtable) BGSSceneActionRadio :
		public BGSSceneAction
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSceneActionRadio };
		static constexpr auto VTABLE{ VTABLE::BGSSceneActionRadio };  // RENAMED: was VTABlE

		TESTopic*               topic;           // 20
		BGSSoundDescriptorForm* sound;           // 28
		BGSSoundOutput*         outputModel;     // 30
		BGSKeyword*             subtypeKeyword;  // 38
		BGSSoundDescriptorForm* topicSound;      // 40
		float                   soundDuration;   // 48
		std::uint32_t           soundID;         // 4C
		bool                    soundDone;       // 50
		TESTopic*               currentTopic;    // 58
		float                   failTimer;       // 60
	};
	static_assert(sizeof(BGSSceneActionRadio) == 0x68);

	class __declspec(novtable) BGSSceneActionPackage :
		public BGSSceneAction
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSceneActionPackage };
		static constexpr auto VTABLE{ VTABLE::BGSSceneActionPackage };  // RENAMED: was VTABlE

		std::uint32_t         currentPackIndex;  // 20
		BSTArray<TESPackage*> packages;          // 28
	};
	static_assert(sizeof(BGSSceneActionPackage) == 0x40);

	/**
	 * Puts the color of a speech challenge's difficulty on one of the player's four choices.
	 */
	inline void EvaluateSpeechChallengeText(TESTopicInfo* a_info, std::uint8_t a_index, TESTopicInfo* a_challenge, TESQuest* a_quest)
	{
		using func_t = decltype(&EvaluateSpeechChallengeText);
		static REL::Relocation<func_t> func{ REL::RelocationID(1351129, 2196828) };  // VR: checked
		return func(a_info, a_index, a_challenge, a_quest);
	}
}
