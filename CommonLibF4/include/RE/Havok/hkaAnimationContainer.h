#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkaAnimation;
	class hkaAnimationBinding;
	class hkaBoneAttachment;
	class hkaMeshBinding;
	class hkaSkeleton;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaAnimationContainer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimationContainer };
		static constexpr auto VTABLE{ VTABLE::hkaAnimationContainer };

		// members
		hkArray<hkaSkeleton*>         skeletons;    // 10
		hkArray<hkaAnimation*>        animations;   // 20
		hkArray<hkaAnimationBinding*> bindings;     // 30
		hkArray<hkaBoneAttachment*>   attachments;  // 40
		hkArray<hkaMeshBinding*>      skins;        // 50
	};
	static_assert(sizeof(hkaAnimationContainer) == 0x60);
}
