#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkbNode;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbGeneratorOutputListener :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGeneratorOutputListener };
		static constexpr auto VTABLE{ VTABLE::hkbGeneratorOutputListener };

		// add
		virtual void HandleOutput();  // 04 - PDB: hkbPoseStoringGeneratorOutputListener::handleOutput(hkbNode&,hkbGeneratorOutput&)
	};
	static_assert(sizeof(hkbGeneratorOutputListener) == 0x10);

	/**
	 * A hkbGeneratorOutputListener of the engine's.
	 */
	class __declspec(novtable) hkbPoseStoringGeneratorOutputListener :
		public hkbGeneratorOutputListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPoseStoringGeneratorOutputListener };
		static constexpr auto VTABLE{ VTABLE::hkbPoseStoringGeneratorOutputListener };
		class StoredPose;

		// members
		hkArray<StoredPose*> storedPoses;     // 10
		hkBool               dirty;           // 20
		void*                nodeToIndexMap;  // 28
	};
	static_assert(sizeof(hkbPoseStoringGeneratorOutputListener) == 0x30);

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbPoseStoringGeneratorOutputListener::StoredPose :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPoseStoringGeneratorOutputListener__StoredPose };
		static constexpr auto VTABLE{ VTABLE::hkbPoseStoringGeneratorOutputListener__StoredPose };

		// members
		hkbNode*                node;            // 10
		hkArray<hkQsTransformf> pose;            // 18
		hkQsTransformf          worldFromModel;  // 30
		hkBool                  isPoseValid;     // 60
	};
	static_assert(sizeof(hkbPoseStoringGeneratorOutputListener::StoredPose) == 0x70);
}
