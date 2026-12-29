#pragma once

#include "RE/Bethesda/BSSemaphore.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTempEffect.h"
#include "RE/Bethesda/TESFaction.h"

namespace RE
{
	class Actor;
	class TESForm;
	class TESObjectREFR;

	class BGSArtObject;
	class TESNPC;

	class SyncQueueObj;
	class TESEffectShader;

	class __declspec(novtable) ProcessLists :
		public BSTEventSink<PositionPlayerEvent>,  // 000
		public BSTSingletonSDM<ProcessLists>       // 008
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessLists };
		static constexpr auto VTABLE{ VTABLE::ProcessLists };
		class GetActorsFilter;

		virtual ~ProcessLists();  // 00

		// override
		virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent&, BSTEventSource<PositionPlayerEvent>*) override;  // 01

		[[nodiscard]] static ProcessLists* GetSingleton()
		{
			static REL::Relocation<ProcessLists**> singleton{ REL::RelocationID(1569706, 2688869, 1569706, 4796160) };  // VR: tested
			return *singleton;
		}

		[[nodiscard]] bool AreHostileActorsNear(BSScrapArray<ActorHandle>* a_hostileActorArray)
		{
			using func_t = decltype(&ProcessLists::AreHostileActorsNear);
			static REL::Relocation<func_t> func{ REL::RelocationID(1053584, 2234105) };
			return func(this, a_hostileActorArray);
		}

		// Drops every actor's cached fight reaction, so a faction reaction just changed (TESFaction::SetFactionFightReaction)
		// is read again; Papyrus Faction.SetAlly and SetEnemy call it after setting theirs.
		void ClearCachedFactionFightReactions()
		{
			using func_t = decltype(&ProcessLists::ClearCachedFactionFightReactions);
			static REL::Relocation<func_t> func{ REL::RelocationID(1182099, 2234112) };  // VR: tested
			return func(this);
		}

		/**
		 * Clears what the process lists hold of a_ref as it is destroyed (TESObjectREFR::Predestroy and
		 * Actor::Predestroy call it on the singleton).
		 */
		void ReferDestructorNullOut(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&ProcessLists::ReferDestructorNullOut);
			static REL::Relocation<func_t> func{ REL::RelocationID(401853, 2234045) };  // VR: checked
			return func(this, a_ref);
		}

		// Ends a_actor's combat and the alarm it raised, as Papyrus Actor.StopCombatAlarm does first (with false, before
		// Actor::StopCombat and SetAngryAtPlayer(false)): the combat manager's combat with it stopped, the player's
		// teammates' too where it is the player, the guards arresting it dropped and, unless a_keepAlarm, its alarm ended.
		void StopCombatAndAlarmOnActor(Actor* a_actor, bool a_keepAlarm)
		{
			using func_t = decltype(&ProcessLists::StopCombatAndAlarmOnActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(676054, 2234049) };  // VR: tested
			return func(this, a_actor, a_keepAlarm);
		}

		void UpdateFollowersPackages()
		{
			using func_t = decltype(&ProcessLists::UpdateFollowersPackages);
			static REL::Relocation<func_t> func{ REL::VariantID(1042604, 2234058, 0xF87800) };  // VR: checked
			return func(this);
		}

		bool GetClosestActorWithinRangeOfPoint(const NiPoint3& a_point, float a_radius, NiPointer<Actor>& a_outActor)
		{
			using func_t = decltype(&ProcessLists::GetClosestActorWithinRangeOfPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(1000030, 2234127) };  // VR: tested
			return func(this, a_point, a_radius, a_outActor);
		}

		// Every loaded actor within a_radius of the world point, through the engine, so ProcessLists' own actor
		// arrays are not read.
		void GetActorsWithinRangeOfPoint(const NiPoint3& a_point, float a_radius, BSScrapArray<NiPointer<Actor>>& a_outActors)
		{
			using func_t = decltype(&ProcessLists::GetActorsWithinRangeOfPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(734562, 2234128) };  // VR: tested
			return func(this, a_point, a_radius, a_outActors);
		}

		void ForEachMagicTempEffect(std::function<BSContainer::ForEachResult(BSTempEffect*)> a_callback)
		{
			BSAutoLock locker(magicEffectsLock);

			for (auto& tempEffectPtr : magicEffects) {
				const auto& tempEffect = tempEffectPtr.get();
				if (tempEffect && a_callback(tempEffect) == BSContainer::ForEachResult::kStop) {
					break;
				}
			}
		}

		void ForEachModelEffect(std::function<BSContainer::ForEachResult(ModelReferenceEffect*)> a_callback)
		{
			ForEachMagicTempEffect([a_callback](BSTempEffect* a_tempEffect) {
				const auto modelEffect = a_tempEffect->As<ModelReferenceEffect>();
				if (modelEffect && a_callback(modelEffect) == BSContainer::ForEachResult::kStop) {
					return BSContainer::ForEachResult::kStop;
				}
				return BSContainer::ForEachResult::kContinue;
			});
		}

		void ForEachShaderEffect(std::function<BSContainer::ForEachResult(ShaderReferenceEffect*)> a_callback)
		{
			ForEachMagicTempEffect([a_callback](BSTempEffect* a_tempEffect) {
				const auto shaderEffect = a_tempEffect->As<ShaderReferenceEffect>();
				if (shaderEffect && a_callback(shaderEffect) == BSContainer::ForEachResult::kStop) {
					return BSContainer::ForEachResult::kStop;
				}
				return BSContainer::ForEachResult::kContinue;
			});
		}

		[[nodiscard]] bool IsActorTargetingREFinPackage(const TESObjectREFR* a_actor, PTYPE a_type, bool a_onlyHigh)
		{
			using func_t = decltype(&ProcessLists::IsActorTargetingREFinPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(559542, 2234033) };
			return func(this, a_actor, a_type, a_onlyHigh);
		}

		[[nodiscard]] std::int16_t RequestHighestDetectionLevelAgainstActor(Actor* a_actor, std::uint32_t& a_LOSCount)
		{
			using func_t = decltype(&ProcessLists::RequestHighestDetectionLevelAgainstActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1036693, 2234111) };
			return func(this, a_actor, a_LOSCount);
		}

		/**
		* The process lists' system time clock, in seconds.
		*/
		[[nodiscard]] float GetSystemTimeClock() const
		{
			using func_t = decltype(&ProcessLists::GetSystemTimeClock);
			static REL::Relocation<func_t> func{ REL::RelocationID(689807, 2234046) };  // VR: tested
			return func(this);
		}

		/**
		* Updates the cloth simulation level of detail of one actor.
		*/
		void UpdateClothLOD(Actor& a_actor, float a_distanceSquared, float a_invThreadCount, std::uint32_t& a_count, float& a_timing)
		{
			using func_t = decltype(&ProcessLists::UpdateClothLOD);
			static REL::Relocation<func_t> func{ REL::RelocationID(440241, 2234079) };  // VR: checked
			return func(this, a_actor, a_distanceSquared, a_invThreadCount, a_count, a_timing);
		}

		/**
		 * Ends the effects of a_shader on a reference.
		 */
		void FinishShaderEffect(TESObjectREFR* a_ref, TESEffectShader* a_shader)
		{
			using func_t = decltype(&ProcessLists::FinishShaderEffect);
			static REL::Relocation<func_t> func{ REL::RelocationID(631860, 2234097) };  // VR: tested
			return func(this, a_ref, a_shader);
		}

		/**
		 * The lists' work of a frame: the detection budget, the high actors' targets and greetings and, for an a_delta above 0,
		 * RunActorUpdate of each high actor. The frame's own call gives 0: the actors are updated by jobs after it.
		 */
		void RunActorUpdates(float a_delta, bool a_onlyPackages)
		{
			using func_t = decltype(&ProcessLists::RunActorUpdates);
			static REL::Relocation<func_t> func{ REL::RelocationID(578132, 2234075) };  // VR: checked
			return func(this, a_delta, a_onlyPackages);
		}

		/**
		 * Has a_actor's movement controller process its messages later on, or at once when the queue is full. It takes no lock.
		 */
		void QueueLowMovementMessage(Actor& a_actor)
		{
			using func_t = decltype(&ProcessLists::QueueLowMovementMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1251965, 2234001) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * Puts a_actor on the list of those whose process level is worked out again, with their boolBits telling so. An actor with
		 * no process, or on the list already, is left. It takes the list's own spin lock.
		 */
		void AddActorToTempChangeList(Actor* a_actor)
		{
			using func_t = decltype(&ProcessLists::AddActorToTempChangeList);
			static REL::Relocation<func_t> func{ REL::RelocationID(728064, 2234052) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * The frame's 3D step of a high-process actor: its light level and equipment queue, then the scene graph update that was put
		 * off (Actor::UpdateQueuedScenegraph). The engine runs it as a job of each actor, on the job threads.
		 */
		static void UpdateActorAnimScenegraph(const NiPointer<Actor>& a_actor)
		{
			using func_t = decltype(&ProcessLists::UpdateActorAnimScenegraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(1249435, 2234082) };  // VR: checked
			return func(a_actor);
		}

		/**
		 * Ends the art object effects of a_art on a_target: they play their end and go.
		 */
		void FinishModelEffect(TESObjectREFR* a_target, BGSArtObject* a_art)
		{
			using func_t = decltype(&ProcessLists::FinishModelEffect);
			static REL::Relocation<func_t> func{ REL::RelocationID(618000, 2234098) };  // VR: tested
			return func(this, a_target, a_art);
		}

		/**
		 * The first actor of a_base in high process; an empty handle for none. The code reads a_unk2 on no version.
		 */
		[[nodiscard]] ObjectRefHandle GetActorRefInHigh(TESNPC* a_base, bool a_unk2)
		{
			using func_t = decltype(&ProcessLists::GetActorRefInHigh);
			static REL::Relocation<func_t> func{ REL::RelocationID(1016463, 2234042) };  // VR: tested
			return func(this, a_base, a_unk2);
		}

		/**
		 * Whether an actor has done a crime of a type. a_target, a_witness (who must know of it) and a_crimeNumber
		 * (0xFFFFFFFF for any) narrow it; the actors may be null.
		 */
		[[nodiscard]] bool IsCrimeinGlobalCrimeList(Actor* a_target, Actor* a_criminal, Actor* a_witness, PackageNS::CRIME_TYPE a_type, TESForm* a_unused, std::uint32_t a_crimeNumber)
		{
			using func_t = decltype(&ProcessLists::IsCrimeinGlobalCrimeList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1212647, 2234061) };  // VR: tested
			return func(this, a_target, a_criminal, a_witness, a_type, a_unused, a_crimeNumber);
		}

		/**
		 * For a reference that is deleted: ends the crimes it is the victim or the criminal of, and takes an actor off the lists of
		 * those who know of the others.
		 */
		void NullOutActorInCrimeList(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&ProcessLists::NullOutActorInCrimeList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1071518, 2234041) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * Takes the handles of deleted actors out of the lists. The last handle of a list takes the place of one that goes, so the order changes.
		 */
		void RemoveStaleHandles()
		{
			using func_t = decltype(&ProcessLists::RemoveStaleHandles);
			static REL::Relocation<func_t> func{ REL::RelocationID(1372310, 2233999) };  // VR: tested
			return func(this);
		}

		/**
		 * Moves the actors of high process by a time, in seconds.
		 */
		void UpdateActorsMovementImmediate(float a_delta)
		{
			using func_t = decltype(&ProcessLists::UpdateActorsMovementImmediate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1075994, 2234008) };  // VR: checked
			return func(this, a_delta);
		}

		// members
		BSSemaphore                             movementSyncSema;               // 010
		float                                   crimeUpdateTimer;               // 018
		float                                   removeExcessDeadTimer;          // 01C
		std::int32_t                            numberHighActors;               // 020
		std::int32_t                            numberFullyEnabledHighActors;   // 024
		std::int32_t                            crimeNumber;                    // 028
		ActorHandle                             statdetect;                     // 02C
		bool                                    runDetection;                   // 030
		bool                                    showDetectionStats;             // 031
		bool                                    processHigh;                    // 032
		bool                                    processLow;                     // 033
		bool                                    processMHigh;                   // 034
		bool                                    processMLow;                    // 035
		bool                                    processSche;                    // 036
		bool                                    showSubtitle;                   // 037
		bool                                    updatingLowList;                // 038
		float                                   secondsPassedNoProcess;         // 03C
		BSTArray<ActorHandle>                   highActorHandles;               // 040
		BSTArray<ActorHandle>                   lowActorHandles;                // 058
		BSTArray<ActorHandle>                   middleHighActorHandles;         // 070
		BSTArray<ActorHandle>                   middleLowActorHandles;          // 088
		BSTArray<ActorHandle>*                  allProcesss[4];                 // 0A0
		BSSimpleList<Crime*>*                   globalCrimes[7];                // 0C0
		BSTArray<NiPointer<BSTempEffect>>       globalTempEffects;              // 0F8
		BSSpinLock                              globalEffectsLock;              // 110
		BSTArray<NiPointer<BSTempEffect>>       magicEffects;                   // 118
		BSSpinLock                              magicEffectsLock;               // 130
		BSTArray<NiPointer<BSTempEffect>>       interfaceEffects;               // 138
		BSSpinLock                              interfaceEffectsLock;           // 150
		BSSimpleList<MuzzleFlash*>              referenceMuzzleFlashes;         // 158
		BSTArray<ObjectRefHandle>               tempShouldMoves;                // 168
		BSSimpleList<ActorHandle>               aliveActors;                    // 180
		BSSimpleList<ActorHandle>               idleChatterActors;              // 190
		BSSimpleList<ActorHandle>               randomDialogueActors;           // 1A0
		BSTArray<ActorHandle>                   initPackageLocationsQueue;      // 1B0
		BSSpinLock                              packageLocationsQueueLock;      // 1C8
		BSTArray<ActorHandle>                   initAnimPositionQueue;          // 1D0
		BSTArray<BSTSmartPointer<SyncQueueObj>> syncPositionQueue;              // 1E8
		float                                   playerActionCommentTimer;       // 200
		float                                   playerKnockObjectCommentTimer;  // 204
		std::uint32_t                           currentLowActor;                // 208
		std::uint32_t                           currentMiddleHighActor;         // 20C
		std::uint32_t                           currentMiddleLowActor;          // 210
		bool                                    runSchedules;                   // 214
		bool                                    runMovement;                    // 215
		bool                                    runAnimations;                  // 216
		bool                                    updateActorsInPlayerCell;       // 217
	};
	static_assert(sizeof(ProcessLists) == 0x218);

	// The switch the console's ToggleCombatAI (tcai) flips: true while combat AI runs (the command prints "All Combat
	// AI processing is On" for true). A global, not part of ProcessLists; runDetection is ToggleDetection's.
	[[nodiscard]] inline bool& GetCombatAIEnabled()
	{
		static REL::Relocation<bool*> flag{ REL::RelocationID(1052575, 2663489) };  // VR: tested
		return *flag;
	}

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) ProcessLists::GetActorsFilter
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessLists__GetActorsFilter };
		static constexpr auto VTABLE{ VTABLE::ProcessLists__GetActorsFilter };

		// add
		virtual ~GetActorsFilter();  // 00
		virtual void IsValid();      // 01 - PDB: ActorTargetCheck::IsValid(Actor*)
	};
	static_assert(sizeof(ProcessLists::GetActorsFilter) == 0x8);

	/**
	 * A ProcessLists::GetActorsFilter of the engine's.
	 */
	class __declspec(novtable) ActorTargetCheck :
		public ProcessLists::GetActorsFilter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ActorTargetCheck };
		static constexpr auto VTABLE{ VTABLE::ActorTargetCheck };

		// members
		const NiPoint3* origin;     // 08
		Actor*          caster;     // 10
		bool            ignoreLOS;  // 18
	};
	static_assert(sizeof(ActorTargetCheck) == 0x20);

	/**
	 * Counts the AI's costly steps of a frame against a budget, so that the updates of many actors spread over several
	 * frames.
	 */
	class BGSAIOperationsMeter
	{
	public:
		/**
		 * The meter, or null before the game has started.
		 */
		[[nodiscard]] static BGSAIOperationsMeter* GetSingleton()
		{
			static REL::Relocation<BGSAIOperationsMeter**> singleton{ REL::VariantID(1424821, 2692861, 0x5A62B10, 4800153) };  // VR: tested
			return *singleton;
		}

		/**
		 * Whether this frame's budget has room for one more detection update.
		 */
		[[nodiscard]] bool CheckPermissionForUpdateDetection()
		{
			using func_t = decltype(&BGSAIOperationsMeter::CheckPermissionForUpdateDetection);
			static REL::Relocation<func_t> func{ REL::VariantID(115493, 2209760, 0x691080) };  // VR: tested
			return func(this);
		}

		/**
		 * Zeroes the frame's counters, and raises the limit by one when the last frame refused something.
		 * ProcessLists::RunActorUpdates calls it.
		 */
		void NewFrame()
		{
			using func_t = decltype(&BGSAIOperationsMeter::NewFrame);
			static REL::Relocation<func_t> func{ REL::RelocationID(129252, 2209753) };  // VR: checked
			return func(this);
		}

		// members
		std::uint32_t unk00;                 // 00
		std::uint32_t operations;            // 04
		std::uint32_t operationLimit;        // 08 - one more each frame after one that refused some, else the setting's
		std::uint32_t refused;               // 0C - this frame
		std::uint32_t unk10[2];              // 10
		std::uint32_t mostOperations;        // 18 - in one frame
		std::uint32_t unk1C[4];              // 1C
		std::uint32_t detectionUpdates;      // 2C - this frame
		std::uint32_t detectionUpdateLimit;  // 30
	};

	/**
	 * A crime somebody has seen: who, what, where, the bounty.
	 */
	class Crime
	{
	public:
		/**
		 * Whether the crime is an attack or a murder.
		 */
		[[nodiscard]] bool IsCrimeViolent()
		{
			using func_t = decltype(&Crime::IsCrimeViolent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1048076, 2234960) };  // VR: tested
			return func(this);
		}

		// members
		std::uint32_t         refCount;          // 00
		PackageNS::CRIME_TYPE type;              // 04
		ObjectRefHandle       victim;            // 08 - who was robbed or attacked, or what was trespassed on
		ActorHandle           criminal;          // 0C
		bool                  reported;          // 10
		TESBoundObject*       stolenObject;      // 18
		std::uint32_t         stolenCount;       // 20
		BSTArray<ActorHandle> witnesses;         // 28 - who knows of it
		TESForm*              owner;             // 40 - of what was stolen
		std::uint32_t         crimeNumber;       // 48
		bool                  guardsResponding;  // 4C
		std::uint32_t         crimeStamp;        // 50
		float                 crimeTimeStamp;    // 54
		std::uint32_t         crimeGoldAdded;    // 58 - the bounty
		TESFaction*           crimeFaction;      // 60 - that keeps the bounty
		bool                  cannotRemove;      // 68
		std::uint16_t         commentCount;      // 6A
		std::uint32_t         value;             // 6C - of what was stolen
		float                 weight;            // 70
		bool                  processed;         // 74
		std::uint32_t         crimeDay;          // 78
		BSReadWriteLock       lock;              // 7C
	};
	static_assert(sizeof(Crime) == 0x88);
}
