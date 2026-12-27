#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSGeometry.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiColorData.h"
#include "RE/NetImmerse/NiGeometry.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPSysCollider.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTArray.h"

namespace RE
{
	class NiGeometry;

	class BSTriShape;
	class NiAVObject;
	class NiBound;
	class NiParticleSystem;
	class NiPSysRotationModifier;
	class NiPSysSpawnModifier;

	/**
	 * One step of a particle system: makes, moves, colours or removes its particles.
	 */
	class __declspec(novtable) NiPSysModifier :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysModifier };

		// members
		BSFixedString     name;    // 10
		std::uint32_t     order;   // 18 - the system updates its modifiers in this order
		std::uint32_t     pad1C;   // 1C
		NiParticleSystem* target;  // 20
		bool              active;  // 28
	};
	static_assert(sizeof(NiPSysModifier) == 0x30);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysSpawnModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysSpawnModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysSpawnModifier };

		// members
		std::uint16_t numSpawnGenerations;  // 30
		float         percentageSpawned;    // 34
		std::uint16_t minNumToSpawn;        // 38
		std::uint16_t maxNumToSpawn;        // 3A
		float         spawnSpeedChaos;      // 3C
		float         spawnDirChaos;        // 40
		float         lifeSpan;             // 44
		float         lifeSpanVar;          // 48
	};
	static_assert(sizeof(NiPSysSpawnModifier) == 0x50);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) BSPSysInheritVelocityModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysInheritVelocityModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysInheritVelocityModifier };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPSysInheritVelocityModifier };

		// members
		NiAVObject* emitter;             // 30
		NiPoint3    previousPosition;    // 38
		NiPoint3    currentVelocity;     // 44
		float       previousUpdateTime;  // 50
		float       chanceToInherit;     // 54
		float       velocityMultiplier;  // 58
		float       velocityVariation;   // 5C
	};
	static_assert(sizeof(BSPSysInheritVelocityModifier) == 0x60);

	/**
	 * Makes fewer and other sized particles the further the system is.
	 */
	class __declspec(novtable) BSPSysLODModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysLODModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysLODModifier };

		// members
		float beginDistance;  // 30 - from here the two scales go from 1 to their end values
		float endDistance;    // 34
		float endEmitScale;   // 38
		float endSize;        // 3C
	};
	static_assert(sizeof(BSPSysLODModifier) == 0x40);

	/**
	 * Keeps the particles in a box: one that leaves it comes back in on the other side.
	 */
	class __declspec(novtable) BSPSysRecycleBoundModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysRecycleBoundModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysRecycleBoundModifier };

		// members
		NiPoint3    boundOffset;   // 30 - in bound's space
		NiPoint3    boundExtents;  // 3C
		NiAVObject* bound;         // 48
	};
	static_assert(sizeof(BSPSysRecycleBoundModifier) == 0x50);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) BSPSysScaleModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysScaleModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysScaleModifier };

		// members
		NiPointer<NiRefObject> scales;  // 30 - what turns a particle's age over its life span into its size
	};
	static_assert(sizeof(BSPSysScaleModifier) == 0x38);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) BSPSysSimpleColorModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysSimpleColorModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysSimpleColorModifier };

		// members
		NiColorA     color1;              // 30
		NiColorA     color2;              // 40
		NiColorA     color3;              // 50
		float        fadeInPercent;       // 60
		float        fadeOutPercent;      // 64
		float        color1EndPercent;    // 68
		float        color1StartPercent;  // 6C
		float        color2EndPercent;    // 70
		float        color2StartPercent;  // 74
		std::uint8_t unk78;               // 78
	};
	static_assert(sizeof(BSPSysSimpleColorModifier) == 0x80);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) BSPSysStripUpdateModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysStripUpdateModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysStripUpdateModifier };

		// members
		float updateDeltaTime;  // 30 - a strip gets a new point after so many seconds
	};
	static_assert(sizeof(BSPSysStripUpdateModifier) == 0x38);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) BSPSysSubTexModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysSubTexModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysSubTexModifier };

		// members
		float startFrame;           // 30
		float startFrameFudge;      // 34
		float endFrame;             // 38
		float loopStartFrame;       // 3C
		float loopStartFrameFudge;  // 40
		float frameCount;           // 44
		float frameCountFudge;      // 48
	};
	static_assert(sizeof(BSPSysSubTexModifier) == 0x50);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) BSParentVelocityModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSParentVelocityModifier };
		static constexpr auto VTABLE{ VTABLE::BSParentVelocityModifier };

		// members
		float    lastTimeDelta;  // 30
		float    lastTime;       // 34
		float    damping;        // 38 - times the parent's velocity
		NiPoint3 lastPosition;   // 3C
		NiPoint3 lastVelocity;   // 48
	};
	static_assert(sizeof(BSParentVelocityModifier) == 0x58);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) BSWindModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSWindModifier };
		static constexpr auto VTABLE{ VTABLE::BSWindModifier };

		// members
		float strength;  // 30
	};
	static_assert(sizeof(BSWindModifier) == 0x38);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysAgeDeathModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysAgeDeathModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysAgeDeathModifier };

		// members
		bool                 spawnOnDeath;   // 30
		NiPSysSpawnModifier* spawnModifier;  // 38
	};
	static_assert(sizeof(NiPSysAgeDeathModifier) == 0x40);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysFieldModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysFieldModifier };

		// members
		NiAVObject* fieldObject;     // 30
		float       magnitude;       // 38
		float       attenuation;     // 3C
		bool        useMaxDistance;  // 40
		float       maxDistance;     // 44
		float       maxDistanceSqr;  // 48
	};
	static_assert(sizeof(NiPSysFieldModifier) == 0x50);

	/**
	 * A NiPSysFieldModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysAirFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysAirFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysAirFieldModifier };

		// members
		NiPoint3 lastFieldPosition;  // 50
		float    lastUpdateTime;     // 5C
		NiPoint3 direction;          // 60
		NiPoint3 unitDirection;      // 6C
		float    airFriction;        // 78
		float    inheritVelocity;    // 7C
		bool     inheritRotation;    // 80
		bool     componentOnly;      // 81
		bool     enableSpread;       // 82
		float    spread;             // 84
	};
	static_assert(sizeof(NiPSysAirFieldModifier) == 0x88);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysBombModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysBombModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysBombModifier };

		// members
		NiAVObject*   bombObject;    // 30
		NiPoint3      bombAxis;      // 38
		float         decay;         // 44
		float         deltaV;        // 48
		std::uint32_t decayType;     // 4C
		std::uint32_t symmetryType;  // 50
	};
	static_assert(sizeof(NiPSysBombModifier) == 0x58);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysBoundUpdateModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysBoundUpdateModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysBoundUpdateModifier };

		// members
		std::int16_t  updateSkip;   // 30 - -1: by the number of particles
		std::uint16_t updateCount;  // 32 - which of the rounds this update does
		NiBound*      skipBounds;   // 38 - one for each round
	};
	static_assert(sizeof(NiPSysBoundUpdateModifier) == 0x40);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysColliderManager :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysColliderManager };
		static constexpr auto VTABLE{ VTABLE::NiPSysColliderManager };

		// members
		NiPointer<NiPSysCollider> collider;  // 30 - the first; each has the next one
	};
	static_assert(sizeof(NiPSysColliderManager) == 0x38);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysColorModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysColorModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysColorModifier };

		// members
		NiPointer<NiColorData> colorData;  // 30
		float                  loKeyTime;  // 38
		float                  hiKeyTime;  // 3C
	};
	static_assert(sizeof(NiPSysColorModifier) == 0x40);

	/**
	 * A NiPSysFieldModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysDragFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysDragFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysDragFieldModifier };

		// members
		bool     useDirection;  // 50
		NiPoint3 direction;     // 54
	};
	static_assert(sizeof(NiPSysDragFieldModifier) == 0x60);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysDragModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysDragModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysDragModifier };

		// members
		NiAVObject* dragObject;    // 30
		NiPoint3    dragAxis;      // 38
		float       percentage;    // 44
		float       range;         // 48
		float       rangeFalloff;  // 4C
	};
	static_assert(sizeof(NiPSysDragModifier) == 0x50);

	/**
	 * A NiPSysFieldModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysGravityFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysGravityFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysGravityFieldModifier };

		// members
		NiPoint3 direction;      // 50
		NiPoint3 unitDirection;  // 5C
	};
	static_assert(sizeof(NiPSysGravityFieldModifier) == 0x68);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysGravityModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysGravityModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysGravityModifier };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysGravityModifier };

		// members
		NiAVObject*   gravityObject;    // 30
		NiPoint3      gravityAxis;      // 38
		float         decay;            // 44
		float         strength;         // 48
		std::uint32_t forceType;        // 4C
		float         turbulence;       // 50
		float         turbulenceScale;  // 54
		bool          worldAligned;     // 58
	};
	static_assert(sizeof(NiPSysGravityModifier) == 0x60);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysGrowFadeModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysGrowFadeModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysGrowFadeModifier };

		// members
		float         growTime;        // 30
		std::uint16_t growGeneration;  // 34
		float         fadeTime;        // 38
		std::uint16_t fadeGeneration;  // 3C
		float         baseScale;       // 40
	};
	static_assert(sizeof(NiPSysGrowFadeModifier) == 0x48);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysMeshUpdateModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysMeshUpdateModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysMeshUpdateModifier };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysMeshUpdateModifier };

		// members
		NiTObjectArray<NiPointer<NiAVObject>> meshes;  // 30 - one for each generation
	};
	static_assert(sizeof(NiPSysMeshUpdateModifier) == 0x48);

	/**
	 * A NiPSysModifier of the engine's. It adds no fields to NiPSysModifier.
	 */
	class __declspec(novtable) NiPSysPositionModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysPositionModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysPositionModifier };
	};
	static_assert(sizeof(NiPSysPositionModifier) == 0x30);

	/**
	 * A NiPSysFieldModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysRadialFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysRadialFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysRadialFieldModifier };

		// members
		float radialType;  // 50
	};
	static_assert(sizeof(NiPSysRadialFieldModifier) == 0x58);

	/**
	 * A NiPSysModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysRotationModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysRotationModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysRotationModifier };

		// members
		float    initialRotSpeed;     // 30
		float    initialRotSpeedVar;  // 34
		float    initialRotAngle;     // 38
		float    initialRotAngleVar;  // 3C
		NiPoint3 initialAxis;         // 40
		bool     randomInitialAxis;   // 4C
		bool     randomRotSpeedSign;  // 4D
	};
	static_assert(sizeof(NiPSysRotationModifier) == 0x50);

	/**
	 * A NiPSysFieldModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysTurbulenceFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysTurbulenceFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysTurbulenceFieldModifier };

		// members
		float frequency;       // 50
		float frequencyTimer;  // 54
		float lastUpdateTime;  // 58
	};
	static_assert(sizeof(NiPSysTurbulenceFieldModifier) == 0x60);

	/**
	 * A NiPSysFieldModifier of the engine's.
	 */
	class __declspec(novtable) NiPSysVortexFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysVortexFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysVortexFieldModifier };

		// members
		NiPoint3 direction;  // 50
	};
	static_assert(sizeof(NiPSysVortexFieldModifier) == 0x60);

	/**
	 * A NiPSysMeshUpdateModifier of the engine's.
	 */
	class __declspec(novtable) BSPSysHavokUpdateModifier :
		public NiPSysMeshUpdateModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysHavokUpdateModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysHavokUpdateModifier };

		class ICollisionObjectHandler;
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPSysHavokUpdateModifier };

		// members
		NiObject*                         collisionObjectHandler;  // 48 - gets each new particle's mesh and velocities
		NiPointer<NiPSysRotationModifier> rotationModifier;        // 50
	};
	static_assert(sizeof(BSPSysHavokUpdateModifier) == 0x58);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSPSysHavokUpdateModifier::ICollisionObjectHandler
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysHavokUpdateModifier__ICollisionObjectHandler };
		static constexpr auto VTABLE{ VTABLE::BSPSysHavokUpdateModifier__ICollisionObjectHandler };

		// add
		virtual ~ICollisionObjectHandler();  // 00
		virtual void Unk_01();               // 01
		virtual void Unk_02();               // 02
	};
	static_assert(sizeof(BSPSysHavokUpdateModifier::ICollisionObjectHandler) == 0x8);

	/**
	 * Makes a particle system's particles: from where, which way, how fast and for how long. The angles are in radians.
	 */
	class __declspec(novtable) NiPSysEmitter :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitter };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysEmitter };

		// members
		float    emissionRemainder;  // 30 - the part of a particle that the last emission left over
		float    speed;              // 34
		float    speedVar;           // 38
		float    declination;        // 3C
		float    declinationVar;     // 40
		float    planarAngle;        // 44
		float    planarAngleVar;     // 48
		NiColorA initialColor;       // 4C
		float    initialRadius;      // 5C
		float    radiusVar;          // 60
		float    lifeSpan;           // 64
		float    lifeSpanVar;        // 68
		float    radiusScale;        // 6C - a new particle's radius is times this; 1 when made
	};
	static_assert(sizeof(NiPSysEmitter) == 0x70);

	/**
	 * A NiPSysEmitter of the engine's.
	 */
	class __declspec(novtable) NiPSysVolumeEmitter :
		public NiPSysEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysVolumeEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysVolumeEmitter };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysVolumeEmitter };

		// members
		NiAVObject* emitterObject;  // 70 - the volume is in its space
	};
	static_assert(sizeof(NiPSysVolumeEmitter) == 0x78);

	/**
	 * A NiPSysVolumeEmitter of the engine's.
	 */
	class __declspec(novtable) BSPSysArrayEmitter :
		public NiPSysVolumeEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysArrayEmitter };
		static constexpr auto VTABLE{ VTABLE::BSPSysArrayEmitter };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPSysArrayEmitter };

		// members
		std::int32_t                             type;     // 78
		NiTPrimitiveArray<NiPointer<NiAVObject>> objects;  // 80
	};
	static_assert(sizeof(BSPSysArrayEmitter) == 0x98);

	/**
	 * A NiPSysVolumeEmitter of the engine's.
	 */
	class __declspec(novtable) NiPSysBoxEmitter :
		public NiPSysVolumeEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysBoxEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysBoxEmitter };

		// members
		float emitterWidth;   // 78
		float emitterHeight;  // 7C
		float emitterDepth;   // 80
	};
	static_assert(sizeof(NiPSysBoxEmitter) == 0x88);

	/**
	 * A NiPSysVolumeEmitter of the engine's.
	 */
	class __declspec(novtable) NiPSysCylinderEmitter :
		public NiPSysVolumeEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysCylinderEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysCylinderEmitter };

		// members
		float emitterRadius;  // 78
		float emitterHeight;  // 7C
	};
	static_assert(sizeof(NiPSysCylinderEmitter) == 0x80);

	/**
	 * A NiPSysEmitter of the engine's.
	 */
	class __declspec(novtable) NiPSysMeshEmitter :
		public NiPSysEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysMeshEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysMeshEmitter };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysMeshEmitter };

		enum class InitialVelocityType : std::uint32_t
		{
			kNormals = 0,  // along the surface's normal
			kRandom = 1,
			kDirection = 2  // along emissionAxis
		};

		// members
		BSTArray<float>                       meshAreaSums;               // 70 - over geomEmitters, to choose one by its area
		BSTArray<BSTArray<float>>             faceAreaSums;               // 88 - of each mesh, to choose a face by its area
		bool                                  geomListChanged;            // A0 - the sums are out of date
		float                                 surfaceArea;                // A4 - of all meshes
		bool                                  useEmitterSizeAdjustments;  // A8 - count and size of the particles go by surfaceArea
		NiTObjectArray<NiPointer<BSTriShape>> geomEmitters;               // B0
		NiTObjectArray<NiPointer<NiGeometry>> niGeomEmitters;             // C8
		InitialVelocityType                   initVelocityType;           // E0
		std::uint32_t                         emissionType;               // E4
		std::uint64_t                         padE8;                      // E8
		NiPoint3A                             emissionAxis;               // F0
	};
	static_assert(sizeof(NiPSysMeshEmitter) == 0x100);

	/**
	 * A NiPSysVolumeEmitter of the engine's.
	 */
	class __declspec(novtable) NiPSysSphereEmitter :
		public NiPSysVolumeEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysSphereEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysSphereEmitter };

		// members
		float emitterRadius;  // 78
	};
	static_assert(sizeof(NiPSysSphereEmitter) == 0x80);
}
