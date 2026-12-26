#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkLocalFrame;

	/**
	 * A bone of an hkaSkeleton.
	 */
	struct hkaBone
	{
	public:
		// members
		hkStringPtr name;             // 00
		bool        lockTranslation;  // 08
	};
	static_assert(sizeof(hkaBone) == 0x10);

	/**
	 * A skeleton: its bones, each one's parent, and the reference pose in each bone's parent's space.
	 */
	class __declspec(novtable) hkaSkeleton :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaSkeleton };
		static constexpr auto VTABLE{ VTABLE::hkaSkeleton };

		struct Partition
		{
		public:
			// members
			hkStringPtr  name;            // 00
			std::int16_t startBoneIndex;  // 08
			std::int16_t numBones;        // 0A
		};
		static_assert(sizeof(Partition) == 0x10);

		struct LocalFrameOnBone
		{
		public:
			// members
			hkLocalFrame* localFrame;  // 00 - an hkRefPtr
			std::int16_t  boneIndex;   // 08
		};
		static_assert(sizeof(LocalFrameOnBone) == 0x10);

		struct Partition;

		~hkaSkeleton() override;  // 00

		// members
		hkStringPtr               name;             // 10
		hkArray<std::int16_t>     parentIndices;    // 18 - -1 for a root; as many as bones
		hkArray<hkaBone>          bones;            // 28
		hkArray<hkQsTransformf>   referencePose;    // 38 - in each bone's parent's space
		hkArray<float>            referenceFloats;  // 48
		hkArray<hkStringPtr>      floatSlots;       // 58
		hkArray<LocalFrameOnBone> localFrames;      // 68
		hkArray<Partition>        partitions;       // 78
	};
	static_assert(sizeof(hkaSkeleton) == 0x88);

	/**
	 * How the bones of one skeleton map to another's (hkaSkeletonMapper::mapping).
	 */
	class hkaSkeletonMapperData
	{
	public:
		struct PartitionMappingRange
		{
		public:
			// members
			std::int32_t startMappingIndex;  // 00
			std::int32_t numMappings;        // 04
		};
		static_assert(sizeof(PartitionMappingRange) == 0x8);

		struct SimpleMapping
		{
		public:
			// members
			std::int16_t   boneA;            // 00
			std::int16_t   boneB;            // 02
			hkQsTransformf aFromBTransform;  // 10
		};
		static_assert(sizeof(SimpleMapping) == 0x40);

		struct ChainMapping
		{
		public:
			// members
			std::int16_t   startBoneA;            // 00
			std::int16_t   endBoneA;              // 02
			std::int16_t   startBoneB;            // 04
			std::int16_t   endBoneB;              // 06
			hkQsTransformf startAFromBTransform;  // 10
			hkQsTransformf endAFromBTransform;    // 40
		};
		static_assert(sizeof(ChainMapping) == 0x70);

		enum class MappingType : std::int32_t
		{
			kRagdollMapping = 0,
			kRetargetingMapping = 1
		};

		struct ChainMapping;
		struct PartitionMappingRange;
		struct SimpleMapping;

		// members
		hkRefPtr<const hkaSkeleton>    skeletonA;                     // 00
		hkRefPtr<const hkaSkeleton>    skeletonB;                     // 08
		hkArray<std::int16_t>          partitionMap;                  // 10
		hkArray<PartitionMappingRange> simpleMappingPartitionRanges;  // 20
		hkArray<PartitionMappingRange> chainMappingPartitionRanges;   // 30
		hkArray<SimpleMapping>         simpleMappings;                // 40
		hkArray<ChainMapping>          chainMappings;                 // 50
		hkArray<std::int16_t>          unmappedBones;                 // 60
		hkQsTransformf                 extractedMotionMapping;        // 70
		bool                           keepUnmappedLocal;             // A0
		MappingType                    mappingType;                   // A4
	};
	static_assert(sizeof(hkaSkeletonMapperData) == 0xB0);

	/**
	 * Maps poses from skeleton A to skeleton B (mapping.skeletonA, skeletonB): the ragdoll and animation skeletons of a
	 * character's hkbCharacterSetup have one each way.
	 */
	class __declspec(novtable) hkaSkeletonMapper :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaSkeletonMapper };
		static constexpr auto VTABLE{ VTABLE::hkaSkeletonMapper };

		enum class ConstraintSource : std::int32_t
		{
			kNoConstraints = 0,
			kReferencePose = 1,
			kCurrentPose = 2
		};

		~hkaSkeletonMapper() override;  // 00

		/**
		 * Maps a_poseAModelSpace (skeleton A, model space) onto a_poseBModelSpaceInOut (skeleton B, model space).
		 * a_source picks Havok's constraint source for the bones the mapping doesn't place; kCurrentPose reads them from
		 * a_originalPoseBLocalSpace.
		 */
		void MapPose(const hkQsTransformf* a_poseAModelSpace, const hkQsTransformf* a_originalPoseBLocalSpace, hkQsTransformf* a_poseBModelSpaceInOut, ConstraintSource a_source) const
		{
			using func_t = decltype(&hkaSkeletonMapper::MapPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(1271646, 2260576) };  // VR: tested
			return func(this, a_poseAModelSpace, a_originalPoseBLocalSpace, a_poseBModelSpaceInOut, a_source);
		}

		// members
		hkaSkeletonMapperData mapping;  // 10
	};
	static_assert(sizeof(hkaSkeletonMapper) == 0xC0);

	/**
	 * Poses as plain arrays, one transform per bone. "Local" is relative to the bone's parent, "model" to the skeleton.
	 * a_parentIndices is hkaSkeleton::parentIndices: a parent comes before its children, -1 is a root.
	 */
	namespace hkaSkeletonUtils
	{
		inline void TransformLocalPoseToModelPose(std::int32_t a_numTransforms, const std::int16_t* a_parentIndices, const hkQsTransformf* a_poseLocal, hkQsTransformf* a_poseModelOut)
		{
			using func_t = decltype(&TransformLocalPoseToModelPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(742394, 2260690) };  // VR: checked
			return func(a_numTransforms, a_parentIndices, a_poseLocal, a_poseModelOut);
		}

		inline void TransformModelPoseToLocalPose(std::int32_t a_numTransforms, const std::int16_t* a_parentIndices, const hkQsTransformf* a_poseModel, hkQsTransformf* a_poseLocalOut)
		{
			using func_t = decltype(&TransformModelPoseToLocalPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(1512878, 2260692) };  // VR: checked
			return func(a_numTransforms, a_parentIndices, a_poseModel, a_poseLocalOut);
		}

		/**
		 * One bone of a local pose, relative to the skeleton: its parents up to the root are multiplied in.
		 */
		inline void TransformLocalBoneToModelBone(std::int32_t a_bone, const std::int16_t* a_parentIndices, const hkQsTransformf* a_poseLocal, hkQsTransformf& a_boneModelOut)
		{
			using func_t = decltype(&TransformLocalBoneToModelBone);
			static REL::Relocation<func_t> func{ REL::RelocationID(476017, 2260691) };  // VR: checked
			return func(a_bone, a_parentIndices, a_poseLocal, a_boneModelOut);
		}

		inline void TransformModelPoseToWorldPose(std::int32_t a_numTransforms, const hkQsTransformf& a_worldFromModel, const hkQsTransformf* a_poseModel, hkQsTransformf* a_poseWorldOut)
		{
			using func_t = decltype(&TransformModelPoseToWorldPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(1246791, 2260693) };  // VR: checked
			return func(a_numTransforms, a_worldFromModel, a_poseModel, a_poseWorldOut);
		}

		inline void TransformWorldPoseToModelPose(std::int32_t a_numTransforms, const hkQsTransformf& a_worldFromModel, const hkQsTransformf* a_poseWorld, hkQsTransformf* a_poseModelOut)
		{
			using func_t = decltype(&TransformWorldPoseToModelPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(1139527, 2260694) };  // VR: checked
			return func(a_numTransforms, a_worldFromModel, a_poseWorld, a_poseModelOut);
		}

		inline void TransformWorldPoseToLocalPose(std::int32_t a_numTransforms, const std::int16_t* a_parentIndices, const hkQsTransformf& a_worldFromModel, const hkQsTransformf* a_poseWorld, hkQsTransformf* a_poseLocalOut)
		{
			using func_t = decltype(&TransformWorldPoseToLocalPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(832340, 2260696) };  // VR: checked
			return func(a_numTransforms, a_parentIndices, a_worldFromModel, a_poseWorld, a_poseLocalOut);
		}

		/**
		 * a_poseA at a_weight 0, a_poseB at 1. a_poseOut may be a_poseB, not a_poseA.
		 */
		inline void BlendPoses(std::uint32_t a_numBones, const hkQsTransformf* a_poseA, const hkQsTransformf* a_poseB, float a_weight, hkQsTransformf* a_poseOut)
		{
			using func_t = decltype(&BlendPoses);
			static REL::Relocation<func_t> func{ REL::RelocationID(1229927, 2260697) };  // VR: checked
			return func(a_numBones, a_poseA, a_poseB, a_weight, a_poseOut);
		}

		/**
		 * The bones from a_startBone down to a_endBone, both of them included. False, and an empty list, when a_startBone isn't
		 * above a_endBone in the skeleton.
		 */
		inline bool GetBoneChain(const hkaSkeleton& a_skeleton, std::int16_t a_startBone, std::int16_t a_endBone, hkArray<std::int16_t>& a_bonesOut)
		{
			using func_t = hkBool (*)(const hkaSkeleton&, std::int16_t, std::int16_t, hkArray<std::int16_t>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(414813, 2260703) };  // VR: checked
			return func(a_skeleton, a_startBone, a_endBone, a_bonesOut);
		}

		/**
		 * Adds every bone below a_startBone to a_bonesOut, and that one too with a_includeStart.
		 */
		inline void GetDescendants(const hkaSkeleton& a_skeleton, std::int16_t a_startBone, hkArray<std::int16_t>& a_bonesOut, bool a_includeStart = false)
		{
			using func_t = decltype(&GetDescendants);
			static REL::Relocation<func_t> func{ REL::RelocationID(785242, 2260705) };  // VR: checked
			return func(a_skeleton, a_startBone, a_bonesOut, a_includeStart);
		}

		/**
		 * Adds a_startBone's parent, that one's, and so on up to the root to a_bonesOut.
		 */
		inline void GetAncestors(const hkaSkeleton& a_skeleton, std::int16_t a_startBone, hkArray<std::int16_t>& a_bonesOut)
		{
			using func_t = decltype(&GetAncestors);
			static REL::Relocation<func_t> func{ REL::RelocationID(52643, 2260706) };  // VR: checked
			return func(a_skeleton, a_startBone, a_bonesOut);
		}

		/**
		 * The index of the skeleton's bone named a_name, -1 when none is. a_compare returns 0 for equal names; null
		 * compares without case (hkString::strCasecmp, VR 0x16DC5D0). It reads every bone's name and crashes on a bone
		 * without one: the ragdoll skeletons of the game's animation-to-ragdoll mappers have such bones.
		 */
		[[nodiscard]] inline std::int16_t FindBoneWithName(const hkaSkeleton& a_skeleton, const char* a_name, std::int32_t (*a_compare)(const char*, const char*) = nullptr)
		{
			using func_t = decltype(&FindBoneWithName);
			static REL::Relocation<func_t> func{ REL::RelocationID(428610, 2260702) };  // VR: tested
			return func(a_skeleton, a_name, a_compare);
		}

		/**
		 * Makes a world pose from a local one: each bone's world transform is its parent's times its local one, and a
		 * root's (parent -1) is a_worldFromModel times its local one. Parents must come before their children.
		 */
		inline void TransformLocalPoseToWorldPose(std::int32_t a_numTransforms, const std::int16_t* a_parentIndices, const hkQsTransformf& a_worldFromModel, const hkQsTransformf* a_poseLocal, hkQsTransformf* a_poseWorldOut)
		{
			using func_t = decltype(&TransformLocalPoseToWorldPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(1377857, 2260695) };  // VR: tested
			return func(a_numTransforms, a_parentIndices, a_worldFromModel, a_poseLocal, a_poseWorldOut);
		}
	}
}
