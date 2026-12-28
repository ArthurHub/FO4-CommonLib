#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * The segments of a skinned shape (its body parts and their pieces), which can be hidden one by one.
	 */
	class __declspec(novtable) BSGeometrySegmentData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGeometrySegmentData };
		static constexpr auto VTABLE{ VTABLE::BSGeometrySegmentData };

		class SharedData;

		/**
		 * A segment or a subsegment.
		 */
		struct Segment
		{
		public:
			// members
			std::uint32_t startIndex;      // 00
			std::uint32_t numPrimitives;   // 04
			std::uint32_t parent;          // 08 - a subsegment's segment, -1 for a segment
			std::uint32_t numSubSegments;  // 0C
			std::uint8_t  disableCount;    // 10 - drawn while 0
		};
		static_assert(sizeof(Segment) == 0x14);

		// Passed as a subsegment, it stands for the whole segment.
		static constexpr std::uint32_t kWholeSegment = 0xFF;

		void EnableAllSegments()
		{
			using func_t = decltype(&BSGeometrySegmentData::EnableAllSegments);
			static REL::Relocation<func_t> func{ REL::RelocationID(246125, 2270009) };  // VR: verified
			return func(this);
		}

		/**
		 * Shows a segment or one of its subsegments: its disable count goes to 0. UpdateDrawData puts it into effect.
		 */
		void EnableSegment(std::uint32_t a_segment, std::uint32_t a_subSegment, bool a_withSubSegments)
		{
			using func_t = decltype(&BSGeometrySegmentData::EnableSegment);
			static REL::Relocation<func_t> func{ REL::RelocationID(1134184, 2270017) };  // VR: tested
			return func(this, a_segment, a_subSegment, a_withSubSegments);
		}

		/**
		 * Hides a segment or one of its subsegments: its disable count goes up by one. Hiding a subsegment hides its
		 * segment too. UpdateDrawData puts it into effect.
		 */
		void DisableSegment(std::uint32_t a_segment, std::uint32_t a_subSegment, bool a_withSubSegments)
		{
			using func_t = decltype(&BSGeometrySegmentData::DisableSegment);
			static REL::Relocation<func_t> func{ REL::RelocationID(1466142, 2270018) };  // VR: tested
			return func(this, a_segment, a_subSegment, a_withSubSegments);
		}

		void SetSegmentDisableCount(std::uint32_t a_segment, std::uint32_t a_subSegment, std::uint8_t a_count)
		{
			using func_t = decltype(&BSGeometrySegmentData::SetSegmentDisableCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1227683, 2270016) };  // VR: tested
			return func(this, a_segment, a_subSegment, a_count);
		}

		/**
		 * Whether it is drawn; false for one that isn't there.
		 */
		[[nodiscard]] bool GetSegmentEnabled(std::uint32_t a_segment, std::uint32_t a_subSegment) const
		{
			using func_t = decltype(&BSGeometrySegmentData::GetSegmentEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(747791, 2270019) };  // VR: tested
			return func(this, a_segment, a_subSegment);
		}

		/**
		 * Whether it has no primitives.
		 */
		[[nodiscard]] bool GetSegmentEmpty(std::uint32_t a_segment, std::uint32_t a_subSegment) const
		{
			using func_t = decltype(&BSGeometrySegmentData::GetSegmentEmpty);
			static REL::Relocation<func_t> func{ REL::RelocationID(654568, 2270020) };  // VR: tested
			return func(this, a_segment, a_subSegment);
		}

		/**
		 * How many subsegments a segment has; -1 for one that isn't there.
		 */
		[[nodiscard]] std::uint32_t GetSubSegmentCount(std::uint32_t a_segment) const
		{
			using func_t = decltype(&BSGeometrySegmentData::GetSubSegmentCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(374480, 2270023) };  // VR: tested
			return func(this, a_segment);
		}

		/**
		 * The body part number the segment file gives it; 0xFF for none.
		 */
		[[nodiscard]] std::uint32_t GetUserIndex(std::uint32_t a_segment, std::uint32_t a_subSegment) const
		{
			using func_t = decltype(&BSGeometrySegmentData::GetUserIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(985810, 2270024) };  // VR: tested
			return func(this, a_segment, a_subSegment);
		}

		/**
		 * Rebuilds what the renderer draws from the disable counts, when they changed.
		 */
		void UpdateDrawData()
		{
			using func_t = decltype(&BSGeometrySegmentData::UpdateDrawData);
			static REL::Relocation<func_t> func{ REL::RelocationID(305668, 2270032) };  // VR: tested
			return func(this);
		}

		// members
		// RENAMED: unk10 was all of them.
		SharedData*   sharedData;       // 10 - the segments' user indices
		Segment*      segments;         // 18 - totalSegments of them: each segment, then its subsegments
		void*         drawData;         // 20
		std::uint32_t numDraws;         // 28
		std::uint32_t numSegments;      // 2C
		std::uint32_t totalSegments;    // 30 - the subsegments included
		std::uint32_t totalPrimitives;  // 34
		std::uint32_t segmentAsZero;    // 38 - the functions take this segment number for segment 0
		bool          dirty;            // 3C - drawData is out of date
		std::uint8_t  pad3D[3];         // 3D
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		BSSpinLock lock;  // 40
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSGeometrySegmentData) == 0x48);
#else
	static_assert(sizeof(BSGeometrySegmentData) == 0x40);
#endif

	/**
	 * What the shapes made from one mesh have in common of their segments: each one's body part and where it can be cut.
	 * GetUserIndex and the other functions of BSGeometrySegmentData read it.
	 */
	class BSGeometrySegmentData::SharedData
	{
	public:
		/**
		 * A segment or a subsegment.
		 */
		struct PerSegment
		{
		public:
			// members
			std::uint32_t userIndex;      // 00 - the body part's number
			std::uint32_t bone;           // 04 - the CRC of the bone's name
			float         cutOffsets[8];  // 08 - the unused ones are the largest float
		};
		static_assert(sizeof(PerSegment) == 0x28);

		// members
		volatile std::int32_t                    refCount;       // 00
		BSFixedString                            fileName;       // 08 - the segment file (.ssf)
		std::uint32_t                            numSegments;    // 10
		std::uint32_t                            totalSegments;  // 14 - the subsegments included
		std::uint32_t*                           segmentStarts;  // 18 - numSegments of them: a segment's place in perSegment
		PerSegment*                              perSegment;     // 20 - totalSegments of them
		BSTHashMap<std::uint32_t, BSFixedString> unk28;          // 28 - with unk58 a BSGeometrySegmentFlagData, read from the file
		BSFixedString                            unk58;          // 58
		bool                                     unk60;          // 60
	};
	static_assert(sizeof(BSGeometrySegmentData::SharedData) == 0x68);

	/**
	 * Which segments of a skinned mesh to show, by the name of the bone each hides behind.
	 */
	class BSGeometrySegmentFlagData
	{
	public:
		// members
		BSTHashMap<std::uint32_t, BSFixedString> segmentBoneNames;  // 00 - by the segment's number
		BSFixedString                            allSegments;       // 30 - for every segment without an entry
	};
	static_assert(sizeof(BSGeometrySegmentFlagData) == 0x38);
}
