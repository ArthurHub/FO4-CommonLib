#pragma once

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkBitField.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hknpBody.h"
#include "RE/Havok/hknpBodyId.h"

namespace RE
{
	class hknpMotionManager;
	class hknpWorld;

	/**
	 * The world's bodies. A body's ID is its index in bodies; a slot that is free has none of the flags kIsStatic and
	 * kIsDynamic.
	 */
	class hknpBodyManager
	{
	public:
		class BodyIterator
		{
		public:
			// members
			const hknpBodyManager* bodyManager;  // 00
			std::int32_t           bodyIndex;    // 08
		};
		static_assert(sizeof(BodyIterator) == 0x10);

		// The values of one body property, one for each body.
		class PropertyBuffer
		{
		public:
			// members
			std::int32_t bufferSize;    // 00
			std::int32_t propertySize;  // 04
			hkBitField   occupancy;     // 08
			void*        properties;    // 20
		};
		static_assert(sizeof(PropertyBuffer) == 0x28);

		class ScheduledBodyChange
		{
		public:
			// members
			hknpBodyId    bodyId;              // 00
			std::uint16_t scheduledBodyFlags;  // 04
			std::uint32_t pendingAddIndex;     // 08
		};
		static_assert(sizeof(ScheduledBodyChange) == 0xC);

		/**
		 * A name for a body, copied; without a_name it loses it. The game names none.
		 */
		void SetBodyName(hknpBodyId a_bodyId, const char* a_name)
		{
			using func_t = decltype(&hknpBodyManager::SetBodyName);
			static REL::Relocation<func_t> func{ REL::RelocationID(176714, 2257735) };  // VR: checked
			return func(this, a_bodyId, a_name);
		}

		// members
		hknpWorld*                            world;                       // 00
		hknpMotionManager*                    motionManager;               // 08
		hkArray<hknpBody>                     bodies;                      // 10
		hkBool                                bodyBufferIsUserOwned;       // 20
		hknpBodyId                            firstFreeBodyId;             // 24
		hkArray<hkAabb16>                     previousAabbs;               // 28
		hkArray<hkStringPtr>                  bodyNames;                   // 38
		hkMap<std::uint16_t, PropertyBuffer*> propertyMap;                 // 48
		std::uint32_t                         numAllocatedBodies;          // 58
		std::uint32_t                         numMarkedBodies;             // 5C
		std::uint32_t                         peakBodyIndex;               // 60
		hkArray<hknpBodyId>                   activeBodyIds;               // 68
		hkArray<std::uint8_t>                 bodyIdToCellIndexMap;        // 78
		hkArray<ScheduledBodyChange>          scheduledBodyChanges;        // 88
		hkArray<std::uint32_t>                scheduledBodyChangeIndices;  // 98
		hkArray<hknpBodyId>                   bodiesToAddAsActive;         // A8
		hkArray<hknpBodyId>                   bodiesToAddAsInactive;       // B8
	};
	static_assert(sizeof(hknpBodyManager) == 0xC8);
}
