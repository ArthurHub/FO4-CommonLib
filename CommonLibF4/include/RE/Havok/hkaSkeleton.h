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

	namespace hkaSkeletonUtils
	{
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
