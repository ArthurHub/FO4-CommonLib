#pragma once

#include "RE/Bethesda/BSInputEventSingleUser.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/DetectionListener.h"
#include "RE/Bethesda/ReferenceEffectController.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	class Hazard;
	class NiLight;
	class Script;
	class ScriptLocals;
	class SummonPlacementEffect;

	class Actor;
	class ActiveEffect;
	class ActorCause;
	class ActorValueInfo;
	class EffectItem;
	class MagicItem;
	class MagicTarget;
	class MenuModeChangeEvent;
	class MenuOpenCloseEvent;
	class ReferenceEffect;
	class TESForm;
	class TESObjectREFR;

	struct ActorInventoryEvent;

	namespace MagicSystem
	{
		enum class CastingSource;
	}

	class __declspec(novtable) ActiveEffect :
		public BSIntrusiveRefCounted
	{
	public:
		static constexpr auto RTTI{ RTTI::ActiveEffect };
		static constexpr auto VTABLE{ VTABLE::ActiveEffect };
		class ForEachHitEffectVisitor;
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kActiveEffect };

		enum class Flags : std::uint32_t
		{
			kNone = 0,
			kNoHitShader = 1U << 1,
			kNoHitEffectArt = 1U << 2,
			kNoInitialFlare = 1U << 4,
			kApplyingHitEffects = 1U << 5,
			kApplyingSounds = 1U << 6,
			kHasConditions = 1U << 7,
			kRecover = 1U << 9,
			kDualCasted = 1U << 12,
			kInactive = 1U << 15,
			kAppliedEffects = 1U << 16,
			kRemovedEffects = 1U << 17,
			kDispelled = 1U << 18,
			kWornOff = 1U << 31
		};

		enum class ConditionStatus : std::uint32_t
		{
			kNotAvailable = static_cast<std::underlying_type_t<ConditionStatus>>(-1),
			kFalse = 0,
			kTrue = 1
		};

		virtual ~ActiveEffect();  // 00

		// add
		virtual void  AdjustForPerks(Actor* a_caster, MagicTarget* a_target);  // 01
		virtual void  OnAdd(MagicTarget* a_target);                            // 02
		virtual void  OnRemove();                                              // 03 - PDB: PeakValueModifierEffect::OnRemove(void)
		virtual void  GetVisualsTarget();                                      // 04 - PDB: CommandEffect::GetVisualsTarget(void)
		virtual void  Update();                                                // 05 - PDB: ValueModifierEffect::Update(float)
		virtual void  EvaluateConditions(float a_arg1, bool a_arg2);           // 06
		virtual void  EvaluateActiveStatus(float a_arg1, bool a_arg2);         // 07
		virtual bool  IsCausingHealthDamage();                                 // 08
		virtual bool  IsCausingRadDamage();                                    // 09
		virtual void  Unk_0A();                                                // 0A
		virtual void  SaveGame(BGSSaveFormBuffer* a_buffer);                   // 0B
		virtual void  LoadGame(BGSLoadFormBuffer* a_buffer);                   // 0C
		virtual void  FinishLoadGame(BGSLoadFormBuffer* a_buffer);             // 0D
		virtual void  Revert(BGSLoadFormBuffer* a_buffer);                     // 0E
		virtual void  Compare(ActiveEffect* a_other);                          // 0F
		virtual void  Unk_10();                                                // 10
		virtual void  SwitchAttachedRoot();                                    // 11 - PDB: LightEffect::SwitchAttachedRoot(NiNode*,NiNode*)
		virtual void  Unk_12();                                                // 12
		virtual bool  ShouldDispelOnDeath();                                   // 13 - !EffectSettingData::Flag::kNoDeathDispel
		virtual void  Unk_14();                                                // 14
		virtual void  ClearTargetImpl();                                       // 15
		virtual void  Start();                                                 // 16 - PDB: ValueModifierEffect::Start(void)
		virtual void  Finish();                                                // 17 - PDB: ValueModifierEffect::Finish(void)
		virtual bool  CanFinish();                                             // 18
		virtual void  CheckCustomSkillUseConditions();                         // 19 - PDB: ValueModifierEffect::CheckCustomSkillUseConditions(void)
		virtual float GetCustomSkillUseMagnitudeMultiplier(float a_value);     // 1A

		bool CheckDisplacementSpellOnTarget()
		{
			using func_t = decltype(&ActiveEffect::CheckDisplacementSpellOnTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1415178, 2226001) };
			return func(this);
		}

		[[nodiscard]] Actor* GetTargetActor() const;

		/**
		 * Marks the effect dispelled. Its next update ends it; a_force, or a paused game, ends it now.
		 */
		void Dispel(bool a_force)
		{
			using func_t = decltype(&ActiveEffect::Dispel);
			static REL::Relocation<func_t> func{ REL::RelocationID(178839, 2226002) };  // VR: tested
			return func(this, a_force);
		}

		/**
		 * The magnitude now, with the effect's taper.
		 */
		[[nodiscard]] float GetMagnitude()
		{
			using func_t = decltype(&ActiveEffect::GetMagnitude);
			static REL::Relocation<func_t> func{ REL::RelocationID(1349415, 2225998) };  // VR: tested
			return func(this);
		}

		// members
		ActiveEffectReferenceEffectController                   hitEffectController;  // 10
		BSSoundHandle                                           persistentSound;      // 30
		ActorHandle                                             caster;               // 38
		NiPointer<NiNode>                                       sourceNode;           // 40
		MagicItem*                                              spell;                // 48
		EffectItem*                                             effect;               // 50
		MagicTarget*                                            target;               // 58
		TESBoundObject*                                         source;               // 60
		BSSimpleList<ReferenceEffect*>*                         hitEffects;           // 68
		MagicItem*                                              displacementSpell;    // 70
		float                                                   elapsedSeconds;       // 78
		float                                                   duration;             // 7C
		float                                                   magnitude;            // 80
		REX::EnumSet<Flags, std::uint32_t>                      flags;                // 84
		REX::EnumSet<ConditionStatus, std::uint32_t>            conditionStatus;      // 88
		std::uint16_t                                           uniqueID;             // 8C
		REX::EnumSet<MagicSystem::CastingSource, std::uint32_t> castingSource;        // 90
	};
	static_assert(sizeof(ActiveEffect) == 0x98);
	// where ActiveEffectReferenceEffectController::GetElapsedTime reads it on every runtime (VR 0xCC44B0, 1.10.163 0xC7D800)
	static_assert(offsetof(ActiveEffect, elapsedSeconds) == 0x78);

	/**
	 * An effect that changes an actor value (actorValue) by its magnitude.
	 */
	class __declspec(novtable) ValueModifierEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ValueModifierEffect };
		static constexpr auto VTABLE{ VTABLE::ValueModifierEffect };

		/**
		 * Changes a_actor's a_actorValue (the effect's own when null) by a_value as this effect does: health loss is damage by the
		 * caster, radiation sends its event and an ability changes the modifier. For its own value it sets valueChange.
		 */
		void ModifyActorValue(Actor* a_actor, float a_value, ActorValueInfo* a_actorValue)
		{
			using func_t = decltype(&ValueModifierEffect::ModifyActorValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(703726, 2226901) };  // VR: checked
			return func(this, a_actor, a_value, a_actorValue);
		}

		// members
		ActorValueInfo* actorValue;   // 98 - the effect's primary actor value (EffectSetting data.primaryAV)
		float           valueChange;  // A0 - how much the effect's last change moved the value
	};
	static_assert(sizeof(ValueModifierEffect) == 0xA8);

	class __declspec(novtable) AbsorbEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AbsorbEffect };
		static constexpr auto VTABLE{ VTABLE::AbsorbEffect };
	};
	static_assert(sizeof(AbsorbEffect) == 0xA8);

	class __declspec(novtable) AccumulatingValueModifierEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AccumulatingValueModifierEffect };
		static constexpr auto VTABLE{ VTABLE::AccumulatingValueModifierEffect };

		// members
		float accumulated;   // A8
		float maxMagnitude;  // AC - the effect item's magnitude; the effect's own is how much comes each second
		float timer;         // B0
	};
	static_assert(sizeof(AccumulatingValueModifierEffect) == 0xB8);

	class __declspec(novtable) DamageEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DamageEffect };
		static constexpr auto VTABLE{ VTABLE::DamageEffect };
	};
	static_assert(sizeof(DamageEffect) == 0xA8);

	class __declspec(novtable) DarknessEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DarknessEffect };
		static constexpr auto VTABLE{ VTABLE::DarknessEffect };
	};
	static_assert(sizeof(DarknessEffect) == 0xA8);

	class __declspec(novtable) ImmunityEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImmunityEffect };
		static constexpr auto VTABLE{ VTABLE::ImmunityEffect };
	};
	static_assert(sizeof(ImmunityEffect) == 0xA8);

	class __declspec(novtable) InvisibilityEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::InvisibilityEffect };
		static constexpr auto VTABLE{ VTABLE::InvisibilityEffect };
	};
	static_assert(sizeof(InvisibilityEffect) == 0xA8);

	class __declspec(novtable) NightEyeEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NightEyeEffect };
		static constexpr auto VTABLE{ VTABLE::NightEyeEffect };
	};
	static_assert(sizeof(NightEyeEffect) == 0xA8);

	class __declspec(novtable) ParalysisEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ParalysisEffect };
		static constexpr auto VTABLE{ VTABLE::ParalysisEffect };
	};
	static_assert(sizeof(ParalysisEffect) == 0xA8);

	class __declspec(novtable) PeakValueModifierEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PeakValueModifierEffect };
		static constexpr auto VTABLE{ VTABLE::PeakValueModifierEffect };

		// members
		NiPointer<ActiveEffect> next;  // A8 - of the target's effects on the same value, by their magnitude: only the first one counts
	};
	static_assert(sizeof(PeakValueModifierEffect) == 0xB0);

	/**
	 * A value modifier that also changes a second actor value (secondaryAV), weighted by secondaryAVWeight.
	 */
	class __declspec(novtable) DualValueModifierEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DualValueModifierEffect };
		static constexpr auto VTABLE{ VTABLE::DualValueModifierEffect };

		// members
		ActorValueInfo* secondaryAV;        // A8 - EffectSetting data.secondaryAV
		float           secondaryAVWeight;  // B0 - EffectSetting data.secondaryAVWeight, 0 without a secondary AV
	};
	static_assert(sizeof(DualValueModifierEffect) == 0xB8);

	class __declspec(novtable) EnhanceWeaponEffect :
		public DualValueModifierEffect,           // 00
		public BSTEventSink<ActorInventoryEvent>  // B8
	{
	public:
		static constexpr auto RTTI{ RTTI::EnhanceWeaponEffect };
		static constexpr auto VTABLE{ VTABLE::EnhanceWeaponEffect };

		// members
		const ActorValueInfo* secondaryActorValue;  // C0
	};
	static_assert(sizeof(EnhanceWeaponEffect) == 0xC8);

	class __declspec(novtable) StimpakEffect :
		public DualValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StimpakEffect };
		static constexpr auto VTABLE{ VTABLE::StimpakEffect };

		// members
		bool essentialTeammate;  // B8 - the target was a companion who was down: it only gets him up
	};
	static_assert(sizeof(StimpakEffect) == 0xC0);

	class __declspec(novtable) JetpackEffect :
		public ValueModifierEffect,               // 00
		public BSInputEventSingleUser,            // A8
		public BSTEventSink<MenuModeChangeEvent>  // C8
	{
	public:
		static constexpr auto RTTI{ RTTI::JetpackEffect };
		static constexpr auto VTABLE{ VTABLE::JetpackEffect };

		/**
		 * Ends the thrust: the landing action where the wearer is on the ground, and the sound stopped.
		 */
		void JetpackStop()
		{
			using func_t = decltype(&JetpackEffect::JetpackStop);
			static REL::Relocation<func_t> func{ REL::RelocationID(446875, 2226250) };  // VR: checked
			return func(this);
		}

		// members
		float         velocityModAccumulated;  // D0
		float         jetpackTime;             // D4
		bool          jetpackActive;           // D8
		BSSoundHandle sound;                   // DC
	};
	static_assert(sizeof(JetpackEffect) == 0xE8);

	class __declspec(novtable) TargetValueModifierEffect :
		public ValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TargetValueModifierEffect };
		static constexpr auto VTABLE{ VTABLE::TargetValueModifierEffect };
	};
	static_assert(sizeof(TargetValueModifierEffect) == 0xA8);

	class __declspec(novtable) CalmEffect :
		public TargetValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CalmEffect };
		static constexpr auto VTABLE{ VTABLE::CalmEffect };
	};
	static_assert(sizeof(CalmEffect) == 0xA8);

	class __declspec(novtable) DemoralizeEffect :
		public TargetValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DemoralizeEffect };
		static constexpr auto VTABLE{ VTABLE::DemoralizeEffect };
	};
	static_assert(sizeof(DemoralizeEffect) == 0xA8);

	class __declspec(novtable) BanishEffect :
		public DemoralizeEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BanishEffect };
		static constexpr auto VTABLE{ VTABLE::BanishEffect };
	};
	static_assert(sizeof(BanishEffect) == 0xA8);

	class __declspec(novtable) TurnUndeadEffect :
		public DemoralizeEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TurnUndeadEffect };
		static constexpr auto VTABLE{ VTABLE::TurnUndeadEffect };
	};
	static_assert(sizeof(TurnUndeadEffect) == 0xA8);

	class __declspec(novtable) FrenzyEffect :
		public TargetValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FrenzyEffect };
		static constexpr auto VTABLE{ VTABLE::FrenzyEffect };
	};
	static_assert(sizeof(FrenzyEffect) == 0xA8);

	class __declspec(novtable) RallyEffect :
		public TargetValueModifierEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RallyEffect };
		static constexpr auto VTABLE{ VTABLE::RallyEffect };
	};
	static_assert(sizeof(RallyEffect) == 0xA8);

	class __declspec(novtable) CloakEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CloakEffect };
		static constexpr auto VTABLE{ VTABLE::CloakEffect };

		// members
		std::uint64_t nextCheckTime;  // 98 - in GetTickCount64's milliseconds
	};
	static_assert(sizeof(CloakEffect) == 0xA0);

	class __declspec(novtable) CommandEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CommandEffect };
		static constexpr auto VTABLE{ VTABLE::CommandEffect };

		// members
		ActorHandle commandedActor;  // 98
	};
	static_assert(sizeof(CommandEffect) == 0xA0);

	class __declspec(novtable) ReanimateEffect :
		public CommandEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ReanimateEffect };
		static constexpr auto VTABLE{ VTABLE::ReanimateEffect };

		// members
		bool gettingUp;  // A0
		bool permanent;  // A1
	};
	static_assert(sizeof(ReanimateEffect) == 0xA8);

	class __declspec(novtable) CommandSummonedEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CommandSummonedEffect };
		static constexpr auto VTABLE{ VTABLE::CommandSummonedEffect };
	};
	static_assert(sizeof(CommandSummonedEffect) == 0x98);

	class __declspec(novtable) CureEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CureEffect };
		static constexpr auto VTABLE{ VTABLE::CureEffect };

		// members
		std::int32_t  spellType;  // 98 - what kind of spell it ends, by an InstantiateCure function
		std::uint32_t cureType;   // 9C - or the archetype of the effects it ends
	};
	static_assert(sizeof(CureEffect) == 0xA0);

	class __declspec(novtable) DetectLifeEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DetectLifeEffect };
		static constexpr auto VTABLE{ VTABLE::DetectLifeEffect };
	};
	static_assert(sizeof(DetectLifeEffect) == 0x98);

	class __declspec(novtable) StaggerEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StaggerEffect };
		static constexpr auto VTABLE{ VTABLE::StaggerEffect };
	};
	static_assert(sizeof(StaggerEffect) == 0x98);

	class __declspec(novtable) DisarmEffect :
		public StaggerEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DisarmEffect };
		static constexpr auto VTABLE{ VTABLE::DisarmEffect };
	};
	static_assert(sizeof(DisarmEffect) == 0x98);

	class __declspec(novtable) DisguiseEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DisguiseEffect };
		static constexpr auto VTABLE{ VTABLE::DisguiseEffect };
		class DetectionChecker;

		// members
		std::int32_t state;  // 98 - active while 2
	};
	static_assert(sizeof(DisguiseEffect) == 0xA0);

	class __declspec(novtable) DispelEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DispelEffect };
		static constexpr auto VTABLE{ VTABLE::DispelEffect };
	};
	static_assert(sizeof(DispelEffect) == 0x98);

	class __declspec(novtable) EtherealizationEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EtherealizationEffect };
		static constexpr auto VTABLE{ VTABLE::EtherealizationEffect };
	};
	static_assert(sizeof(EtherealizationEffect) == 0x98);

	class __declspec(novtable) GuideEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GuideEffect };
		static constexpr auto VTABLE{ VTABLE::GuideEffect };

		// members
		std::uint8_t                      closestTarget[0x18];  // 98 - the quest target the guide leads to
		BSTArray<BSPointerHandle<Hazard>> hazards;              // B0 - that make the trail
	};
	static_assert(sizeof(GuideEffect) == 0xC8);

	class __declspec(novtable) LightEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LightEffect };
		static constexpr auto VTABLE{ VTABLE::LightEffect };

		// members
		NiPointer<NiLight> pointLight;  // 98
	};
	static_assert(sizeof(LightEffect) == 0xA0);

	class __declspec(novtable) LockEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LockEffect };
		static constexpr auto VTABLE{ VTABLE::LockEffect };
	};
	static_assert(sizeof(LockEffect) == 0x98);

	class __declspec(novtable) OpenEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::OpenEffect };
		static constexpr auto VTABLE{ VTABLE::OpenEffect };
	};
	static_assert(sizeof(OpenEffect) == 0x98);

	class __declspec(novtable) ScriptEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ScriptEffect };
		static constexpr auto VTABLE{ VTABLE::ScriptEffect };

		// members
		Script*       script;        // 98 - from EffectItem::GetScript
		ScriptLocals* effectLocals;  // A0 - null until the script has variables
	};
	static_assert(sizeof(ScriptEffect) == 0xA8);

	class __declspec(novtable) ScriptedRefEffect :
		public ScriptEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ScriptedRefEffect };
		static constexpr auto VTABLE{ VTABLE::ScriptedRefEffect };
	};
	static_assert(sizeof(ScriptedRefEffect) == 0xA8);

	class __declspec(novtable) SlowTimeEffect :
		public ScriptEffect,                     // 00
		public BSTEventSink<MenuOpenCloseEvent>  // A8
	{
	public:
		static constexpr auto RTTI{ RTTI::SlowTimeEffect };
		static constexpr auto VTABLE{ VTABLE::SlowTimeEffect };

		// members
		BSSoundHandle loopSound;  // B0
		std::uint32_t unkB8;      // B8
		std::uint8_t  unkBC;      // BC
	};
	static_assert(sizeof(SlowTimeEffect) == 0xC0);

	class __declspec(novtable) SoulTrapEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SoulTrapEffect };
		static constexpr auto VTABLE{ VTABLE::SoulTrapEffect };
	};
	static_assert(sizeof(SoulTrapEffect) == 0x98);

	class __declspec(novtable) SpawnHazardEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SpawnHazardEffect };
		static constexpr auto VTABLE{ VTABLE::SpawnHazardEffect };

		// members
		ActorCause*             actorCause;  // 98 - made for the caster when the hazard is placed
		BSPointerHandle<Hazard> hazard;      // A0
	};
	static_assert(sizeof(SpawnHazardEffect) == 0xA8);

	class __declspec(novtable) SummonCreatureEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SummonCreatureEffect };
		static constexpr auto VTABLE{ VTABLE::SummonCreatureEffect };

		// members
		NiPoint3                         appearLocation;      // 98
		NiPoint3                         appearRotation;      // A4
		ActorHandle                      summonedCreature;    // B0
		NiPointer<SummonPlacementEffect> summonVisual;        // B8
		bool                             placement;           // C0
		bool                             summonStarted;       // C1
		bool                             summonVisualPlaced;  // C2
	};
	static_assert(sizeof(SummonCreatureEffect) == 0xC8);

	class __declspec(novtable) TelekinesisEffect :
		public ActiveEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TelekinesisEffect };
		static constexpr auto VTABLE{ VTABLE::TelekinesisEffect };

		// members
		float           moveVelocity;   // 98 - towards the caster
		float           throwVelocity;  // 9C
		ObjectRefHandle targetRef;      // A0
		std::int32_t    state;          // A4
		bool            throwTarget;    // A8
		bool            firstUpdate;    // A9
	};
	static_assert(sizeof(TelekinesisEffect) == 0xB0);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) ActiveEffect::ForEachHitEffectVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::ActiveEffect__ForEachHitEffectVisitor };
		static constexpr auto VTABLE{ VTABLE::ActiveEffect__ForEachHitEffectVisitor };

		// add
		virtual ~ForEachHitEffectVisitor();  // 00
		virtual void Unk_01();               // 01
	};
	static_assert(sizeof(ActiveEffect::ForEachHitEffectVisitor) == 0x8);

	/**
	 * A DetectionCollector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) DisguiseEffect::DetectionChecker :
		public DetectionCollector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DisguiseEffect__DetectionChecker };
		static constexpr auto VTABLE{ VTABLE::DisguiseEffect__DetectionChecker };

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(DisguiseEffect::DetectionChecker) == 0x40);
}
