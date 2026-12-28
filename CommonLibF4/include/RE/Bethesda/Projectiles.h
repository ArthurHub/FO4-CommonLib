#pragma once

#include "RE/Bethesda/Archive2.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSResource/ArchiveFoundStreamCB.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSResource/Stream.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/CELLJobs.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class CombatController;

	class BGSMaterialType;
	class CFilter;
	class TESFaction;

	enum class COL_LAYER : std::uint32_t;

	// What becomes of a projectile that hits.
	enum class ImpactResult
	{
		kNone = 0,
		kDestroy = 1,
		kBounce = 2,
		kImpale = 3,
		kStick = 4
	};

	namespace BGSBodyPartDefs
	{
		enum class LIMB_ENUM;
	}

	namespace MagicSystem
	{
		enum class CastingSource;
	}

	class ActorCause;
	class bhkNPCollisionObject;
	class BSMagicShaderParticles;
	class BSProceduralGeomEvent;
	class EffectSetting;
	class hknpShape;
	class hknpSphereShape;
	class ProjectileLaunchData;
	class NiAVObject;
	class NiLight;
	class NiNode;
	class QueuedFile;

	struct BeamProjectileImpactEvent;

	struct bhkCollisionQueryResultHandle
	{
	public:
		// members
		std::uint64_t data;  // 0
	};
	static_assert(sizeof(bhkCollisionQueryResultHandle) == 0x8);

	class __declspec(novtable) Projectile :
		public TESObjectREFR  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::Projectile };
		static constexpr auto VTABLE{ VTABLE::Projectile };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kREFR };

		// A hit, before the projectile makes an ImpactData of it.
		struct ImpactCreation
		{
		public:
			// members
			NiPoint3A      contactPoint;       // 00
			NiPoint3A      contactNormal;      // 10
			TESObjectREFR* collidee;           // 20
			std::uint32_t  collisionFilter;    // 28
			hknpBodyId     collisionBodyId;    // 2C
			std::uint32_t  collisionShapeKey;  // 30
			bool           spellCast;          // 34
			bool           backface;           // 35
			bool           trigger;            // 36
		};
		static_assert(sizeof(ImpactCreation) == 0x40);

		class ImpactData
		{
		public:
			// members
			NiPoint3                                               location;                // 00
			NiPoint3                                               normal;                  // 0C
			bhkCollisionQueryResultHandle                          impactDecalQuery;        // 18
			ObjectRefHandle                                        collidee;                // 20
			NiPointer<bhkNPCollisionObject>                        colObj;                  // 28
			BGSMaterialType*                                       materialType;            // 30
			REX::EnumSet<BGSBodyPartDefs::LIMB_ENUM, std::int32_t> damageLimb;              // 38
			REX::EnumSet<COL_LAYER, std::int32_t>                  collisionLayer;          // 3C
			NiPointer<NiNode>                                      closestBone;             // 40
			REX::EnumSet<ImpactResult, std::int32_t>               resultOverride;          // 48
			float                                                  decalSize;               // 4C
			std::uint32_t                                          collisionShapeKey;       // 50
			std::int16_t                                           targetWorldObjectCount;  // 54
			std::int16_t                                           targetWorldObjectIndex;  // 56
			bool                                                   processed;               // 58
			bool                                                   spellCast;               // 59
			bool                                                   effectSpawned;           // 5A
			bool                                                   backface;                // 5B
		};
		static_assert(sizeof(ImpactData) == 0x60);

		// add
		virtual bool          IsMissileProjectile() const { return false; }                                                       // C6
		virtual bool          IsGrenadeProjectile() const { return false; }                                                       // C7
		virtual bool          IsFlameProjectile() const { return false; }                                                         // C8
		virtual bool          IsBeamProjectile() const { return false; }                                                          // C9
		virtual bool          IsFogProjectile() const { return false; }                                                           // CA
		virtual bool          IsBarrierProjectile() const { return false; }                                                       // CB
		virtual void          OnKill() { return; }                                                                                // CC
		virtual void          Process3D() { return; }                                                                             // CD
		virtual void          PostLoad3D(NiAVObject* a_obj3D);                                                                    // CE
		virtual void          UpdateImpl(float a_delta) = 0;                                                                      // CF
		virtual bool          ProcessImpacts();                                                                                   // D0
		virtual void          Update3D(CELLJobs::AnimatedRefJobData* a_data);                                                     // D1
		virtual bool          IsMine() const { return false; }                                                                    // D2
		virtual float         GetPowerSpeedMult() const { return spell ? 1.0F : power; }                                          // D3
		virtual float         GetWeaponSpeedMult() const { return 1.0F; }                                                         // D4
		virtual bool          GetStopMainSoundAfterImpact() const { return false; }                                               // D5
		virtual void          ReportHavokDeactivation() { return; }                                                               // D6
		virtual bool          TurnOff(Actor* a_actionActor, bool a_silent);                                                       // D7
		virtual bool          IsPermanent();                                                                                      // D8
		virtual float         GetGravity() const;                                                                                 // D9
		virtual void          CleanUpPointersOnDisable();                                                                         // DA
		virtual bool          RunTargetPick();                                                                                    // DB
		virtual bool          GetKillOnCollision() const { return true; }                                                         // DC
		virtual bool          ShouldBeLimited() const { return false; }                                                           // DD
		virtual bool          TargetsWholeBody() const { return false; }                                                          // DE
		virtual bool          GetAllowMovement() const;                                                                           // DF
		virtual std::uint32_t GetCollisionGroup() const;                                                                          // E0
		virtual hknpShape*    GetCollisionShape();                                                                                // E1
		virtual void          InitializeImpl() { return; }                                                                        // E2
		virtual void          Relaunch() { return; }                                                                              // E3
		virtual std::uint32_t AddImpact(const ImpactCreation& a_data);                                                            // E4
		virtual bool          HandleHits(const hknpAllHitsCollector& a_collector, const NiPoint3& a_from, const NiPoint3& a_to);  // E5
		virtual void          OnEnterTrigger() { return; }                                                                        // E6
		virtual void          AddInitialVelocity();                                                                               // E7
		virtual void          Handle3DLoaded() { return; }                                                                        // E8
		virtual bool          ShouldUseDesiredTarget() { return false; }                                                          // E9

		// Makes a projectile of the class a_data.projectileBase is for, flying from a_data.origin along its angles
		// (radians). TESObjectWEAP::Fire calls it for each shot, and placeatme for a projectile's base form.
		static ProjectileHandle Launch(ProjectileLaunchData& a_data)
		{
			using func_t = decltype(&Projectile::Launch);
			static REL::Relocation<func_t> func{ REL::RelocationID(1452334, 2236958) };  // VR: checked
			return func(a_data);
		}

		// Fills in where a shot of a_data's shooter starts and which way it goes: from the weapon's fire node to the aim.
		// False when it finds no aim for the shooter.
		static bool SetOriginAndDirection(ProjectileLaunchData& a_data)
		{
			using func_t = decltype(&Projectile::SetOriginAndDirection);
			static REL::Relocation<func_t> func{ REL::RelocationID(1314608, 2236960) };  // VR: tested
			return func(a_data);
		}

		// Pushes the body the projectile hit, by the force of its base projectile.
		void ApplyImpactForce(const NiPoint3& a_location, const NiPoint3& a_direction, hknpBodyId a_body)
		{
			using func_t = decltype(&Projectile::ApplyImpactForce);
			static REL::Relocation<func_t> func{ REL::RelocationID(962090, 2237074) };  // VR: tested
			return func(this, a_location, a_direction, a_body);
		}

		/**
		 * Ends the projectile, as the engine does when its lifetime runs out.
		 */
		void Kill()
		{
			using func_t = decltype(&Projectile::Kill);
			static REL::Relocation<func_t> func{ REL::RelocationID(1564187, 2236961) };  // VR: tested
			return func(this);
		}

		/**
		 * Spawns the projectile's explosion when it is due this update (a_delta seconds) and returns it; null when none
		 * goes off.
		 */
		Explosion* CheckExplosion(float a_delta)
		{
			using func_t = decltype(&Projectile::CheckExplosion);
			static REL::Relocation<func_t> func{ REL::RelocationID(920817, 2237075) };  // VR: tested
			return func(this, a_delta);
		}

		/**
		 * Moves the projectile from a_from to a_to: casts its collision along the way, handles what it hits
		 * (HandleHits, which may kill it) and sets its position. A kind that dies outside the loaded area (a missile)
		 * is killed instead of moved when a_to is outside it.
		 */
		void Move(const NiPoint3& a_from, const NiPoint3& a_to)
		{
			using func_t = decltype(&Projectile::Move);
			static REL::Relocation<func_t> func{ REL::RelocationID(627398, 2237050) };  // VR: tested
			return func(this, a_from, a_to);
		}

		/**
		 * Sets data.angle's z and x (radians) from a_rotation's Euler angles, x clamped to the engine's pitch limit.
		 */
		void SetProjectileOrientation(const NiMatrix3& a_rotation)
		{
			using func_t = decltype(&Projectile::SetProjectileOrientation);
			static REL::Relocation<func_t> func{ REL::VariantID(1106951, 2236993, 0x1052910) };  // VR: tested
			return func(this, a_rotation);
		}

		/**
		 * Puts the reference's position into a_3D's local translate (a_3D null: its own 3D), and with a_rotate its
		 * angles into the local rotation; a_tilt tilts it along the movement for a projectile flagged for it.
		 */
		void Sync3DWithReference(bool a_rotate, bool a_tilt, NiAVObject* a_3D)
		{
			using func_t = decltype(&Projectile::Sync3DWithReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(954496, 2237070) };  // VR: tested
			return func(this, a_rotate, a_tilt, a_3D);
		}

		/**
		 * Whether the projectile's havok body is missing from its cell's havok world; false without a collision object,
		 * a cell or a cell world.
		 */
		[[nodiscard]] bool HavokDetached()
		{
			using func_t = decltype(&Projectile::HavokDetached);
			static REL::Relocation<func_t> func{ REL::VariantID(1332888, 2236976, 0x1050830) };  // VR: checked
			return func(this);
		}

		/**
		 * The material the projectile hit: an actor's by the limb, or by a_node or the bone nearest a_position for kNone; else the
		 * body's. Null for none.
		 */
		[[nodiscard]] BGSMaterialType* GetMaterialAtImpact(TESObjectREFR* a_hit, const NiPoint3& a_position, CFilter a_filter, hknpBodyId a_body, std::uint32_t a_shapeKey, NiNode* a_node, BGSBodyPartDefs::LIMB_ENUM a_limb)
		{
			using func_t = decltype(&Projectile::GetMaterialAtImpact);
			static REL::Relocation<func_t> func{ REL::RelocationID(1176004, 2237041) };  // VR: checked
			return func(this, a_hit, a_position, a_filter, a_body, a_shapeKey, a_node, a_limb);
		}

		/**
		 * Whether a mine goes off for a_target: not for the dead, its owner, his friends or a_faction, unless a setting says
		 * everyone.
		 */
		[[nodiscard]] bool GetMineReactsToTarget(Actor* a_target, Actor* a_owner, TESFaction* a_faction)
		{
			using func_t = decltype(&Projectile::GetMineReactsToTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(686956, 2237019) };  // VR: tested
			return func(this, a_target, a_owner, a_faction);
		}

		/**
		 * Whether a_projectile stops at the body it met: not at triggers, its shooter or what its data lets it through. Hook it to
		 * let a shot pass.
		 */
		[[nodiscard]] static bool IsValidImpact(TESObjectREFR* a_hit, CFilter a_filter, Projectile* a_projectile, hknpBodyId a_body)
		{
			using func_t = decltype(&Projectile::IsValidImpact);
			static REL::Relocation<func_t> func{ REL::RelocationID(1509644, 2237061) };  // VR: checked
			return func(a_hit, a_filter, a_projectile, a_body);
		}

		class Manager;

		/**
		 * Moves the projectile along its path by a time, in seconds. The engine's name is Move; this one is ours, to
		 * keep the two apart.
		 */
		void MoveForTime(float a_delta)
		{
			using func_t = decltype(&Projectile::MoveForTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(1438823, 2237048) };  // VR: checked
			return func(this, a_delta);
		}

		/**
		 * The object below a_root whose collision a ray hits first, null when it hits none. a_length is how far the
		 * ray goes and gets how far the hit is. a_ignoreHead leaves the head's collision out.
		 */
		[[nodiscard]] static NiAVObject* PickSceneGraph(NiAVObject* a_root, const NiPoint3& a_from, const NiPoint3& a_direction, float& a_length, bool a_ignoreHead)
		{
			using func_t = decltype(&Projectile::PickSceneGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(862306, 2237016) };  // VR: checked
			return func(a_root, a_from, a_direction, a_length, a_ignoreHead);
		}

		/**
		 * Makes a stopped projectile ready to move again: clears two of its flags and the distance to its hit.
		 */
		void Reset()
		{
			using func_t = decltype(&Projectile::Reset);
			static REL::Relocation<func_t> func{ REL::RelocationID(1005842, 2236984) };  // VR: checked
			return func(this);
		}

		// members
		BSTArray<ImpactData>                                   impacts;              // 110
		NiTransform                                            followOffset;         // 130
		NiPointer<bhkNPCollisionObject>                        collisionObject;      // 170
		NiPointer<TESObjectREFR>                               droppedRefr;          // 178
		NiPoint3                                               movementDirection;    // 180
		NiPoint3                                               velocity;             // 18C
		NiPointer<NiLight>                                     light;                // 198
		NiPointer<ActorCause>                                  actorCause;           // 1A0
		ObjectRefHandle                                        shooter;              // 1A8
		ObjectRefHandle                                        desiredTarget;        // 1AC
		BSSoundHandle                                          sndHandle;            // 1B0
		BSSoundHandle                                          sndCountdown;         // 1B8
		BGSExplosion*                                          explosion;            // 1C0
		MagicItem*                                             spell;                // 1C8
		REX::EnumSet<MagicSystem::CastingSource, std::int32_t> castingSource;        // 1D0
		EffectSetting*                                         avEffect;             // 1D8
		NiPointer<QueuedFile>                                  projectileDBFiles;    // 1E0
		void*                                                  muzzleFlashDBHandle;  // 1E8 - TODO
		NiPointer<NiNode>                                      muzzleFlashArt;       // 1F0
		BSMagicShaderParticles*                                particles;            // 1F8
		REX::EnumSet<BGSBodyPartDefs::LIMB_ENUM, std::int32_t> targetLimb;           // 200
		NiPointer<NiAVObject>                                  targetLimbObj;        // 208
		NiAVObject*                                            clonePoolKey;         // 210
		float                                                  power;                // 218
		float                                                  speedMult;            // 21C
		float                                                  range;                // 220
		float                                                  age;                  // 224
		float                                                  damage;               // 228
		float                                                  alpha;                // 22C
		float                                                  explosionTimer;       // 230
		float                                                  blinkTimer;           // 234
		BGSObjectInstanceT<TESObjectWEAP>                      weaponSource;         // 238
		TESAmmo*                                               ammoSource;           // 248
		BGSEquipIndex                                          equipIndex;           // 250
		float                                                  distanceMoved;        // 254
		float                                                  movementDelta;        // 258
		float                                                  scale;                // 25C
		std::uint64_t                                          flags;                // 260
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint64_t unk268;  // VR 268 - an engine global's value at the last update
#endif
		bool artRequested;      // 268, VR 270
		bool animationsLoaded;  // 269, VR 271
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(Projectile) == 0x280);
#else
	static_assert(sizeof(Projectile) == 0x270);
#endif

	class __declspec(novtable) MissileProjectile :
		public Projectile  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::MissileProjectile };
		static constexpr auto VTABLE{ VTABLE::MissileProjectile };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPMIS };

		// add
		virtual bool ShouldReorient() const;  // EA

		/**
		 * Sticks the missile to what its last impact hit (an actor: its closest bone), or kills it when that impact has
		 * no body; nothing without 3D or an impact.
		 */
		void ProcessStick()
		{
			using func_t = decltype(&MissileProjectile::ProcessStick);
			static REL::Relocation<func_t> func{ REL::RelocationID(1389073, 2236899) };  // VR: checked
			return func(this);
		}

		/**
		 * When the missile's impact hit an actor's limb that is dismembered, impales the missile in the severed limb;
		 * nothing without an impact or 3D.
		 */
		void ProcessImpale()
		{
			using func_t = decltype(&MissileProjectile::ProcessImpale);
			static REL::Relocation<func_t> func{ REL::RelocationID(860254, 2236898) };  // VR: checked
			return func(this);
		}

		/**
		 * Finishes the missile once its 3D has loaded, by impactResult: impales or sticks it in what it hit, or turns a
		 * bounced or stuck missile into clutter (MakeClutter); nothing for a missile still in flight.
		 */
		void Initialize3D()
		{
			using func_t = decltype(&MissileProjectile::Initialize3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(65380, 2236896) };  // VR: tested
			return func(this);
		}

		// members
		NiMatrix3                                dismemberedLimbRotation;  // 270, VR 280
		NiPoint3                                 dismemberedLimbOffset;    // 2A0, VR 2B0
		NiPointer<bhkNPCollisionObject>          modelCollision;           // 2B0, VR 2C0
		REX::EnumSet<ImpactResult, std::int32_t> impactResult;             // 2B8, VR 2C8
		bool                                     waitingToInitialize3D;    // 2BC, VR 2CC
		bool                                     deferProcessImpale;       // 2BD, VR 2CD
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(MissileProjectile) == 0x2D0);
#else
	static_assert(sizeof(MissileProjectile) == 0x2C0);
#endif

	class __declspec(novtable) ArrowProjectile :
		public MissileProjectile  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::ArrowProjectile };
		static constexpr auto VTABLE{ VTABLE::ArrowProjectile };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPARW };

		// members
		AlchemyItem* poison;  // 2C0, VR 2D0
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ArrowProjectile) == 0x2E0);
#else
	static_assert(sizeof(ArrowProjectile) == 0x2D0);
#endif

	class __declspec(novtable) GrenadeProjectile :
		public Projectile  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::GrenadeProjectile };
		static constexpr auto VTABLE{ VTABLE::GrenadeProjectile };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPGRE };

		// members
		BGSDecalGroup* decalGroup;           // 270, VR 280
		bool           collisionGroupReset;  // 278, VR 288
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(GrenadeProjectile) == 0x290);
#else
	static_assert(sizeof(GrenadeProjectile) == 0x280);
#endif

	// what Projectile::Launch is given; the defaults are the constructor's (1312955)
	class ProjectileLaunchData
	{
	public:
		// members
		NiPoint3                                               origin;                                                       // 00
		NiPoint3                                               contactNormal;                                                // 0C
		BGSProjectile*                                         projectileBase{ nullptr };                                    // 18
		TESObjectREFR*                                         shooter{ nullptr };                                           // 20
		CombatController*                                      shooterCombatController{ nullptr };                           // 28
		BGSObjectInstanceT<TESObjectWEAP>                      fromWeapon{ nullptr, nullptr };                               // 30
		TESAmmo*                                               fromAmmo{ nullptr };                                          // 40
		BGSEquipIndex                                          equipIndex{ static_cast<std::uint32_t>(-1) };                 // 48
		float                                                  zAngle{ 0.0F };                                               // 4C
		float                                                  xAngle{ 0.0F };                                               // 50
		float                                                  yAngle{ 0.0F };                                               // 54
		TESObjectREFR*                                         homingTarget{ nullptr };                                      // 58
		TESObjectCELL*                                         parentCell{ nullptr };                                        // 60
		MagicItem*                                             spell{ nullptr };                                             // 68
		REX::EnumSet<MagicSystem::CastingSource, std::int32_t> castingSource{ static_cast<MagicSystem::CastingSource>(4) };  // 70
		AlchemyItem*                                           poison{ nullptr };                                            // 78
		std::int32_t                                           area{ 0 };                                                    // 80
		float                                                  power{ 1.0F };                                                // 84
		float                                                  scale{ 1.0F };                                                // 88
		float                                                  coneOfFireRadiusMult{ 1.0F };                                 // 8C
		REX::EnumSet<BGSBodyPartDefs::LIMB_ENUM, std::int32_t> targetLimb{ static_cast<BGSBodyPartDefs::LIMB_ENUM>(-1) };    // 90
		bool                                                   alwaysHit{ false };                                           // 94
		bool                                                   noDamageOutsideCombat{ false };                               // 95
		bool                                                   autoAim{ false };                                             // 96
		bool                                                   useOrigin{ false };                                           // 97
		bool                                                   deferInitialization{ false };                                 // 98
		bool                                                   tracer{ false };                                              // 99
		bool                                                   forceConeOfFire{ false };                                     // 9A
		bool                                                   intentionalMiss{ false };                                     // 9B
		bool                                                   allow3D{ true };                                              // 9C
		bool                                                   penetrates{ false };                                          // 9D
		bool                                                   ignoreNearCollisions{ false };                                // 9E
	};
	static_assert(sizeof(ProjectileLaunchData) == 0xA0);

	class __declspec(novtable) BeamProjectile :
		public Projectile,                                 // 000
		public BSTEventSource<BeamProjectileImpactEvent>,  // 278, VR 288
		public BSTEventSink<BSProceduralGeomEvent>         // 270, VR 280
	{
	public:
		static constexpr auto RTTI{ RTTI::BeamProjectile };
		static constexpr auto VTABLE{ VTABLE::BeamProjectile };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPBEA };

		// members
		ProjectileLaunchData          launchData;       // 2D0, VR 2E0
		bhkCollisionQueryResultHandle castResult;       // 370, VR 380
		float                         baseModelLength;  // 378, VR 388
		bool                          transformSet;     // 37C, VR 38C
		bool                          queueUncull;      // 37D, VR 38D
		bool                          dealtDamage;      // 37E, VR 38E
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BeamProjectile) == 0x390);
#else
	static_assert(sizeof(BeamProjectile) == 0x380);
#endif

	class __declspec(novtable) FlameProjectile :
		public Projectile  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::FlameProjectile };
		static constexpr auto VTABLE{ VTABLE::FlameProjectile };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPFLA };

		// members
		float expirationTimer;  // 270, VR 280
		float coneAngle;        // 274, VR 284
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(FlameProjectile) == 0x290);
#else
	static_assert(sizeof(FlameProjectile) == 0x280);
#endif

	class __declspec(novtable) ConeProjectile :
		public Projectile  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::ConeProjectile };
		static constexpr auto VTABLE{ VTABLE::ConeProjectile };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPCON };

		// members
		float                     unk270;                  // 270, VR 280 - 0 again at each impact that doesn't end it
		float                     environmentTimer;        // 274, VR 284 - the time since the last check around the projectile
		float                     coneAngleTangent;        // 278, VR 288 - of the base projectile's cone spread
		float                     initialCollisionRadius;  // 27C, VR 28C - the base projectile's; the sphere grows by coneAngleTangent
		NiPoint3                  origin;                  // 280, VR 290
		hkRefPtr<hknpSphereShape> collisionShape;          // 290, VR 2A0
		BSTArray<std::uint32_t>   hitBodies;               // 298, VR 2A8 - the bodies an impact is made for already
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ConeProjectile) == 0x2C0);
#else
	static_assert(sizeof(ConeProjectile) == 0x2B0);
#endif

	class Projectile;

	/**
	 * A projectile was handed to the projectile manager, which updates it from now on. VR's has no source of it.
	 */
	struct ProjectileBeginUpdateEvent
	{
	public:
		// members
		Projectile* projectile;  // 0
	};
	static_assert(sizeof(ProjectileBeginUpdateEvent) == 0x8);

	/**
	 * Every projectile there is, updated from here once a frame. Hold the lock to go through the lists.
	 */
	class Projectile::Manager
	{
	public:
		/**
		 * The game's one manager; null before the game has started it.
		 */
		[[nodiscard]] static Manager* GetSingleton()
		{
			static REL::Relocation<Manager**> singleton{ REL::RelocationID(338227, 2689132, 338227, 4796418) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint64_t                              unk00;        // 00
		BSTArray<NiPointer<Projectile>>            unlimited;    // 08
		BSTArray<NiPointer<Projectile>>            limited;      // 20 - those that count against the game's limit of projectiles
		BSTArray<NiPointer<Projectile>>            pending;      // 38 - new since the last update
		BSSpinLock                                 lock;         // 50
		BSTArray<void*>                            unk58;        // 58
		BSTEventSource<ProjectileBeginUpdateEvent> beginUpdate;  // 70 - a projectile that begins its first update
	};
	static_assert(sizeof(Projectile::Manager) == 0xC8);

	class __declspec(novtable) BarrierProjectile :
		public Projectile  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BarrierProjectile };
		static constexpr auto VTABLE{ VTABLE::BarrierProjectile };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPBAR };

		struct CollisionData
		{
		public:
			// members
			ObjectRefHandle ref;    // 0
			std::uint32_t   count;  // 4
		};
		static_assert(sizeof(CollisionData) == 0x8);

		// members
		float                   width;          // 270, VR 280
		BSTArray<CollisionData> collisionData;  // 278, VR 288
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BarrierProjectile) == 0x2A0);
#else
	static_assert(sizeof(BarrierProjectile) == 0x290);
#endif

	namespace BSResource::Archive2
	{
		/**
		 * Only what is nested in it is declared.
		 */
		class Manager
		{
		public:
			class MemoryCacheLocation;

			/**
			 * The constructor: makes the index and sets the singleton. 1.10.163 has it inlined.
			 */
			[[nodiscard]] Manager* ctor()
			{
				using func_t = decltype(&Manager::ctor);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 2269342, 0) };  // VR: broken (VR has none)
				return func(this);
			}

			/**
			 * Adds an archive's files to the game's index. a_callback, which may be null, is told about each.
			 */
			void RegisterBSA(BSTSmartPointer<BSResource::Stream>& a_stream, BSResource::ID& a_id, BSResource::ArchiveFoundStreamCB* a_callback)
			{
				using func_t = decltype(&Manager::RegisterBSA);
				static REL::Relocation<func_t> func{ REL::RelocationID(17474, 2269416) };  // VR: checked
				return func(this, a_stream, a_id, a_callback);
			}
		};

		/**
		 * A MemoryFileLocation of the engine's. It adds no fields.
		 */
		class __declspec(novtable) Manager::MemoryCacheLocation :
			public BSResource::MemoryFileLocation  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSResource__Archive2__Manager__MemoryCacheLocation };
			static constexpr auto VTABLE{ VTABLE::BSResource__Archive2__Manager__MemoryCacheLocation };
		};
		static_assert(sizeof(Manager::MemoryCacheLocation) == 0x50);
	}
}
