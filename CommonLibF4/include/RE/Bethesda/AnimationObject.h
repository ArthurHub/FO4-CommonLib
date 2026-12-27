#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	class NiAVObject;
	class QueuedAnimationObject;
	class TESObjectANIO;

	/**
	 * A SimpleAnimationGraphManagerHolder of the engine's.
	 */
	class __declspec(novtable) AnimationObject :
		public SimpleAnimationGraphManagerHolder,  // 00
		public BSIntrusiveRefCounted               // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationObject };
		static constexpr auto VTABLE{ VTABLE::AnimationObject };

		// members
		ObjectRefHandle        ref;                   // 1C
		TESObjectANIO*         object;                // 20
		NiAVObject*            loaded3D;              // 28 - counted
		QueuedAnimationObject* queuedObject;          // 30 - counted; while its model loads
		std::uint64_t          unk38;                 // 38
		bool                   attachVisible;         // 40
		bool                   loadOnFinishLoadSave;  // 41
	};
	static_assert(sizeof(AnimationObject) == 0x48);
}
