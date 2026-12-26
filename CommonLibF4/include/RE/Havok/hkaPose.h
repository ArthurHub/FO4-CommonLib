#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkaSkeleton.h"

namespace RE
{
	/**
	 * A pose of a skeleton that keeps itself in both spaces: each bone relative to its parent (local) and to the
	 * skeleton (model). A bone set in one space is worked out in the other when it is read. A pose isn't safe between
	 * threads, not even for reading: reading writes too.
	 */
	class hkaPose
	{
	public:
		enum class BoneFlag : std::uint32_t
		{
			kLocalOutdated = 1,
			kModelOutdated = 2
		};

		/**
		 * The reference pose of a_skeleton, which has to outlive this. The memory is from the container heap.
		 */
		explicit hkaPose(const hkaSkeleton* a_skeleton) :
			skeleton(a_skeleton)
		{
			const auto bones = a_skeleton->bones.size();
			localPose.resize(bones);
			modelPose.resize(bones);
			boneFlags.resize(bones);
			floatSlotValues.resize(a_skeleton->floatSlots.size());
			SetToReferencePose();
		}

		~hkaPose()
		{
			localPose.clear_and_deallocate();
			modelPose.clear_and_deallocate();
			boneFlags.clear_and_deallocate();
			floatSlotValues.clear_and_deallocate();
		}

		hkaPose(const hkaPose&) = delete;
		hkaPose& operator=(const hkaPose&) = delete;

		/**
		 * Every bone back to the skeleton's reference pose, and the float slots to 0.
		 */
		void SetToReferencePose()
		{
			using func_t = decltype(&hkaPose::SetToReferencePose);
			static REL::Relocation<func_t> func{ REL::RelocationID(15522, 2261230) };  // VR: checked
			func(this);
		}

		/**
		 * All bones relative to their parents, worked out where they weren't.
		 */
		[[nodiscard]] const hkArray<hkQsTransformf>& GetSyncedPoseLocalSpace() const
		{
			using func_t = decltype(&hkaPose::GetSyncedPoseLocalSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(554274, 2261218) };  // VR: checked
			return func(this);
		}

		/**
		 * All bones relative to the skeleton, worked out where they weren't.
		 */
		[[nodiscard]] const hkArray<hkQsTransformf>& GetSyncedPoseModelSpace() const
		{
			using func_t = decltype(&hkaPose::GetSyncedPoseModelSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(1431339, 2261219) };  // VR: checked
			return func(this);
		}

		/**
		 * Copies a pose in, one transform per bone.
		 */
		void SetPoseLocalSpace(const hkArrayBase<hkQsTransformf>& a_pose)
		{
			using func_t = decltype(&hkaPose::SetPoseLocalSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(727200, 2261220) };  // VR: checked
			func(this, a_pose);
		}

		void SetPoseModelSpace(const hkArrayBase<hkQsTransformf>& a_pose)
		{
			using func_t = decltype(&hkaPose::SetPoseModelSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(633779, 2261221) };  // VR: checked
			func(this, a_pose);
		}

		/**
		 * One bone relative to its parent, to change: its children keep their place on it. The reference holds until the next
		 * call on the pose.
		 */
		[[nodiscard]] hkQsTransformf& AccessBoneLocalSpace(std::int32_t a_bone)
		{
			using func_t = decltype(&hkaPose::AccessBoneLocalSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(46392, 2261224) };  // VR: checked
			return func(this, a_bone);
		}

		/**
		 * One bone relative to the skeleton, to change. a_propagate: its children move with it; otherwise they stay where they
		 * are in the skeleton.
		 */
		[[nodiscard]] hkQsTransformf& AccessBoneModelSpace(std::int32_t a_bone, bool a_propagate = false)
		{
			using func_t = hkQsTransformf& (*)(hkaPose*, std::int32_t, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(337010, 2261225) };  // VR: checked
			return func(this, a_bone, a_propagate ? 1 : 0);
		}

		// members
		const hkaSkeleton*      skeleton;              // 00
		hkArray<hkQsTransformf> localPose;             // 08
		hkArray<hkQsTransformf> modelPose;             // 18
		hkArray<std::uint32_t>  boneFlags;             // 28 - BoneFlag, per bone
		hkBool                  modelInSync{ false };  // 38 - no bone has kModelOutdated
		hkBool                  localInSync{ false };  // 39
		hkArray<float>          floatSlotValues;       // 40
	};
	static_assert(sizeof(hkaPose) == 0x50);
}
