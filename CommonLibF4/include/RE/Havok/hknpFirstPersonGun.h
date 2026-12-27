#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkTransformf;
	class hknpWorld;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpFirstPersonGun :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpFirstPersonGun };
		static constexpr auto VTABLE{ VTABLE::hknpFirstPersonGun };

		enum class Type : std::uint8_t
		{
			kInvalid = 0,
			kBallgun = 1,
			kGrenadegun = 2,
			kGravitygun = 3,
			kMountedballgun = 4,
			kTweakergun = 5,
			kMissilegun = 6,
			kRaycastgun = 7,
			kSpheregun = 8,
			kStickygun = 9,
			kNumTypes = 10
		};

		enum class KeyboardKey : std::uint8_t
		{
			kF1 = 112,
			kF2 = 113,
			kF3 = 114,
			kF4 = 115,
			kF5 = 116,
			kF6 = 117,
			kF7 = 118,
			kF8 = 119,
			kF9 = 120,
			kF10 = 121,
			kF11 = 122,
			kF12 = 123
		};

		// add
		virtual void        Unk_04();                                                          // 04
		virtual void        fireGun(hknpWorld* a_world, const hkTransformf& a_viewTransform);  // 05
		virtual void        StepGun();                                                         // 06 - PDB: hknpProjectileGun::stepGun(float,hknpWorld*,hknpBodyId,hkTransformf&,bool,bool)
		virtual void        Unk_07();                                                          // 07
		virtual const char* getName() const;                                                   // 08
		virtual void        Reset(hknpWorld* a_world);                                         // 09

		// members
		hkEnum<Type, std::uint8_t>        type;                 // 10
		hkStringPtr                       name;                 // 18
		hkEnum<KeyboardKey, std::uint8_t> keyboardKey;          // 20
		hkArray<void*>                    listeners;            // 28
		std::uint32_t                     collisionFilterInfo;  // 38
	};
	static_assert(sizeof(hknpFirstPersonGun) == 0x40);

	/**
	 * A hknpFirstPersonGun of the engine's.
	 */
	class __declspec(novtable) hknpProjectileGun :
		public hknpFirstPersonGun  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpProjectileGun };
		static constexpr auto VTABLE{ VTABLE::hknpProjectileGun };

		// add
		virtual void Unk_0A();                                                                                                                 // 0A
		virtual void OnUpdate(float a_value, hknpWorld* a_world, hknpBodyId a_bodyId, hkTransformf& a_transform, bool a_flag1, bool a_flag2);  // 0B
		virtual void DestroyAgedProjectiles();                                                                                                 // 0C - PDB: hknpProjectileGun::destroyAgedProjectiles(float)

		// members
		std::int32_t   maxProjectiles;  // 40 - default 5
		float          reloadTime;      // 44 - default 0.3
		float          reload;          // 48
		hkArray<void*> projectiles;     // 50
		void*          npWorld;         // 60
	};
	static_assert(sizeof(hknpProjectileGun) == 0x68);

	/**
	 * A hknpFirstPersonGun of the engine's.
	 */
	class __declspec(novtable) hknpBallGun :
		public hknpFirstPersonGun  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBallGun };
		static constexpr auto VTABLE{ VTABLE::hknpBallGun };

		// members
		float         bulletRadius;            // 40 - default 0.2
		float         bulletVelocity;          // 44 - default 40
		float         bulletMass;              // 48 - default 50
		float         damageMultiplier;        // 4C - default 50
		std::int32_t  maxBulletsInWorld;       // 50 - default 100
		hkVector4f    bulletOffsetFromCenter;  // 60
		void*         addedBodyIds;            // 70
		std::uint16_t materialId;              // 78
		std::uint16_t motionPropertiesId;      // 7A
		void*         bulletShape;             // 80
		std::uint32_t raiseContactEvents;      // 88
	};
	static_assert(sizeof(hknpBallGun) == 0x90);
}
