#pragma once

#include "RE/Bethesda/BSAttachTechniques.h"
#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class MagicTarget;

	class WeaponEnchantmentController;
	class BSLight;
	class BGSArtObjectCloneTask;
	class BGSArtObject;
	namespace MagicSystem
	{
		// Why CheckCast says no.
		enum class CannotCastReason
		{
			kOK = 0,
			kMagicka = 1,
			kPowerUsed = 2,
			kUnderwater = 3,
			kMultipleCast = 4,
			kItemCharge = 5,
		};

		// Which of an actor's four casters: Fallout 4 casts with the right hand and with the instant one. kOther is the voice of the
		// engine's own table.
		enum class CastingSource
		{
			kLeftHand = 0,
			kRightHand = 1,
			kOther = 2,
			kInstant = 3,
		};

	}

	class ActiveEffect;
	class BGSLoadFormBuffer;
	class BGSSaveFormBuffer;
	class Actor;
	struct BSAnimationGraphEvent;
	class MagicItem;
	class NiNode;
	class TESBoundObject;

	// What casts a spell: an actor's hand or voice (ActorMagicCaster), or a reference that isn't an actor
	// (NonActorMagicCaster). TESObjectREFR::GetMagicCaster gives one, making a reference's on first use.
	class __declspec(novtable) MagicCaster
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicCaster };
		static constexpr auto VTABLE{ VTABLE::MagicCaster };
		struct PostCreationCallback;

		virtual ~MagicCaster();  // 00

		// add
		virtual void                       Update(float a_delta);                                                                                                                                                                           // 01 RENAMED: was Unk01
		virtual void                       CastSpellImmediate(MagicItem* a_spell, bool a_noHitEffectArt, TESObjectREFR* a_target, float a_effectiveness, bool a_hostileEffectivenessOnly, float a_magnitudeOverride, Actor* a_blameActor);  // 02
		virtual MagicTarget*               FindTouchTarget();                                                                                                                                                                               // 03
		virtual void                       RequestCastImpl();                                                                                                                                                                               // 04 RENAMED: was Unk04
		virtual bool                       StartChargeImpl();                                                                                                                                                                               // 05 RENAMED: was Unk05
		virtual void                       StartReadyImpl();                                                                                                                                                                                // 06 RENAMED: was Unk06
		virtual void                       StartCastImpl();                                                                                                                                                                                 // 07 RENAMED: was Unk07
		virtual void                       FinishCastImpl();                                                                                                                                                                                // 08 RENAMED: was Unk08
		virtual void                       InterruptCastImpl(bool a_refund);                                                                                                                                                                // 09 RENAMED: was Unk09
		virtual void                       SpellCast(bool a_success, std::uint32_t a_targetCount, MagicItem* a_spell);                                                                                                                      // 0A
		virtual bool                       CheckCast(MagicItem* a_spell, bool a_dualCast, float* a_effectiveness, MagicSystem::CannotCastReason* a_reason, bool a_arg5);                                                                    // 0B
		virtual TESObjectREFR*             GetCasterStatsObject() const;                                                                                                                                                                    // 0C
		virtual Actor*                     GetCasterAsActor() const;                                                                                                                                                                        // 0D
		virtual TESObjectREFR*             GetCasterObjectReference(Actor** a_outCaster) const;                                                                                                                                             // 0E
		virtual NiNode*                    GetMagicNode();                                                                                                                                                                                  // 0F
		virtual void                       ClearMagicNode();                                                                                                                                                                                // 10
		virtual void                       SetCurrentSpellImpl(MagicItem* a_spell);                                                                                                                                                         // 11 RENAMED: was Unk11
		virtual void                       SelectSpellImpl();                                                                                                                                                                               // 12 RENAMED: was Unk12
		virtual void                       DeselectSpellImpl();                                                                                                                                                                             // 13 RENAMED: was Unk13
		virtual void                       Unk14();                                                                                                                                                                                         // 14
		virtual void                       SetCastingTimerForCharge();                                                                                                                                                                      // 15 RENAMED: was Unk15
		virtual MagicSystem::CastingSource GetCastingSource() const;                                                                                                                                                                        // 16
		virtual bool                       GetIsDualCasting() const;                                                                                                                                                                        // 17
		virtual void                       SetDualCasting(bool a_dualCasting);                                                                                                                                                              // 18
		virtual void                       SaveGame(BGSSaveFormBuffer* a_buffer);                                                                                                                                                           // 19 RENAMED: was Unk19
		virtual void                       LoadGame(BGSLoadFormBuffer* a_buffer);                                                                                                                                                           // 1A RENAMED: was Unk1A
		virtual void                       FinishLoadGame(BGSLoadFormBuffer* a_buffer);                                                                                                                                                     // 1B RENAMED: was Unk1B
		virtual void                       PrepareSound(MagicSystem::SoundID a_id, MagicItem* a_spell);                                                                                                                                     // 1C RENAMED: was Unk1C
		virtual void                       AdjustActiveEffect(ActiveEffect* a_effect, float a_power, bool a_hostileEffectivenessOnly);                                                                                                      // 1D

		/**
		 * The end of a cast, the engine's MagicCaster::FindTargets: finds currentSpell's targets, makes its explosion, applies its
		 * effects to them, fires its projectiles and, but for a concentration spell, finishes the cast. An aimed spell that is no
		 * concentration only fires its projectile and finishes. a_targetCount receives the hits, an effect on a target being one; not
		 * every path writes it, so set it to 0 first. False without a spell or a place for it, or when a projectile wasn't fired.
		 */
		bool Cast(float a_effectiveness, std::uint32_t* a_targetCount, TESBoundObject* a_source, bool a_noHitEffectArt, bool a_hostileEffectivenessOnly)
		{
			using func_t = decltype(&MagicCaster::Cast);
			static REL::Relocation<func_t> func{ REL::RelocationID(1558908, 2226296) };  // VR: tested
			return func(this, a_effectiveness, a_targetCount, a_source, a_noHitEffectArt, a_hostileEffectivenessOnly);
		}

		/**
		* Starts charging the current spell (its charge sounds and art).
		*/
		void StartCharge()
		{
			using func_t = decltype(&MagicCaster::StartCharge);
			static REL::Relocation<func_t> func{ REL::RelocationID(873891, 2226329) };  // VR: tested
			return func(this);
		}

		/**
		* Starts casting the current spell.
		*/
		void StartCast()
		{
			using func_t = decltype(&MagicCaster::StartCast);
			static REL::Relocation<func_t> func{ REL::RelocationID(1219769, 2226331) };  // VR: checked
			return func(this);
		}

		/**
		* Releases the charged spell; false when nothing was cast.
		*/
		[[nodiscard]] bool ReleaseCast(TESBoundObject* a_source, bool a_playReleaseSound)
		{
			using func_t = decltype(&MagicCaster::ReleaseCast);
			static REL::Relocation<func_t> func{ REL::RelocationID(549963, 2226293) };  // VR: checked
			return func(this, a_source, a_playReleaseSound);
		}

		/**
		* Interrupts the spell being charged or cast.
		*/
		void InterruptCast(bool a_refund)
		{
			using func_t = decltype(&MagicCaster::InterruptCast);
			static REL::Relocation<func_t> func{ REL::RelocationID(788485, 2226294) };  // VR: tested
			return func(this, a_refund);
		}

		/**
		* The reference the caster aims at; null clears it.
		*/
		void SetDesiredTarget(TESObjectREFR* a_target)
		{
			using func_t = decltype(&MagicCaster::SetDesiredTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1329374, 2226311) };  // VR: tested
			return func(this, a_target);
		}

		void PrepareCastingSounds(MagicItem* a_spell)
		{
			using func_t = decltype(&MagicCaster::PrepareCastingSounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(1433285, 2226324) };  // VR: checked
			return func(this, a_spell);
		}

		void PlayReleaseSound(MagicItem* a_spell)
		{
			using func_t = decltype(&MagicCaster::PlayReleaseSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(1013036, 2226340) };  // VR: checked
			return func(this, a_spell);
		}

		// members
		BSTArray<BSSoundHandle> sounds;             // 08
		ObjectRefHandle         desiredTarget;      // 20
		MagicItem*              currentSpell;       // 28
		std::uint32_t           state;              // 30
		float                   castingTimer;       // 34
		float                   currentSpellCost;   // 38 - 1.0 when made
		float                   magnitudeOverride;  // 3C
		float                   nextTargetUpdate;   // 40
		float                   projectileTimer;    // 44
	};
	static_assert(sizeof(MagicCaster) == 0x48);

	// An actor's caster for one casting source; Actor::magicCasters holds them.
	class __declspec(novtable) ActorMagicCaster :
		public MagicCaster,                         // 00
		public SimpleAnimationGraphManagerHolder,   // 48
		public BSTEventSink<BSAnimationGraphEvent>  // 60
	{
	public:
		static constexpr auto RTTI{ RTTI::ActorMagicCaster };
		static constexpr auto VTABLE{ VTABLE::ActorMagicCaster };

		~ActorMagicCaster() override;  // 00

		// override (MagicCaster)
		bool                       CheckCast(MagicItem* a_spell, bool a_dualCast, float* a_effectiveness, MagicSystem::CannotCastReason* a_reason, bool a_arg5) override;  // 0B
		TESObjectREFR*             GetCasterStatsObject() const override;                                                                                                  // 0C
		Actor*                     GetCasterAsActor() const override;                                                                                                      // 0D
		NiNode*                    GetMagicNode() override;                                                                                                                // 0F
		void                       ClearMagicNode() override;                                                                                                              // 10
		MagicSystem::CastingSource GetCastingSource() const override;                                                                                                      // 16
		bool                       GetIsDualCasting() const override;                                                                                                      // 17
		void                       SetDualCasting(bool a_dualCasting) override;                                                                                            // 18
		void                       AdjustActiveEffect(ActiveEffect* a_effect, float a_power, bool a_hostileEffectivenessOnly) override;                                    // 1D

		// members
		RefAttachTechniqueInput          castingArtData;               // 68
		NiPointer<BGSArtObjectCloneTask> cloneTask;                    // B0
		Actor*                           actor;                        // B8
		NiNode*                          magicNode;                    // C0
		NiPointer<BSLight>               light;                        // C8
		void*                            interruptHandler;             // D0 - a function
		std::uint64_t                    unkD8;                        // D8
		BGSArtObject*                    waitingForCastingArt;         // E0
		WeaponEnchantmentController*     weaponEnchantmentController;  // E8
		float                            costCharged;                  // F0
		MagicSystem::CastingSource       castingSource;                // F4
		std::uint32_t                    flags;                        // F8 - bit 0: dual casting
	};
	static_assert(sizeof(ActorMagicCaster) == 0x100);

	class __declspec(novtable) ExtraMagicCaster :
		public BSExtraData,  // 00
		public MagicCaster   // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraMagicCaster };
		static constexpr auto VTABLE{ VTABLE::ExtraMagicCaster };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kMagicCaster };

		~ExtraMagicCaster() override;  // 00
	};
	static_assert(sizeof(ExtraMagicCaster) == 0x60);

	// The caster of a reference that isn't an actor, kept in its extra data.
	class __declspec(novtable) NonActorMagicCaster :
		public ExtraMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NonActorMagicCaster };
		static constexpr auto VTABLE{ VTABLE::NonActorMagicCaster };

		~NonActorMagicCaster() override;  // 00

		// override (MagicCaster)
		void           CastSpellImmediate(MagicItem* a_spell, bool a_noHitEffectArt, TESObjectREFR* a_target, float a_effectiveness, bool a_hostileEffectivenessOnly, float a_magnitudeOverride, Actor* a_blameActor) override;  // 02
		TESObjectREFR* GetCasterStatsObject() const override;                                                                                                                                                                    // 0C
		Actor*         GetCasterAsActor() const override;                                                                                                                                                                        // 0D
		TESObjectREFR* GetCasterObjectReference(Actor** a_outCaster) const override;                                                                                                                                             // 0E
		NiNode*        GetMagicNode() override;                                                                                                                                                                                  // 0F

		// members
		TESObjectREFR* ref;         // 60
		ActorHandle    blameActor;  // 68
	};
	static_assert(sizeof(NonActorMagicCaster) == 0x70);

	/**
	 * A MagicTarget::IPostCreationModification of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) MagicCaster::PostCreationCallback :
		public MagicTarget::IPostCreationModification  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicCaster__PostCreationCallback };
		static constexpr auto VTABLE{ VTABLE::MagicCaster__PostCreationCallback };

		// members
		std::uint8_t unk08[0x40];  // 08
	};
	static_assert(sizeof(MagicCaster::PostCreationCallback) == 0x48);
}
