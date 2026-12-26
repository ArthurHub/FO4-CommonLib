#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkLocalFrame;
	class hkLocalFrameCollector;
	class hkLocalFrameGroup;
	class hkMemoryAllocator;
	class hkTransformf;

	/**
	 * A named frame in a skeleton's or a shape's space (hkaSkeleton::LocalFrameOnBone points at one). Abstract: the game
	 * makes hkSimpleLocalFrame, which keeps the transform, the parent, the children, the group and the name.
	 */
	class __declspec(novtable) hkLocalFrame :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkLocalFrame };
		static constexpr auto VTABLE{ VTABLE::hkLocalFrame };

		// add
		virtual void                     GetLocalTransform(hkTransformf& a_transform) const = 0;                                                          // 04
		virtual void                     SetLocalTransform(const hkTransformf& a_transform) = 0;                                                          // 05
		virtual void                     GetLocalPosition(hkVector4f& a_position) const;                                                                  // 06 - the local transform's translation
		virtual void                     GetNearbyFrames(const hkVector4f& a_target, float a_maxDistance, hkLocalFrameCollector& a_collector) const = 0;  // 07
		virtual const char*              GetName() const = 0;                                                                                             // 08
		virtual const hkLocalFrame*      GetParentFrame() const = 0;                                                                                      // 09
		virtual void                     SetParentFrame(const hkLocalFrame* a_parentFrame) = 0;                                                           // 0A
		virtual std::int32_t             GetNumChildFrames() const = 0;                                                                                   // 0B
		virtual hkLocalFrame*            GetChildFrame(std::int32_t a_index) const = 0;                                                                   // 0C
		virtual const hkLocalFrameGroup* GetGroup() const = 0;                                                                                            // 0D
		virtual void                     SetGroup(const hkLocalFrameGroup* a_group) = 0;                                                                  // 0E
		virtual void                     GetDescendants(hkArrayBase<hkLocalFrame*>& a_descendants, hkMemoryAllocator& a_allocator) const;                 // 0F - every frame below this one
	};
	static_assert(sizeof(hkLocalFrame) == 0x10);

	/**
	 * A hkLocalFrame of the engine's.
	 */
	class __declspec(novtable) hkSimpleLocalFrame :
		public hkLocalFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSimpleLocalFrame };
		static constexpr auto VTABLE{ VTABLE::hkSimpleLocalFrame };

		// members
		hkTransformf                transform;    // 10
		hkArray<hkLocalFrame*>      children;     // 50
		hkLocalFrame*               parentFrame;  // 60
		hkRefPtr<hkLocalFrameGroup> group;        // 68
		hkStringPtr                 name;         // 70
	};
	static_assert(sizeof(hkSimpleLocalFrame) == 0x80);
}
