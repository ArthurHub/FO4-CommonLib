#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiAVObject;
	class NiUpdateData;

	struct CELLJobs
	{
		// A reference of the jobs that update a cell's animated references
		struct AnimatedRefJobData
		{
		public:
			// members
			NiPointer<NiAVObject> p3d;                    // 00
			ObjectRefHandle       ref;                    // 08
			float                 time;                   // 0C
			std::uint32_t         uiFlags;                // 10
			bool                  allowTransformUpdates;  // 14
		};
		static_assert(sizeof(AnimatedRefJobData) == 0x18);

		// Walks the 3D of one, updating its transforms
		struct TransUpdateFunctor
		{
		public:
			// members
			const AnimatedRefJobData* data;        // 00
			NiUpdateData*             updateData;  // 08
		};
		static_assert(sizeof(TransUpdateFunctor) == 0x10);
	};
}
