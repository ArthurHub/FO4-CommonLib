#pragma once

#include "RE/Bethesda/BSBound.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpCharacterContext.h"
#include "RE/Havok/hknpCharacterState.h"
#include "RE/Havok/hknpCharacterSurfaceInfo.h"
#include "RE/NetImmerse/NiCollisionObject.h"
#include "RE/NetImmerse/NiFlags.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	/// COL_LAYER — Collision layer enum (47 layers).
	/// Extracted from layer name table at VR 0x1438af760.
	/// Used in CFilter::filter (bits 0-6 = layer, bits 7+ = group/subgroup).
	///
	/// To extract layer from filterInfo: `COL_LAYER layer = static_cast<COL_LAYER>(filterInfo & 0x7F);`
	/// To set layer in filterInfo: `filterInfo = (filterInfo & ~0x7F) | static_cast<uint32_t>(layer);`
	enum class COL_LAYER : std::uint32_t
	{
		kUnidentified = 0,
		kStatic = 1,
		kAnimStatic = 2,
		kTransparent = 3,
		kClutter = 4,  ///< Grabbable physics objects
		kWeapon = 5,
		kProjectile = 6,
		kSpell = 7,
		kBiped = 8,  ///< Ragdoll bones
		kTrees = 9,
		kProps = 10,
		kWater = 11,
		kTrigger = 12,
		kTerrain = 13,
		kTrap = 14,           ///< Collides with CharController — do NOT use for arm bones
		kNonCollidable = 15,  ///< Does not collide with most layers
		kCloudTrap = 16,
		kGround = 17,
		kPortal = 18,
		kDebrisSmall = 19,
		kDebrisLarge = 20,
		kAcousticSpace = 21,
		kActorZone = 22,
		kProjectileZone = 23,
		kGasTrap = 24,
		kShellCasing = 25,
		kTransparentSmall = 26,
		kInvisibleWall = 27,
		kTransparentSmallAnim = 28,
		kClutterLarge = 29,    ///< Large grabbable objects
		kCharController = 30,  ///< Player/NPC character controller capsule
		kStairHelper = 31,
		kDeadBip = 32,    ///< Dead ragdoll bones
		kBipedNoCC = 33,  ///< DOES collide with CharController (unlike kBiped which avoids CC). Ghidra-verified 2026-03-22.
		kAvoidBox = 34,
		kCollisionBox = 35,
		kCameraSphere = 36,
		kDoorDetection = 37,
		kConeProjectile = 38,
		kCameraPick = 39,
		kItemPick = 40,
		kLineOfSight = 41,
		kPathPick = 42,
		kUnused0 = 43,
		kUnused1 = 44,
		kSpellExplosion = 45,
		kDroppingPick = 46,

		kNumFilterLayers = 47,  ///< The layers the game names; a plugin's collision layers take the ones after them
		kDataDefinedLayersBegin = kNumFilterLayers,
		kDataDefined1 = 48,
		kDataDefined2 = 49,
		kDataDefined3 = 50,
		kDataDefined4 = 51,
		kDataDefined5 = 52,
		kDataDefined6 = 53,
		kDataDefined7 = 54,
		kDataDefined8 = 55,
		kDataDefined9 = 56,
		kDataDefined10 = 57,
		kDataDefined11 = 58,
		kDataDefined12 = 59,
		kDataDefined13 = 60,
		kDataDefined14 = 61,
		kDataDefined15 = 62,
		kDataDefined16 = 63,
		kMaxLayerSize = 64,  ///< The rows and columns of the game's layer matrix
	};

	/// The part of a body in a collision-filter word, from the name table behind the layers' (VR 0x1438af8e0).
	enum class BIPED_PART : std::uint32_t
	{
		kOther = 0,
		kHead = 1,
		kBody = 2,
		kSpine1 = 3,
		kSpine2 = 4,
		kLUpperArm = 5,
		kLForearm = 6,
		kLHand = 7,
		kLThigh = 8,
		kLCalf = 9,
		kLFoot = 10,
		kRUpperArm = 11,
		kRForearm = 12,
		kRHand = 13,
		kRThigh = 14,
		kRCalf = 15,
		kRFoot = 16,
		kTail = 17,
		kShield = 18,
		kQuiver = 19,
		kWeapon = 20,
		kPonytail = 21,
		kWing = 22,
		kPack = 23,
		kChain = 24,
		kAddonHead = 25,
		kAddonChest = 26,
		kAddonArm = 27,
		kAddonLeg = 28,

		kTotal = 32
	};
	enum class SHAPE_TYPES;

	class bhkCharacterControllerCinfo;
	class bhkCharacterMoveFinishEvent;
	class bhkCharacterStateChangeEvent;
	class bhkICharOrientationController;
	class bhkNonSupportContactEvent;
	class bhkNPCollisionObject;
	class bhkPhysicsSystem;
	class bhkWorld;
	struct hknpBody;
	class hknpShape;

	struct DamageImpactData;
	struct MoveData;

	class hknpMotionPropertiesId
	{
	public:
		enum class Preset
		{
			STATIC = 0,  ///< No velocity allowed
			DYNAMIC,     ///< For regular dynamic bodies, undamped and gravity factor = 1
			KEYFRAMED,   ///< like DYNAMIC, but gravity factor = 0
			FROZEN,      ///< like KEYFRAMED, but lots of damping
			DEBRIS,      ///< like DYNAMIC, but aggressive deactivation

			NUM_PRESETS
		};
	};

	class hkTransformf
	{
	public:
		void SetIdentity()
		{
			rotation.MakeIdentity();
			translation = NiPoint4();
		}
		// members
		NiMatrix3 rotation;
		NiPoint4  translation;
	};
	using hkTransform = hkTransformf;

	/**
	 * A collision-filter word: the layer in bits 0-6, the part of the body in 8-12, two flags in 14 and 15, and the
	 * system group, which the bodies of one object share, in 16-31. A word of group 0 collides with everything.
	 */
	class CFilter
	{
	public:
		struct Flags
		{
			enum Flag : std::uint32_t
			{
				kNone = 0,
				kNoCollision = 1u << 14,  // collides with nothing
				kLinkedGroup = 1u << 15,  // within a group, parts next to each other don't collide

				kPartMask = 0x1F,
				kLayerMask = 0x7F
			};
		};

		~CFilter() noexcept {}  // intentional: the game returns the class through a hidden pointer

		[[nodiscard]] constexpr COL_LAYER     GetCollisionLayer() const noexcept { return static_cast<COL_LAYER>(filter & Flags::kLayerMask); }
		[[nodiscard]] constexpr BIPED_PART    GetBipedPart() const noexcept { return static_cast<BIPED_PART>((filter >> 8) & Flags::kPartMask); }
		[[nodiscard]] constexpr bool          QNoCollision() const noexcept { return (filter & Flags::kNoCollision) != 0; }
		[[nodiscard]] constexpr bool          QLinkedGroup() const noexcept { return (filter & Flags::kLinkedGroup) != 0; }
		[[nodiscard]] constexpr std::uint32_t GetSystemGroup() const noexcept { return filter >> 16; }

		constexpr void SetCollisionLayer(COL_LAYER a_layer) noexcept
		{
			filter = (filter & ~static_cast<std::uint32_t>(Flags::kLayerMask)) | (std::to_underlying(a_layer) & Flags::kLayerMask);
		}

		constexpr void SetBipedPart(BIPED_PART a_part) noexcept
		{
			filter = (filter & ~(static_cast<std::uint32_t>(Flags::kPartMask) << 8)) | ((std::to_underlying(a_part) & Flags::kPartMask) << 8);
		}

		constexpr void SetNoCollision(bool a_set) noexcept
		{
			filter = a_set ? filter | Flags::kNoCollision : filter & ~static_cast<std::uint32_t>(Flags::kNoCollision);
		}

		constexpr void SetLinkedGroup(bool a_set) noexcept
		{
			filter = a_set ? filter | Flags::kLinkedGroup : filter & ~static_cast<std::uint32_t>(Flags::kLinkedGroup);
		}

		constexpr void SetSystemGroup(std::uint32_t a_group) noexcept
		{
			filter = (filter & 0xFFFF) | (a_group << 16);
		}

		// members
		std::uint32_t filter;  // 0
	};
	static_assert(sizeof(CFilter) == 0x4);

	class hkStepInfo
	{
	public:
		// members
		hkPadSpu<float> startTime;     // 00
		hkPadSpu<float> endTime;       // 04
		hkPadSpu<float> deltaTime;     // 08
		hkPadSpu<float> invDeltaTime;  // 0C
	};
	static_assert(sizeof(hkStepInfo) == 0x10);

	class __declspec(novtable) bhkNPCollisionObjectBase :
		public NiCollisionObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkNPCollisionObjectBase };
		static constexpr auto VTABLE{ VTABLE::bhkNPCollisionObjectBase };

		// add
		void LockMotionImpl()  // 2C
		{
			REL::RelocateVirtual<decltype(&bhkNPCollisionObjectBase::LockMotionImpl)>(0x2C, 0x2E, this);
		}

		// members
		NiTFlags<std::uint16_t, bhkNPCollisionObjectBase> flags;  // 18
	};
	static_assert(sizeof(bhkNPCollisionObjectBase) == 0x20);

	class __declspec(novtable) bhkNPCollisionObject :
		public bhkNPCollisionObjectBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkNPCollisionObject };
		static constexpr auto VTABLE{ VTABLE::bhkNPCollisionObject };

		// FO4VR only (no Address Library ID): bhkNPCollisionObject's UpdateWorldData, in
		// NiCollisionObject::VR_UpdateWorldDataSlot of the table its constructor
		// (FO4VR 0x141E07710) installs.
		static constexpr REL::Offset VR_UpdateWorldDataOffset{ 0x1E09890 };

		/// True when the game is FO4VR and its bhkNPCollisionObject UpdateWorldData starts with
		/// the expected code.
		[[nodiscard]] static bool VRCodeMatches()
		{
			static constexpr std::uint8_t code[]{ 0x40, 0x55, 0x56, 0x41, 0x54, 0x41 };
			return REL::Module::IsVR() && REL::code_matches(VR_UpdateWorldDataOffset.address(), code);
		}

		// add
		void CreateInstance(bhkWorld& a_world)  // 2D
		{
			REL::RelocateVirtual<decltype(&bhkNPCollisionObject::CreateInstance)>(0x2D, 0x2F, this, a_world);
		}

		void AddToWorld(bhkWorld& a_world)  // 2E
		{
			REL::RelocateVirtual<decltype(&bhkNPCollisionObject::AddToWorld)>(0x2E, 0x30, this, a_world);
		}

		void RemoveFromWorld()  // 2F
		{
			REL::RelocateVirtual<decltype(&bhkNPCollisionObject::RemoveFromWorld)>(0x2F, 0x31, this);
		}

		bool SetCollisionFilterInfo(CFilter a_filterInfo)  // 30
		{
			return REL::RelocateVirtual<decltype(&bhkNPCollisionObject::SetCollisionFilterInfo)>(0x30, 0x32, this, a_filterInfo);
		}

		void CopyMembers(bhkNPCollisionObject* from, NiCloningProcess& cp)
		{
			using func_t = decltype(&bhkNPCollisionObject::CopyMembers);
			static REL::Relocation<func_t> func{ REL::RelocationID(1558409, 2277907) };
			func(this, from, cp);
		}

		static bhkNPCollisionObject* Getbhk(bhkWorld* world, hknpBodyId& bodyId)
		{
			using func_t = decltype(&bhkNPCollisionObject::Getbhk);
			static REL::Relocation<func_t> func{ REL::RelocationID(730034, 2277919) };
			return func(world, bodyId);
		}

		hknpShape* GetShape()
		{
			using func_t = decltype(&bhkNPCollisionObject::GetShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(315427, 2277929) };
			return func(this);
		}

		bool GetTransform(hkTransformf& transform)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(1508189, 2277944) };
			return func(this, transform);
		}

		void SetMotionType(hknpMotionPropertiesId::Preset type)
		{
			using func_t = decltype(&bhkNPCollisionObject::SetMotionType);
			static REL::Relocation<func_t> func{ REL::RelocationID(200912, 2277913) };
			return func(this, type);
		}

		bool SetTransform(hkTransformf& transform)
		{
			using func_t = decltype(&bhkNPCollisionObject::SetTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(178085, 2277945) };
			return func(this, transform);
		}

		void SetLinearVelocity(hkVector4f& a_velocity)
		{
			using func_t = decltype(&bhkNPCollisionObject::SetLinearVelocity);
			static REL::Relocation<func_t> func{ REL::ID(301531) };
			return func(this, a_velocity);
		}

		void SetAngularVelocity(hkVector4f& a_velocity)
		{
			using func_t = decltype(&bhkNPCollisionObject::SetAngularVelocity);
			static REL::Relocation<func_t> func{ REL::ID(287752) };
			return func(this, a_velocity);
		}

		void SetVelocity(hkVector4f& a_linearVelocity, hkVector4f& a_angularVelocity)
		{
			using func_t = decltype(&bhkNPCollisionObject::SetVelocity);
			static REL::Relocation<func_t> func{ REL::ID(713376) };
			return func(this, a_linearVelocity, a_angularVelocity);
		}

		void GetPreviousLinearVelocity(hkVector4f& a_velocityOut)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetPreviousLinearVelocity);
			static REL::Relocation<func_t> func{ REL::ID(353575) };
			return func(this, a_velocityOut);
		}

		void ApplyLinearImpulse(hkVector4f& a_impulse)
		{
			using func_t = decltype(&bhkNPCollisionObject::ApplyLinearImpulse);
			static REL::Relocation<func_t> func{ REL::ID(858124) };
			return func(this, a_impulse);
		}

		void ApplyPointImpulseAt(hkVector4f& a_impulse, hkVector4f& a_point)
		{
			using func_t = decltype(&bhkNPCollisionObject::ApplyPointImpulseAt);
			static REL::Relocation<func_t> func{ REL::ID(844417) };
			return func(this, a_impulse, a_point);
		}

		void SetMass(float a_mass)
		{
			using func_t = decltype(&bhkNPCollisionObject::SetMass);
			static REL::Relocation<func_t> func{ REL::ID(70998) };
			return func(this, a_mass);
		}

		std::uint32_t GetCollisionFilterInfo()
		{
			using func_t = decltype(&bhkNPCollisionObject::GetCollisionFilterInfo);
			static REL::Relocation<func_t> func{ REL::ID(229984) };
			return func(this);
		}

		void GetCenterOfMassInWorld(hkVector4f& a_centerOut)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetCenterOfMassInWorld);
			static REL::Relocation<func_t> func{ REL::ID(122876) };
			return func(this, a_centerOut);
		}

		// members
		NiPointer<bhkPhysicsSystem> spSystem;       // 20
		std::uint32_t               systemBodyIdx;  // 28
	};
	static_assert(sizeof(bhkNPCollisionObject) == 0x30);

	class __declspec(novtable) bhkNPCollisionObjectUnlinked :
		public bhkNPCollisionObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkNPCollisionObjectUnlinked };
		static constexpr auto VTABLE{ VTABLE::bhkNPCollisionObjectUnlinked };
	};
	static_assert(sizeof(bhkNPCollisionObjectUnlinked) == 0x30);

	class __declspec(novtable) bhkCharacterController :
		public bhkNPCollisionObjectUnlinked,                 // 000
		public BSTEventSource<bhkCharacterMoveFinishEvent>,  // 030
		public BSTEventSource<bhkNonSupportContactEvent>,    // 088
		public BSTEventSource<bhkCharacterStateChangeEvent>  // 0E0
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterController };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterController };

		enum class CHARACTER_SIZE;

		// add
		float GetKeepDistanceImpl() const  // 31
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::GetKeepDistanceImpl)>(0x31, 0x33, this);
		}

		void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo& a_info)  // 32
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::InitPhysicsSystemImpl)>(0x32, 0x34, this, a_info);
		}

		void GetPositionImpl(hkVector4f& a_pos, bool a_applyCenterOffset) const  // 33
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::GetPositionImpl)>(0x33, 0x35, this, a_pos, a_applyCenterOffset);
		}

		void SetPositionImpl(const hkVector4f& a_pos, bool a_applyCenterOffset, bool a_forceWarp)  // 34
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::SetPositionImpl)>(0x34, 0x36, this, a_pos, a_applyCenterOffset, a_forceWarp);
		}

		void GetPredictedPositionImpl(hkVector4f& a_pos, bool a_applyCenterOffset) const  // 35
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::GetPredictedPositionImpl)>(0x35, 0x37, this, a_pos, a_applyCenterOffset);
		}

		void ClearPreviousStepCachedDataImpl()  // 36
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::ClearPreviousStepCachedDataImpl)>(0x36, 0x38, this);
		}

		void GetTransformImpl(hkTransformf& a_transform) const  // 37
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::GetTransformImpl)>(0x37, 0x39, this, a_transform);
		}

		void SetTransformImpl(const hkTransformf& a_transform)  // 38
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::SetTransformImpl)>(0x38, 0x3A, this, a_transform);
		}

		void GetLinearVelocityImpl(hkVector4f& a_linVel) const  // 39
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::GetLinearVelocityImpl)>(0x39, 0x3B, this, a_linVel);
		}

		void SetLinearVelocityImpl(const hkVector4f& a_linVel)  // 3A
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::SetLinearVelocityImpl)>(0x3A, 0x3C, this, a_linVel);
		}

		bool CheckPenetrationImpl()  // 3B
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::CheckPenetrationImpl)>(0x3B, 0x3D, this);
		}

		bool IntegrateStepImpl(BSTArray<NiPointer<bhkNPCollisionObject>>* a_deferredReleaseColObjs)  // 3C
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::IntegrateStepImpl)>(0x3C, 0x3E, this, a_deferredReleaseColObjs);
		}

		void FinishMoveImpl(const MoveData& a_moveData)  // 3D
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::FinishMoveImpl)>(0x3D, 0x3F, this, a_moveData);
		}

		void CheckSupportImpl()  // 3E
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::CheckSupportImpl)>(0x3E, 0x40, this);
		}

		void SetWorldImpl(bhkWorld* a_newWorld)  // 3F
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::SetWorldImpl)>(0x3F, 0x41, this, a_newWorld);
		}

		bhkWorld* GetWorldImpl() const  // 40
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::GetWorldImpl)>(0x40, 0x42, this);
		}

		hknpBodyId GetBodyIdImpl() const  // 41
		{
			hknpBodyId result{};
			return *REL::RelocateVirtual<hknpBodyId*(const bhkCharacterController*, hknpBodyId*)>(0x41, 0x43, this, &result);
		}

		const hknpBody* GetBodyImpl() const  // 42
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::GetBodyImpl)>(0x42, 0x44, this);
		}

		bool SetShapeImpl(hknpShape* a_shape, const hkVector4f& a_arg2)  // 43
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::SetShapeImpl)>(0x43, 0x45, this, a_shape, a_arg2);
		}

		float GetVDBAlpha() const  // 44
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::GetVDBAlpha)>(0x44, 0x46, this);
		}

		bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& a_cols)  // 45
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::GetCurrentCollisionsImpl)>(0x45, 0x47, this, a_cols);
		}

		bool HasPhysicsStepSubscriptionsImpl() const  // 46
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::HasPhysicsStepSubscriptionsImpl)>(0x46, 0x48, this);
		}

		bool AddPhysicsStepSubscriptionsImpl()  // 47
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::AddPhysicsStepSubscriptionsImpl)>(0x47, 0x49, this);
		}

		bool RemovePhysicsStepSubscriptionsImpl()  // 48
		{
			return REL::RelocateVirtual<decltype(&bhkCharacterController::RemovePhysicsStepSubscriptionsImpl)>(0x48, 0x4A, this);
		}

		void RotateImpl(const hkTransformf& a_transf, bool a_forceWarp)  // 49
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::RotateImpl)>(0x49, 0x4B, this, a_transf, a_forceWarp);
		}

		void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent>& a_sink, bool a_receiveEvent)  // 4A
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::SendEventOnNonSupportContactsImpl)>(0x4A, 0x4C, this, a_sink, a_receiveEvent);
		}

		void ApplyMoveImmediately()  // 4B
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::ApplyMoveImmediately)>(0x4B, 0x4D, this);
		}

		void ClearCollectorDataImpl()  // 4C
		{
			REL::RelocateVirtual<decltype(&bhkCharacterController::ClearCollectorDataImpl)>(0x4C, 0x4E, this);
		}

		// members
		hkVector4f                                                             forwardVec;                 // 140
		hkStepInfo                                                             stepInfo;                   // 150
		hkVector4f                                                             outVelocity;                // 160
		hkVector4f                                                             initialVelocity;            // 170
		hkVector4f                                                             velocityMod;                // 180
		hkVector4f                                                             direction;                  // 190
		hkVector4f                                                             rotCenter;                  // 1A0
		hkVector4f                                                             pushDelta;                  // 1B0
		hkVector4f                                                             fakeSupportStart;           // 1C0
		hkVector4f                                                             up;                         // 1D0
		hkVector4f                                                             supportNorm;                // 1E0
		BSBound                                                                collisionBound;             // 1F0
		BSBound                                                                bumperCollisionBound;       // 220
		NiPoint3                                                               cachedLinearVelocity;       // 250
		NiPoint3                                                               remainderDeltaWS;           // 24C
		bhkICharOrientationController*                                         orientationCtrl;            // 268
		hknpCharacterSurfaceInfo                                               surfaceInfo;                // 270
		hknpCharacterContext                                                   context;                    // 2A0
		std::uint32_t                                                          flags;                      // 300
		REX::EnumSet<hknpCharacterState::hknpCharacterStateType, std::int32_t> wantState;                  // 304
		float                                                                  velocityTime;               // 308
		float                                                                  rotMod;                     // 30C
		float                                                                  rotModTime;                 // 310
		float                                                                  calculatePitchTimer;        // 314
		float                                                                  acrobatics;                 // 318
		float                                                                  center;                     // 31C
		float                                                                  waterHeight;                // 320
		float                                                                  jumpHeight;                 // 324
		float                                                                  fallStartHeight;            // 328
		float                                                                  fallTime;                   // 32C
		float                                                                  gravity;                    // 330
		float                                                                  pitchAngle;                 // 334
		float                                                                  rollAngle;                  // 338
		float                                                                  pitchMult;                  // 33C
		float                                                                  scale;                      // 340
		float                                                                  swimFloatHeight;            // 344
		float                                                                  actorHeight;                // 348
		float                                                                  speedPct;                   // 34C
		std::uint32_t                                                          pushCount;                  // 350
		REX::EnumSet<SHAPE_TYPES, std::int32_t>                                shapeType;                  // 354
		REX::EnumSet<SHAPE_TYPES, std::int32_t>                                sizedShapeType;             // 358
		hkRefPtr<hknpShape>                                                    shapes[2];                  // 360
		float                                                                  radius;                     // 370
		float                                                                  height;                     // 374
		float                                                                  destRadius;                 // 378
		float                                                                  lodDistance;                // 37C
		REX::EnumSet<CHARACTER_SIZE, std::int32_t>                             size;                       // 380
		std::uint32_t                                                          priority;                   // 384
		std::int32_t                                                           supportCount;               // 388
		NiPointer<bhkNPCollisionObject>                                        supportBody;                // 390
		float                                                                  bumpedForce;                // 398
		NiPointer<bhkNPCollisionObject>                                        bumpedBody;                 // 3A0
		NiPointer<bhkNPCollisionObject>                                        bumpedCharCollisionObject;  // 3A8
		BSTHashMap<std::uint32_t, float>                                       bumpedBodyIdExpirationM;    // 3B0
		void*                                                                  userData;                   // 3E0
		BSTHashMap<bhkNPCollisionObject*, DamageImpactData*>                   damageImpacts;              // 3E8
		float                                                                  maxSlope;                   // 418
		std::uint32_t                                                          supportMaterial;            // 41C
		REX::EnumSet<COL_LAYER, std::int32_t>                                  supportLayer;               // 420
		float                                                                  stepHeight;                 // 424
		float                                                                  stepHeightMod;              // 428
		float                                                                  stepHeightModTimer;         // 42C
		const float                                                            castDepthC;                 // 430
		std::uint32_t                                                          numCollisions;              // 434
		std::uint32_t                                                          stickyCollisionGroup;       // 438
		bool                                                                   allSurfacesStopped;         // 43C
		bool                                                                   stickyCollisions;           // 43D
		bool                                                                   fakeSupport;                // 43E
		bool                                                                   calculatePitch;             // 43F
		bool                                                                   useBumper;                  // 440
		bool                                                                   hasBumper;                  // 441
		bool                                                                   inAirPreMove;               // 442
	};
	static_assert(sizeof(bhkCharacterController) == 0x450);
}
