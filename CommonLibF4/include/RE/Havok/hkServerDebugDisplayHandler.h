#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkDebugDisplayHandler.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkCriticalSection;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkServerDebugDisplayHandler :
		public hkReferencedObject,    // 00
		public hkProcess,             // 10
		public hkDebugDisplayHandler  // 40
	{
	public:
		static constexpr auto RTTI{ RTTI::hkServerDebugDisplayHandler };
		static constexpr auto VTABLE{ VTABLE::hkServerDebugDisplayHandler };

		struct UnbuiltGeometryInfo
		{
		public:
			// members
			std::uint64_t             hash;     // 00
			const hkReferencedObject* source;   // 08
			void*                     builder;  // 10 - a hkDisplayGeometryBuilder
		};
		static_assert(sizeof(UnbuiltGeometryInfo) == 0x18);

		// members
		hkCriticalSection*                        outStreamLock;                // 48
		hkArray<UnbuiltGeometryInfo>              geometriesAwaitingRequests;   // 50
		hkArray<UnbuiltGeometryInfo>              geometriesAwaitingDeparture;  // 60
		hkReferencedObject*                       continueData;                 // 70
		hkPointerMap<std::uint64_t, std::int32_t> hashCounts;                   // 78
		std::int32_t                              simpleShapesPerPart;          // 88
		std::int32_t                              simpleShapesPerFrame;         // 8C
		hkBool                                    sendHashes;                   // 90
		std::uint8_t                              pad91[7];                     // 91
	};
	static_assert(sizeof(hkServerDebugDisplayHandler) == 0x98);
}
