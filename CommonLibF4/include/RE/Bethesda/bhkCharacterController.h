#pragma once

#include "RE/Bethesda/BSBound.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpCharacterContext.h"
#include "RE/Havok/hknpCharacterProxy.h"
#include "RE/Havok/hknpCharacterState.h"
#include "RE/Havok/hknpCharacterSurfaceInfo.h"
#include "RE/NetImmerse/NiCollisionObject.h"
#include "RE/NetImmerse/NiExtraData.h"
#include "RE/NetImmerse/NiFlags.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class hknpConvexShape;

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
	/**
	 * A character controller's shapes, by their index in bhkCharacterController::shapes.
	 */
	enum class SHAPE_TYPES
	{
		kCapsule = 0,
		kCustom = 0,
		kConvex = 1,  // CreatePencilShape's, alone or in a compound
		kNumTypes = 2,
		kInvalid = 2
	};

	class bhkCharacterControllerCinfo;
	class bhkCharacterMoveFinishEvent;
	class bhkCharacterStateChangeEvent;
	class bhkICharOrientationController;
	class bhkNonSupportContactEvent;
	class bhkNPCollisionObject;
	class bhkPhysicsSystem;
	class bhkWorld;
	struct hkContactPoint;
	class hkAabb;
	class NiAVObject;
	struct hknpBody;
	struct hknpMotion;
	class hknpBSWorld;
	class hknpConvexPolytopeShape;
	class hknpShape;

	/**
	 * Makes the shapes of the character controllers, and keeps them for the next of the same size.
	 */
	class bhkCharacterControllerShapeManager
	{
	public:
		/**
		 * What a hull was made from.
		 */
		struct ConvexKey
		{
		public:
			// members
			NiPoint3 top;           // 00
			NiPoint3 bottom;        // 0C
			float    radius;        // 18
			float    stepHeight;    // 1C
			bool     shrinkConvex;  // 20
		};
		static_assert(sizeof(ConvexKey) == 0x24);

		/**
		 * What a capsule was made from.
		 */
		struct CapsuleKey
		{
		public:
			// members
			NiPoint3 from;    // 00
			NiPoint3 to;      // 0C
			float    radius;  // 18
		};
		static_assert(sizeof(CapsuleKey) == 0x1C);

		/**
		 * An upright actor's hull: a tip below, two rings of eight and a low top, 18 points in all. The two ends and the
		 * radius are in game units; a_step, in Havok's, lifts the lower ring. a_inset leaves room for the engine's margin.
		 * The shape has one reference, which RemoveReference gives back.
		 */
		[[nodiscard]] static hknpConvexPolytopeShape* CreatePencilShape(const NiPoint3A& a_upper, const NiPoint3A& a_lower, float a_radius, float a_step, bool a_inset)
		{
			// the engine's is a member function that never reads its object
			using func_t = hknpConvexPolytopeShape* (*)(bhkCharacterControllerShapeManager*, const NiPoint3A&, const NiPoint3A&, float, float, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(1093988, 2278281) };  // VR: tested
			return func(nullptr, a_upper, a_lower, a_radius, a_step, a_inset);
		}

		/**
		 * The capsule between two points, made at its first use and kept for the next controller of that size.
		 */
		[[nodiscard]] hknpShape* GetCapsuleShape(NiPoint3& a_from, NiPoint3& a_to, float a_radius)
		{
			using func_t = decltype(&bhkCharacterControllerShapeManager::GetCapsuleShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(1526865, 2278282) };  // VR: tested
			return func(this, a_from, a_to, a_radius);
		}

		/**
		 * The one object, or null.
		 */
		[[nodiscard]] static bhkCharacterControllerShapeManager* GetSingleton()
		{
			static REL::Relocation<bhkCharacterControllerShapeManager**> singleton{ REL::RelocationID(654574, 2704817, 654574, 2704817) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint32_t                unk000;              // 00
		ConvexKey                    convexKeys[10];      // 04
		hkRefPtr<hknpConvexShape>    convexShapes[10];    // 170
		std::uint32_t                currentConvexSlot;   // 1C0 - the next to be written
		CapsuleKey                   capsuleKeys[10];     // 1C4
		hkRefPtr<hkReferencedObject> capsuleShapes[10];   // 2E0
		std::uint32_t                currentCapsuleSlot;  // 330
		BSReadWriteLock              lock;                // 334
	};

	struct DamageImpactData;
	class MoveData;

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

			NUM_PRESETS,
			INVALID = 0xFFFF  ///< What a motion's creation info starts with; the engine makes it DYNAMIC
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

		// The bits of flags. kSetLocalPos, kResetPos, kSyncOnUpdate and kDismemberedLimb were read in the engine's code; the
		// other names are libxse's.
		enum class Flag : std::uint16_t
		{
			kNotifyPos = 1u << 2,
			kSetLocalPos = 1u << 3,  // the physics writes the node's local transform, not only the world one
			kUseVelPos = 1u << 5,
			kResetPos = 1u << 6,
			kSyncOnUpdate = 1u << 7,
			kAnimTargeted = 1u << 10,
			kDismemberedLimb = 1u << 11
		};

		enum class TRANSCHANGEFLAGS : std::uint32_t
		{
			kNone = 0,
			kPos = 1u << 0,
			kRot = 1u << 1
		};

		// add
		void LockMotionImpl()  // 2C
		{
			REL::RelocateVirtual<decltype(&bhkNPCollisionObjectBase::LockMotionImpl)>(0x2C, 0x2E, this);
		}

		/**
		 * Moves the owner node to a_transform and updates it: its local transform when kSetLocalPos is set, else its world
		 * one. a_transform is in game units, as a node's. Nothing without an owner node. The physics calls it after a step
		 * for each body it moved.
		 */
		void SetSceneGraphTransformAndNotify(const NiTransform& a_transform)
		{
			using func_t = decltype(&bhkNPCollisionObjectBase::SetSceneGraphTransformAndNotify);
			static REL::Relocation<func_t> func{ REL::VariantID(1001621, 2277905, 0x1E06B00) };  // VR: tested
			return func(this, a_transform);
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

		/**
		 * A new collision object without a physics system, with no reference on it yet.
		 */
		[[nodiscard]] static bhkNPCollisionObject* CreateObject()
		{
			using func_t = decltype(&bhkNPCollisionObject::CreateObject);
			static REL::Relocation<func_t> func{ REL::VariantID(1264820, 2277912, 0x1E07240) };  // VR: verified
			return func();
		}

		/**
		 * The body to read, or nullptr before CreateInstance. It crashes without a physics system. The pointer is into the
		 * world's array, which moves when it grows: use it under the world's lock, and keep the ID.
		 */
		[[nodiscard]] const hknpBody* GetBody() const
		{
			using func_t = decltype(&bhkNPCollisionObject::GetBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(1127049, 2277926) };  // VR: tested
			return func(this);
		}

		/**
		 * GetBody for a change of the body, under the world's write lock.
		 */
		[[nodiscard]] hknpBody* AccessBody()
		{
			using func_t = decltype(&bhkNPCollisionObject::AccessBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(1206897, 2277927) };  // VR: tested
			return func(this);
		}

		/**
		 * The ID of its body in the world, 0x7FFFFFFF without one.
		 */
		[[nodiscard]] hknpBodyId GetBodyId() const
		{
			using func_t = hknpBodyId* (*)(const bhkNPCollisionObject*, hknpBodyId*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1286222, 2277928) };  // VR: tested
			hknpBodyId                     result{};
			func(this, &result);
			return result;
		}

		/**
		 * The world its body is in, or nullptr.
		 */
		[[nodiscard]] hknpBSWorld* AccessWorld()
		{
			using func_t = decltype(&bhkNPCollisionObject::AccessWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(222310, 2277931) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bhkPhysicsSystem* GetPhysicsSystem() const { return spSystem.get(); }

		/**
		 * Takes a reference on the system and gives back the one on the system before. The system is counted as a
		 * NiRefObject, which its class says only in bhkPhysicsSystem.h.
		 */
		void SetPhysicsSystem(bhkPhysicsSystem* a_system) { reinterpret_cast<NiPointer<NiRefObject>&>(spSystem).reset(reinterpret_cast<NiRefObject*>(a_system)); }

		/**
		 * Moves a keyframed body to a pose in Havok's units, reached after a_deltaTime seconds, or at once when its motion's
		 * speed limits don't allow that. False without a body or a time above 0. It crashes without a physics system.
		 */
		bool ApplyHardKeyframe(const hkTransformf& a_transform, float a_deltaTime)
		{
			using func_t = decltype(&bhkNPCollisionObject::ApplyHardKeyframe);
			static REL::Relocation<func_t> func{ REL::RelocationID(485130, 2277943) };  // VR: tested
			return func(this, a_transform, a_deltaTime);
		}

		/**
		 * False, and a_velocityOut left alone, when there is no body. It crashes without a physics system.
		 */
		bool GetLinearVelocity(hkVector4f& a_velocityOut)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetLinearVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1099771, 2277932) };  // VR: tested
			return func(this, a_velocityOut);
		}

		/**
		 * Whether a constraint of its physics system holds the body to another as the child.
		 */
		[[nodiscard]] bool IsBodyConstrainedChild()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsBodyConstrainedChild);
			static REL::Relocation<func_t> func{ REL::RelocationID(268211, 2277955) };  // VR: tested
			return func(this);
		}

		void CopyMembers(bhkNPCollisionObject* from, NiCloningProcess& cp)
		{
			using func_t = decltype(&bhkNPCollisionObject::CopyMembers);
			static REL::Relocation<func_t> func{ REL::RelocationID(1558409, 2277907) };
			func(this, from, cp);
		}

		static bhkNPCollisionObject* Getbhk(bhkWorld* world, hknpBodyId& bodyId)
		{
			using func_t = bhkNPCollisionObject* (*)(bhkWorld*, hknpBodyId&);
			static REL::Relocation<func_t> func{ REL::RelocationID(730034, 2277920) };  // VR: checked
			return func(world, bodyId);
		}

		static bhkNPCollisionObject* Getbhk(hknpBSWorld* a_world, const hknpBodyId& a_bodyId)
		{
			using func_t = bhkNPCollisionObject* (*)(hknpBSWorld*, const hknpBodyId&);
			static REL::Relocation<func_t> func{ REL::RelocationID(823017, 2277919) };  // VR: checked
			return func(a_world, a_bodyId);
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
			static REL::Relocation<func_t> func{ REL::RelocationID(301531, 2277933) };  // VR: checked
			return func(this, a_velocity);
		}

		void SetAngularVelocity(hkVector4f& a_velocity)
		{
			using func_t = decltype(&bhkNPCollisionObject::SetAngularVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(287752, 2277935) };  // VR: checked
			return func(this, a_velocity);
		}

		void SetVelocity(hkVector4f& a_linearVelocity, hkVector4f& a_angularVelocity)
		{
			using func_t = decltype(&bhkNPCollisionObject::SetVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(713376, 2277937) };  // VR: checked
			return func(this, a_linearVelocity, a_angularVelocity);
		}

		/**
		 * The body's linear velocity of the previous physics step. Returns false, and leaves a_velocityOut as it was, when the
		 * body is in no world.
		 */
		bool GetPreviousLinearVelocity(hkVector4f& a_velocityOut)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetPreviousLinearVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(353575, 2277938) };  // VR: checked
			return func(this, a_velocityOut);
		}

		void ApplyLinearImpulse(hkVector4f& a_impulse)
		{
			using func_t = decltype(&bhkNPCollisionObject::ApplyLinearImpulse);
			static REL::Relocation<func_t> func{ REL::RelocationID(858124, 2277940) };  // VR: checked
			return func(this, a_impulse);
		}

		void ApplyPointImpulseAt(hkVector4f& a_impulse, hkVector4f& a_point)
		{
			using func_t = decltype(&bhkNPCollisionObject::ApplyPointImpulseAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(844417, 2277942) };  // VR: checked
			return func(this, a_impulse, a_point);
		}

		void SetMass(float a_mass)
		{
			using func_t = decltype(&bhkNPCollisionObject::SetMass);
			static REL::Relocation<func_t> func{ REL::RelocationID(70998, 2277947) };  // VR: checked
			return func(this, a_mass);
		}

		/**
		 * The word of its body's CFilter, or of the body's template before there is one; 0xFFFFFFFF without either. The game
		 * returns the CFilter through a hidden pointer.
		 */
		std::uint32_t GetCollisionFilterInfo() const
		{
			using func_t = CFilter* (*)(const bhkNPCollisionObject*, CFilter*);
			static REL::Relocation<func_t> func{ REL::RelocationID(229984, 2277949) };  // VR: checked
			CFilter                        result{};
			return func(this, &result)->filter;
		}

		/**
		 * The center of mass of its body's motion, in Havok's units: true, or false without a world (a_centerOut untouched).
		 */
		bool GetCenterOfMassInWorld(hkVector4f& a_centerOut)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetCenterOfMassInWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(122876, 2277951) };  // VR: checked
			return func(this, a_centerOut);
		}

		/**
		 * A collision object for body a_bodyIndex of a_system, which it takes a reference on (none for nullptr), with no
		 * owner node and kSyncOnUpdate set, on the game's heap. It has no reference yet: put it in a NiPointer.
		 */
		[[nodiscard]] static bhkNPCollisionObject* Create(std::uint32_t a_bodyIndex, bhkPhysicsSystem* a_system)
		{
			auto* memory = RE::malloc<bhkNPCollisionObject>();
			return memory ? memory->ctor(a_bodyIndex, a_system) : nullptr;
		}

		/**
		 * The collision object of a node, or nullptr when it has none or another kind.
		 */
		[[nodiscard]] static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* a_object)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetbhkNPCollisionObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1075179, 2277921) };  // VR: tested
			return func(a_object);
		}

		/**
		 * The collision object a body belongs to: its userData, nullptr for a body the game didn't make.
		 */
		[[nodiscard]] static bhkNPCollisionObject* Getbhk(const hknpBody& a_body)
		{
			using func_t = decltype(static_cast<bhkNPCollisionObject* (*)(const hknpBody&)>(&bhkNPCollisionObject::Getbhk));
			static REL::Relocation<func_t> func{ REL::RelocationID(384125, 2277918) };  // VR: tested
			return func(a_body);
		}

		/**
		 * Sets kResetPos on the collision objects under a_object: each body goes back to where its node is at a later
		 * update, not in this call.
		 * @param a_unused  The game's code doesn't read it
		 */
		static void ResetSim(NiAVObject* a_object, bool a_unused = false)
		{
			using func_t = decltype(&bhkNPCollisionObject::ResetSim);
			static REL::Relocation<func_t> func{ REL::RelocationID(358157, 2277966) };  // VR: tested
			return func(a_object, a_unused);
		}

		/**
		 * The world its body is in, or nullptr. AccessWorld is the same for a change.
		 */
		[[nodiscard]] const hknpBSWorld* GetWorld() const
		{
			using func_t = decltype(&bhkNPCollisionObject::GetWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(926846, 2277930) };  // VR: tested
			return func(this);
		}

		/**
		 * False, and a_velocityOut left alone, when there is no body. It crashes without a physics system.
		 */
		bool GetAngularVelocity(hkVector4f& a_velocityOut)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetAngularVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1085886, 2277934) };  // VR: tested
			return func(this, a_velocityOut);
		}

		/**
		 * Both velocities at once; false, and both left alone, when there is no body. It crashes without a physics system.
		 */
		bool GetVelocity(hkVector4f& a_linearOut, hkVector4f& a_angularOut)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetVelocity);
			static REL::Relocation<func_t> func{ REL::VariantID(1072108, 2277936, 0x1E08200) };  // VR: tested
			return func(this, a_linearOut, a_angularOut);
		}

		/**
		 * Turns its body by an angular impulse in Havok's units; false when the object isn't in a world.
		 */
		bool ApplyAngularImpulse(hkVector4f& a_impulse)
		{
			using func_t = decltype(&bhkNPCollisionObject::ApplyAngularImpulse);
			static REL::Relocation<func_t> func{ REL::RelocationID(60083, 2277941) };  // VR: checked
			return func(this, a_impulse);
		}

		/**
		 * Its body's bounding box in Havok's units; false without a body. It crashes without a physics system.
		 */
		bool GetAabb(hkAabb& a_aabbOut)
		{
			using func_t = decltype(&bhkNPCollisionObject::GetAabb);
			static REL::Relocation<func_t> func{ REL::RelocationID(1156327, 2277965) };  // VR: tested
			return func(this, a_aabbOut);
		}

		/**
		 * Its body's mass: 0 for an infinite one, or without a body.
		 */
		[[nodiscard]] float GetMass()
		{
			using func_t = decltype(&bhkNPCollisionObject::GetMass);
			static REL::Relocation<func_t> func{ REL::RelocationID(962058, 2277946) };  // VR: tested
			return func(this);
		}

		/**
		 * The mass its body's motion template has in the physics system's data.
		 */
		[[nodiscard]] float GetMassFromSystemData()
		{
			using func_t = decltype(&bhkNPCollisionObject::GetMassFromSystemData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1466745, 2277948) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether its body's material is a trigger (hknpMaterial::triggerType isn't kNone).
		 */
		[[nodiscard]] bool IsTrigger()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsTrigger);
			static REL::Relocation<func_t> func{ REL::RelocationID(1345664, 2277952) };  // VR: tested
			return func(this);
		}

		// The body's flags; the first three are true without a body.
		[[nodiscard]] bool IsBodyStatic()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsBodyStatic);
			static REL::Relocation<func_t> func{ REL::RelocationID(53993, 2277959) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsBodyKeyframed()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsBodyKeyframed);
			static REL::Relocation<func_t> func{ REL::RelocationID(1277107, 2277960) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsBodyStaticOrKeyframed()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsBodyStaticOrKeyframed);
			static REL::Relocation<func_t> func{ REL::RelocationID(413143, 2277958) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsActive()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(917774, 2277961) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the physics system has an instance, so the body is made.
		 */
		[[nodiscard]] bool HasInstance() const
		{
			using func_t = decltype(&bhkNPCollisionObject::HasInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(278806, 2277964) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsAddedToWorld()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsAddedToWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(558744, 2277962) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the body has the flag 0x40000 the game gives a body it adds from its pending list. The flag stays once
		 * the body is in the world: a placed object's body still had it with IsAddedToWorld true.
		 */
		[[nodiscard]] bool IsPendingAddToWorld()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsPendingAddToWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(199545, 2277963) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether its body is one of several bodies attached to one motion (its nextAttachedBodyId names another body),
		 * not whether its shape is a compound shape. Without a body, the system's data says it.
		 */
		[[nodiscard]] bool IsCompoundBody()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsCompoundBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(1052331, 2277956) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a constraint of its physics system holds the body, as either of the two. Constraints of type 0xB don't count.
		 */
		[[nodiscard]] bool IsBodyConstrained()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsBodyConstrained);
			static REL::Relocation<func_t> func{ REL::RelocationID(1066019, 2277954) };  // VR: verified
			return func(this);
		}

		[[nodiscard]] bool IsBodyConstrainedToWorld()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsBodyConstrainedToWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(1425140, 2277953) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsBodyFirstAttachedToMotion()
		{
			using func_t = decltype(&bhkNPCollisionObject::IsBodyFirstAttachedToMotion);
			static REL::Relocation<func_t> func{ REL::RelocationID(599988, 2277957) };  // VR: tested
			return func(this);
		}

		/**
		 * Removes a property of its body by its key; false without a body.
		 */
		bool RemoveProperty(std::uint16_t a_key)
		{
			using func_t = decltype(&bhkNPCollisionObject::RemoveProperty);
			static REL::Relocation<func_t> func{ REL::RelocationID(807978, 2277969) };  // VR: tested
			return func(this, a_key);
		}

		/**
		 * Sets kResetPos and kSyncOnUpdate, lets the object take its node's pose, then clears kResetPos and keeps
		 * kSyncOnUpdate only for a dismembered limb.
		 */
		void ForceNoSync()
		{
			using func_t = decltype(&bhkNPCollisionObject::ForceNoSync);
			static REL::Relocation<func_t> func{ REL::RelocationID(1476021, 2277914) };  // VR: tested
			return func(this);
		}

		/**
		 * Lets go of the physics system's instance, with its bodies. Nothing without one.
		 */
		void ReleaseSystemInstance()
		{
			using func_t = decltype(&bhkNPCollisionObject::ReleaseSystemInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(9254, 2277970) };  // VR: tested
			return func(this);
		}

		/**
		 * The engine's copy of the body's transform to the object, empty on every runtime: it changes nothing.
		 */
		void HktoNiTransform()
		{
			using func_t = decltype(&bhkNPCollisionObject::HktoNiTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(1061402, 2721660) };  // VR: tested
			return func(this);
		}

	private:
		bhkNPCollisionObject* ctor(std::uint32_t a_bodyIndex, bhkPhysicsSystem* a_system)
		{
			using func_t = decltype(&bhkNPCollisionObject::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(238994, 2277915) };  // VR: verified
			return func(this, a_bodyIndex, a_system);
		}

	public:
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

		/**
		 * bhkNPCollisionObject::Create of this kind.
		 */
		[[nodiscard]] static bhkNPCollisionObjectUnlinked* Create(std::uint32_t a_bodyIndex, bhkPhysicsSystem* a_system)
		{
			auto* memory = RE::malloc<bhkNPCollisionObjectUnlinked>();
			return memory ? memory->ctor(a_bodyIndex, a_system) : nullptr;
		}

		// On a node: the unlinked collision objects that follow it.
		class __declspec(novtable) LinkExtraData :
			public NiExtraData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::bhkNPCollisionObjectUnlinked__LinkExtraData };
			static constexpr auto VTABLE{ VTABLE::bhkNPCollisionObjectUnlinked__LinkExtraData };

			// members
			BSTSet<NiPointer<bhkNPCollisionObjectUnlinked>> linkedCollisionObjSet;  // 18
		};
		static_assert(sizeof(LinkExtraData) == 0x48);

	private:
		bhkNPCollisionObjectUnlinked* ctor(std::uint32_t a_bodyIndex, bhkPhysicsSystem* a_system)
		{
			using func_t = decltype(&bhkNPCollisionObjectUnlinked::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(262019, 2277973) };  // VR: tested
			return func(this, a_bodyIndex, a_system);
		}
	};
	static_assert(sizeof(bhkNPCollisionObjectUnlinked) == 0x30);

	/**
	 * A collision object without a body of its own, for a node that moves with another object's body.
	 */
	class __declspec(novtable) bhkNPCollisionProxyObject :
		public bhkNPCollisionObjectBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkNPCollisionProxyObject };
		static constexpr auto VTABLE{ VTABLE::bhkNPCollisionProxyObject };

		/**
		 * A proxy of a_target, which it takes a reference on, on the game's heap. It has no reference yet: put it in a
		 * NiPointer.
		 */
		[[nodiscard]] static bhkNPCollisionProxyObject* Create(bhkNPCollisionObject& a_target, const NiTransform& a_transform)
		{
			auto* memory = RE::malloc<bhkNPCollisionProxyObject>();
			return memory ? memory->ctor(a_target, a_transform) : nullptr;
		}

		// members
		NiPointer<bhkNPCollisionObject> target;  // 20
		std::uint64_t                   pad28;   // 28
		NiTransform                     unk30;   // 30 - the constructor's a_transform

	private:
		bhkNPCollisionProxyObject* ctor(bhkNPCollisionObject& a_target, const NiTransform& a_transform)
		{
			using func_t = decltype(&bhkNPCollisionProxyObject::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(220867, 2277975) };  // VR: tested
			return func(this, a_target, a_transform);
		}
	};
	static_assert(sizeof(bhkNPCollisionProxyObject) == 0x70);

	// The bits of bhkCharacterController::flags.
	enum class CHARACTER_FLAGS : std::uint32_t
	{
		kQuadruped = 1u << 0,
		kNoGravityOnGround = 1u << 1,
		kTryStep = 1u << 2,
		kNoFriction = 1u << 3,
		kAllowJumpNoContact = 1u << 4,
		kStuckQuad = 1u << 5,
		kAnimAngleMod = 1u << 6,
		kHitDamage = 1u << 7,
		kSupport = 1u << 8,
		kHasPotentialSupportManifold = 1u << 9,
		kCanJump = 1u << 10,
		kChaseBip = 1u << 11,
		kFollowRagdoll = 1u << 12,
		kJumping = 1u << 13,
		kNotPushable = 1u << 14,
		kCheckSupport = 1u << 16,
		kNoSim = 1u << 17,
		kFarAway = 1u << 18,
		kOnStilts = 1u << 19,
		kQuickSimulate = 1u << 20,
		kRecordHits = 1u << 21,
		kComputeTiltPreIntegrate = 1u << 22,
		kShouldersUnderWater = 1u << 23,
		kOnStairs = 1u << 24,
		kCanPitch = 1u << 25,
		kCanRoll = 1u << 26,
		kNoCharacterCollisions = 1u << 27,
		kNotPushablePermanent = 1u << 28,
		kPossiblePathObstacle = 1u << 29,
		kShapeRequiresZRot = 1u << 30,
		kSwimAtWaterSurface = 1u << 31,
	};

	class __declspec(novtable) bhkCharacterController :
		public bhkNPCollisionObjectUnlinked,                 // 000
		public BSTEventSource<bhkCharacterMoveFinishEvent>,  // 030
		public BSTEventSource<bhkNonSupportContactEvent>,    // 088
		public BSTEventSource<bhkCharacterStateChangeEvent>  // 0E0
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterController };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterController };

		enum class CHARACTER_SIZE
		{
			kNormal = 0,
			kSized = 1,
			kSizing = 2
		};

		// What CheckGoodPos counts as in the way.
		struct CheckGoodType
		{
		public:
			// members
			bool checkDangerous;        // 0
			bool checkActors;           // 1
			bool checkGround;           // 2
			bool checkEnvironment;      // 3
			bool useHitToleranceCheck;  // 4
		};
		static_assert(sizeof(CheckGoodType) == 0x5);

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

		/**
		 * Stops the character's collisions and simulation (flag 0x20000 and the state manager's own state for it), or starts
		 * them again. Actor::DisableCollision uses it.
		 */
		void SetNoSim(bool a_noSim)
		{
			using func_t = decltype(&bhkCharacterController::SetNoSim);
			static REL::Relocation<func_t> func{ REL::RelocationID(40068, 2278226) };  // VR: tested
			return func(this, a_noSim);
		}

		/**
		 * Makes the controller's body immovable for others, by motion properties of its own, or dynamic again. It takes the
		 * world's write lock.
		 */
		void SetImmobile(bool a_immobile)
		{
			using func_t = decltype(&bhkCharacterController::SetImmobile);
			static REL::Relocation<func_t> func{ REL::RelocationID(905437, 2278203) };  // VR: tested
			return func(this, a_immobile);
		}

		/**
		 * How far the character has fallen since fallStartHeight, in game units: 0 when it isn't falling.
		 */
		[[nodiscard]] float GetFallDistance() const
		{
			using func_t = decltype(&bhkCharacterController::GetFallDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1091901, 2278200) };  // VR: tested
			return func(this);
		}

		/**
		 * The shape in use, or nullptr. It has no reference for the caller. Hides the collision object's GetShape.
		 */
		[[nodiscard]] hknpShape* GetShape()
		{
			using func_t = decltype(&bhkCharacterController::GetShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(117231, 2232658) };  // VR: tested
			return func(this);
		}

		/**
		 * What happens when the character runs into another one.
		 */
		void HandleBumpedCharacter(bhkCharacterController& a_other, const hkContactPoint& a_contact)
		{
			using func_t = decltype(&bhkCharacterController::HandleBumpedCharacter);
			static REL::Relocation<func_t> func{ REL::RelocationID(448223, 2278232) };  // VR: tested
			return func(this, a_other, a_contact);
		}

		/**
		 * Whether a body can hurt a character it hits: a dynamic one that is heavy enough, or a projectile.
		 */
		[[nodiscard]] static bool IsHurtfulBody(const hknpBody& a_body, const hknpMotion& a_motion)
		{
			using func_t = decltype(&bhkCharacterController::IsHurtfulBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(731633, 2278228) };  // VR: tested
			return func(a_body, a_motion);
		}

		/**
		 * Makes the character jump: to a_height, in game units.
		 */
		void Jump(float a_height)
		{
			using func_t = decltype(&bhkCharacterController::Jump);
			static REL::Relocation<func_t> func{ REL::RelocationID(1067306, 2278191) };  // VR: tested
			return func(this, a_height);
		}

		/**
		 * What happens when a body hits the character.
		 */
		void ProcessHurtfulBody(const hknpBodyId& a_bodyId, const hkContactPoint& a_contact)
		{
			using func_t = decltype(&bhkCharacterController::ProcessHurtfulBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(1553911, 2278231) };  // VR: tested
			return func(this, a_bodyId, a_contact);
		}

		/**
		 * The character's position in game units: GetPositionImpl with the centre offset applied, scaled out of Havok's.
		 */
		void GetPosition(NiPoint3& a_position) const
		{
			using func_t = decltype(&bhkCharacterController::GetPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1258370, 2226260) };  // VR: tested
			return func(this, a_position);
		}

		/**
		 * Switches the part of the shape that pushes other characters away.
		 */
		void SetBumperEnabled(bool a_enabled)
		{
			using func_t = decltype(&bhkCharacterController::SetBumperEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(414489, 2278199) };  // VR: tested
			return func(this, a_enabled);
		}

		/**
		 * Moves the character by a_distance, in game units, over a_seconds. A shorter push doesn't replace a running one.
		 */
		void SetVelocityModifier(const NiPoint3A& a_distance, float a_seconds)
		{
			using func_t = decltype(&bhkCharacterController::SetVelocityModifier);
			static REL::Relocation<func_t> func{ REL::RelocationID(60014, 2278213) };  // VR: tested
			return func(this, a_distance, a_seconds);
		}

		/**
		 * Warps the character to a position in game units (SetPositionImpl).
		 */
		void SetPosition(const NiPoint3& a_position)
		{
			using func_t = decltype(&bhkCharacterController::SetPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(286114, 2278185) };  // VR: verified
			return func(this, a_position);
		}

		/**
		 * Sets the collision group of the character's filter.
		 */
		void SetCollisionGroup(std::uint32_t a_group)
		{
			using func_t = decltype(&bhkCharacterController::SetCollisionGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(801609, 2278192) };  // VR: tested
			return func(this, a_group);
		}

		/**
		 * Forgets what the controller stood on and touched at the last step, as after a teleport.
		 */
		void ClearPreviousStepCachedData()
		{
			using func_t = decltype(&bhkCharacterController::ClearPreviousStepCachedData);
			static REL::Relocation<func_t> func{ REL::RelocationID(365634, 2278188) };  // VR: tested
			return func(this);
		}

		/**
		 * The radius of a capsule's or a ball's shape, else the one it was made with. In Havok's units.
		 */
		[[nodiscard]] float GetRadius() const
		{
			using func_t = decltype(&bhkCharacterController::GetRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(601329, 2278197) };  // VR: tested
			return func(this);
		}

		/**
		 * True for a bhkCharRigidBodyController's body, false for a proxy.
		 */
		[[nodiscard]] bool IsRBController() const
		{
			using func_t = decltype(&bhkCharacterController::IsRBController);
			static REL::Relocation<func_t> func{ REL::RelocationID(293698, 2278202) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets rotMod and rotModTime, unless a stronger one is there.
		 */
		void SetRotationModifier(float a_modifier, float a_time)
		{
			using func_t = decltype(&bhkCharacterController::SetRotationModifier);
			static REL::Relocation<func_t> func{ REL::RelocationID(1455947, 2278215) };  // VR: tested
			return func(this, a_modifier, a_time);
		}

		/**
		 * Sets stepHeightMod to 0.5 for 4 seconds (stepHeightModTimer).
		 */
		void EnableStepHeightMod()
		{
			using func_t = decltype(&bhkCharacterController::EnableStepHeightMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(246637, 2278209) };  // VR: tested
			return func(this);
		}

		/**
		 * The character whose body it is, or nullptr. It reads a property of the body, so any kind of controller is found.
		 */
		[[nodiscard]] static bhkCharacterController* GetCharController(hknpBSWorld* a_world, const hknpBodyId& a_bodyId)
		{
			using func_t = decltype(&bhkCharacterController::GetCharController);
			static REL::Relocation<func_t> func{ REL::RelocationID(286315, 2278234) };  // VR: tested
			return func(a_world, a_bodyId);
		}

		/**
		 * The material of the bumper's shape: the CRC of the name CharacterBumper. InitSDM sets it.
		 */
		[[nodiscard]] static std::uint32_t& GetBumperMaterial()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(1232984, 2704804, 0x65A4F44) };  // VR: checked
			return *data;
		}

		/**
		 * Moves the controller by one step of the physics: IntegrateStepImpl and what goes around it.
		 */
		void IntegrateStep(BSTArray<NiPointer<bhkNPCollisionObject>>* a_deferredReleaseColObjs)
		{
			using func_t = decltype(&bhkCharacterController::IntegrateStep);
			static REL::Relocation<func_t> func{ REL::RelocationID(184333, 2278243, 184333, 4492556) };  // VR: checked
			return func(this, a_deferredReleaseColObjs);
		}

		/**
		 * Moves the controller to where its owner wants it: the mover's whole input for a frame. The engine's result, a number
		 * from 0 to 2, isn't given; 1 is that nothing moved.
		 */
		void Move(MoveData& a_data)
		{
			using func_t = decltype(&bhkCharacterController::Move);
			static REL::Relocation<func_t> func{ REL::RelocationID(678028, 2278207) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * Sets the scale of the controller's shape.
		 */
		void SetSize(float a_size)
		{
			using func_t = decltype(&bhkCharacterController::SetSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(1305828, 2278196) };  // VR: checked
			return func(this, a_size);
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
		NiPoint3                                                               remainderDeltaWS;           // 25C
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

	/**
	 * The character controller of an actor that moves by a character proxy (the player's and most NPCs'). Its
	 * listener base gets the proxy's callbacks; ProcessConstraintsCallback is where it pushes and is pushed.
	 */
	class __declspec(novtable) bhkCharProxyController :
		public hknpCharacterProxyListener,  // 000
		public bhkCharacterController       // 010
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharProxyController };
		static constexpr auto VTABLE{ VTABLE::bhkCharProxyController };

		// override (hknpCharacterProxyListener)
		void ProcessConstraintsCallback(const hknpCharacterProxy* a_proxy, const hkArray<hknpCharacterProxyContact>& a_manifold, hkSimplexSolverInput& a_input) override;  // 04

		// The Havok proxy of its bhkCharacterProxy, a hknpBSCharacterProxy; null before the controller is set up.
		[[nodiscard]] hknpCharacterProxy* GetCharacterProxy() const noexcept { return characterProxy.proxy; }

		struct CharacterProxy
		{
		public:
			// members
			void*               vtable;    // 00 - bhkCharacterProxy's
			std::uint32_t       refCount;  // 08
			std::uint32_t       pad0C;     // 0C
			hknpCharacterProxy* proxy;     // 10 - hkRefPtr; bhkCharacterProxy::Init makes it
			std::uint64_t       pad18;     // 18
		};
		static_assert(sizeof(CharacterProxy) == 0x20);

		// members
		hkVector4f     predictedPosition;  // 460 - GetPredictedPositionImpl's answer, kept for the step: x is -FLT_MAX when there is none
		CharacterProxy characterProxy;     // 470 - a bhkCharacterProxy, made in place
		std::byte      collector[0x420];   // 490 - the bhkCharacterProxy's bhkCharacterPointCollector
		std::uint32_t  bumperShapeKey;     // 8B0 - of the bumper in the character's compound shape, 0xFFFFFFFF without one
		bool           isMovingFast;       // 8B4 - faster than about 22 of Havok's units a second
		std::uint8_t   pad8B5[3];          // 8B5
		void*          deferredCommands;   // 8B8 - the thread's, of bhkCharProxyManager, during its update
	};
	static_assert(sizeof(bhkCharProxyController) == 0x8C0);

	/**
	 * A character controller goes from one state to another: on the ground, jumping, in the air, climbing, flying, swimming.
	 */
	class bhkCharacterStateChangeEvent
	{
	public:
		// members
		REX::EnumSet<hknpCharacterState::hknpCharacterStateType, std::int32_t> oldState;  // 0
		REX::EnumSet<hknpCharacterState::hknpCharacterStateType, std::int32_t> newState;  // 4
	};
	static_assert(sizeof(bhkCharacterStateChangeEvent) == 0x8);

	/**
	 * A character controller touches a body it doesn't stand on.
	 */
	class bhkNonSupportContactEvent
	{
	public:
		// members
		hkVector4f    unk00;   // 00 - the contact's plane or point
		std::uint32_t bodyID;  // 10 - the other body
		void*         unk18;   // 18
	};
	static_assert(sizeof(bhkNonSupportContactEvent) == 0x20);
}
