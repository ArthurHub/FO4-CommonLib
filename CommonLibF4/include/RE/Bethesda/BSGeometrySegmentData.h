#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * The segments of a skinned shape (its body parts and their pieces), which can be hidden one by one. Its fields are not
	 * mapped.
	 */
	class __declspec(novtable) BSGeometrySegmentData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGeometrySegmentData };
		static constexpr auto VTABLE{ VTABLE::BSGeometrySegmentData };

		// Passed as a subsegment, it stands for the whole segment.
		static constexpr std::uint32_t kWholeSegment = 0xFF;

		void EnableAllSegments()
		{
			using func_t = decltype(&BSGeometrySegmentData::EnableAllSegments);
			static REL::Relocation<func_t> func{ REL::RelocationID(246125, 2270009) };  // VR: checked
			return func(this);
		}

		/**
		 * Shows a segment or one of its subsegments: its disable count goes to 0. UpdateDrawData puts it into effect.
		 */
		void EnableSegment(std::uint32_t a_segment, std::uint32_t a_subSegment, bool a_withSubSegments)
		{
			using func_t = decltype(&BSGeometrySegmentData::EnableSegment);
			static REL::Relocation<func_t> func{ REL::RelocationID(1134184, 2270017) };  // VR: checked
			return func(this, a_segment, a_subSegment, a_withSubSegments);
		}

		/**
		 * Hides a segment or one of its subsegments: its disable count goes up by one. Hiding a subsegment hides its
		 * segment too. UpdateDrawData puts it into effect.
		 */
		void DisableSegment(std::uint32_t a_segment, std::uint32_t a_subSegment, bool a_withSubSegments)
		{
			using func_t = decltype(&BSGeometrySegmentData::DisableSegment);
			static REL::Relocation<func_t> func{ REL::RelocationID(1466142, 2270018) };  // VR: checked
			return func(this, a_segment, a_subSegment, a_withSubSegments);
		}

		void SetSegmentDisableCount(std::uint32_t a_segment, std::uint32_t a_subSegment, std::uint8_t a_count)
		{
			using func_t = decltype(&BSGeometrySegmentData::SetSegmentDisableCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1227683, 2270016) };  // VR: checked
			return func(this, a_segment, a_subSegment, a_count);
		}

		/**
		 * Whether it is drawn; false for one that isn't there.
		 */
		[[nodiscard]] bool GetSegmentEnabled(std::uint32_t a_segment, std::uint32_t a_subSegment) const
		{
			using func_t = decltype(&BSGeometrySegmentData::GetSegmentEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(747791, 2270019) };  // VR: checked
			return func(this, a_segment, a_subSegment);
		}

		/**
		 * Whether it has no primitives.
		 */
		[[nodiscard]] bool GetSegmentEmpty(std::uint32_t a_segment, std::uint32_t a_subSegment) const
		{
			using func_t = decltype(&BSGeometrySegmentData::GetSegmentEmpty);
			static REL::Relocation<func_t> func{ REL::RelocationID(654568, 2270020) };  // VR: checked
			return func(this, a_segment, a_subSegment);
		}

		/**
		 * How many subsegments a segment has; -1 for one that isn't there.
		 */
		[[nodiscard]] std::uint32_t GetSubSegmentCount(std::uint32_t a_segment) const
		{
			using func_t = decltype(&BSGeometrySegmentData::GetSubSegmentCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(374480, 2270023) };  // VR: checked
			return func(this, a_segment);
		}

		/**
		 * The body part number the segment file gives it; 0xFF for none.
		 */
		[[nodiscard]] std::uint32_t GetUserIndex(std::uint32_t a_segment, std::uint32_t a_subSegment) const
		{
			using func_t = decltype(&BSGeometrySegmentData::GetUserIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(985810, 2270024) };  // VR: checked
			return func(this, a_segment, a_subSegment);
		}

		/**
		 * Rebuilds what the renderer draws from the disable counts, when they changed.
		 */
		void UpdateDrawData()
		{
			using func_t = decltype(&BSGeometrySegmentData::UpdateDrawData);
			static REL::Relocation<func_t> func{ REL::RelocationID(305668, 2270032) };  // VR: checked
			return func(this);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk10[0x38];  // VR 10
#else
		std::uint8_t unk10[0x30];  // 10
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSGeometrySegmentData) == 0x48);
#else
	static_assert(sizeof(BSGeometrySegmentData) == 0x40);
#endif
}
