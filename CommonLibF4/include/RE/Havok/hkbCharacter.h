#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	class hkbCharacter;

	class hkaBoneAttachment;
	class hkaMirroredSkeleton;
	class hkaSkeleton;
	class hkaSkeletonMapper;
	class hkbAnimationBindingSet;
	class hkbAttachmentManager;
	class hkbBehaviorGraph;
	class hkbCharacterControllerDriver;
	class hkbCharacterData;
	class hkbDockingDriver;
	class hkbFootIkDriver;
	class hkbGeneratorOutputListener;
	class hkbHandIkDriver;
	class hkbPhysicsInterface;
	class hkbProjectAssetManager;
	class hkbProjectData;
	class hkbRagdollDriver;
	class hkbRagdollInterface;
	class hkbSharedEventQueue;
	class hkbSpatialQueryInterface;
	class hkbSymbolIdMap;
	class hkbWorld;
	class hkCriticalSection;

	/**
	 * A character's queue of behavior events (hkbCharacter::eventQueue): Havok's ring buffer of hkbEvent.
	 */
	class hkbEventQueue
	{
	public:
		/**
		 * Appends a copy of each of a_other's events to this queue, in order. a_other keeps its events, in the same order.
		 */
		void EnqueueAll(hkbEventQueue& a_other)
		{
			using func_t = decltype(&hkbEventQueue::EnqueueAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(1164362, 2260721) };  // VR: tested
			return func(this, a_other);
		}

		// members
		hkbEvent*    data{ nullptr };     // 00
		std::int32_t capacity{ 0 };       // 08
		std::int32_t head{ 0 };           // 0C - the next to dequeue
		std::int32_t tail{ 0 };           // 10 - where the next goes
		std::int32_t elementsInUse{ 0 };  // 14
	};
	static_assert(sizeof(hkbEventQueue) == 0x18);

	/**
	 * What a behavior node gets when it runs: the character, the graphs and the queues.
	 */
	class hkbContext
	{
	public:
		/**
		 * The constructor. a_physics and a_attachments may be null.
		 */
		[[nodiscard]] hkbContext* ctor(hkbCharacter* a_character, hkbPhysicsInterface* a_physics, hkbAttachmentManager* a_attachments)
		{
			using func_t = decltype(&hkbContext::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1381136, 2258328) };  // VR: checked
			return func(this, a_character, a_physics, a_attachments);
		}

		// members
		hkbCharacter*                 character;                 // 00
		hkbBehaviorGraph*             rootBehavior;              // 08
		hkbBehaviorGraph*             behavior;                  // 10
		const void*                   nodeToIndexMap;            // 18 - an hkPointerMap<const hkbNode*, int>
		hkbEventQueue*                eventQueue;                // 20
		hkbSharedEventQueue*          sharedEventQueue;          // 28
		hkbGeneratorOutputListener*   generatorOutputListener;   // 30
		hkbSyncVariableSetup*         syncVariableSetup;         // 38
		bool                          eventTriggeredTransition;  // 40
		void*                         nodeIdToInternalState;     // 48 - an hkPointerMap
		hkRefPtr<hkbPhysicsInterface> physicsInterface;          // 50
		hkbAttachmentManager*         attachmentManager;         // 58
	};
	static_assert(sizeof(hkbContext) == 0x60);

	/**
	 * What characters of one kind share: the animation and ragdoll skeletons and the mappers between them.
	 */
	class __declspec(novtable) hkbCharacterSetup :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterSetup };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterSetup };

		~hkbCharacterSetup() override;  // 00

		// members
		hkArray<hkRefPtr<const hkaSkeletonMapper>> retargetingSkeletonMappers;        // 10
		hkRefPtr<const hkaSkeleton>                animationSkeleton;                 // 20
		hkRefPtr<const hkaSkeletonMapper>          ragdollToAnimationSkeletonMapper;  // 28
		hkRefPtr<const hkaSkeletonMapper>          animationToRagdollSkeletonMapper;  // 30
		hkRefPtr<hkbAnimationBindingSet>           animationBindingSet;               // 38
		hkRefPtr<hkbCharacterData>                 data;                              // 40
		hkRefPtr<const hkaSkeleton>                unscaledAnimationSkeleton;         // 48
		hkRefPtr<hkaMirroredSkeleton>              mirroredSkeleton;                  // 50
		hkRefPtr<hkbSymbolIdMap>                   characterPropertyIdMap;            // 58
		hkCriticalSection*                         criticalSection;                   // 60
	};
	static_assert(sizeof(hkbCharacterSetup) == 0x68);

	/**
	 * A character of Havok Behavior: its behavior graph, setup and drivers. Each BShkbAnimationGraph has one inline.
	 */
	class __declspec(novtable) hkbCharacter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacter };
		static constexpr auto VTABLE{ VTABLE::hkbCharacter };

		enum class CapabilityTypes : std::int32_t
		{
			kFullPose = 1,
			kMirroring = 2,
			kDocking = 4,
			kHandIk = 8,
			kCharacterControl = 16,
			kRagdoll = 32,
			kFootIk = 64,
			kAiControl = 128,
			kBasicCapabilities = 7,
			kPhysicsCapabilities = 120,
			kStandardCapabilities = 127
		};

		~hkbCharacter() override;  // 00

		// add
		virtual void GetNearbyRigidBodies(const hkVector4f& a_position, float a_radius, hkbPhysicsInterface* a_physicsInterface, hkArray<hkReferencedObject*>& a_rigidBodies, std::uint32_t a_collisionFilterInfo, bool a_unk6, bool a_unk7) const;  // 04
		virtual void GetNearbyCharacters(float a_radius, hkArray<hkbCharacter*>& a_characters) const;                                                                                                                                                // 05

		// members
		hkArray<hkbCharacter*>                 nearbyCharacters;           // 10
		std::uintptr_t                         userData;                   // 20
		std::int16_t                           currentLod;                 // 28
		std::int16_t                           numTracksInLod;             // 2A
		hkbGeneratorOutput*                    generatorOutput;            // 30
		hkStringPtr                            name;                       // 38
		hkRefPtr<hkbRagdollDriver>             ragdollDriver;              // 40
		hkRefPtr<hkbRagdollInterface>          ragdollInterface;           // 48
		hkRefPtr<hkbCharacterControllerDriver> characterControllerDriver;  // 50
		hkRefPtr<hkbFootIkDriver>              footIkDriver;               // 58
		hkRefPtr<hkbHandIkDriver>              handIkDriver;               // 60
		hkRefPtr<hkbDockingDriver>             dockingDriver;              // 68
		hkRefPtr<hkReferencedObject>           aiControlDriver;            // 70
		hkRefPtr<hkbCharacterSetup>            setup;                      // 78
		hkRefPtr<hkbBehaviorGraph>             behaviorGraph;              // 80
		hkRefPtr<hkbProjectData>               projectData;                // 88
		hkRefPtr<hkbAnimationBindingSet>       animationBindingSet;        // 90
		hkbSpatialQueryInterface*              spatialQueryInterface;      // 98
		hkbWorld*                              world;                      // A0
		hkArray<hkaBoneAttachment*>            boneAttachments;            // A8
		hkbEventQueue*                         eventQueue;                 // B8
		void*                                  characterLuaState;          // C0
		hkbProjectAssetManager*                assetManager;               // C8
		std::uint32_t                          capabilities;               // D0
		std::uint32_t                          effectiveCapabilities;      // D4
	};
	static_assert(sizeof(hkbCharacter) == 0xD8);
}
