#pragma once

#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/Movement.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AnimationSpeedContour :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationSpeedContour };
		static constexpr auto VTABLE{ VTABLE::AnimationSpeedContour };

		// add
		virtual ~AnimationSpeedContour();                 // 00
		virtual void Unk_01();                            // 01
		virtual void GetOptimalSpeedsForDirectionImpl();  // 02 - PDB: IndividualClipAnimationSpeedContour::GetOptimalSpeedsForDirectionImpl(float,BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>&)
		virtual void Unk_03();                            // 03
		virtual void Unk_04();                            // 04
		virtual void LoadBinaryImpl();                    // 05 - PDB: IndividualClipAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream&,uint)

		/**
		 * What the behavior graph has to be told so that the animation moves at a speed in a direction: the graph's
		 * speed in a_input, and in a_adjustments the variable and the event that lead to this contour's clips. It asks
		 * slot 1 for the speed and returns its answer.
		 */
		[[nodiscard]] std::uint32_t GetGraphSpeedForRequestedSpeedAndDirection(const AnimationSpeedInformationTypes::RequestedSpeed& a_speed, float a_direction, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& a_lastAdjustments, AnimationSpeedInformationTypes::GraphSpeedInput& a_input, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& a_adjustments) const
		{
			using func_t = decltype(&AnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirection);
			static REL::Relocation<func_t> func{ REL::RelocationID(289793, 2257819) };  // VR: checked
			return func(this, a_speed, a_direction, a_lastAdjustments, a_input, a_adjustments);
		}

		// members
		std::uint8_t unk0C[0x4C];  // 0C
	};
	static_assert(sizeof(AnimationSpeedContour) == 0x58);

	/**
	 * A AnimationSpeedContour of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CollectionAnimationSpeedContour :
		public AnimationSpeedContour  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CollectionAnimationSpeedContour };
		static constexpr auto VTABLE{ VTABLE::CollectionAnimationSpeedContour };

		// members
		std::uint8_t unk58[0x20];  // 58
	};
	static_assert(sizeof(CollectionAnimationSpeedContour) == 0x78);

	/**
	 * A AnimationSpeedContour of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) IndividualClipAnimationSpeedContour :
		public AnimationSpeedContour  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IndividualClipAnimationSpeedContour };
		static constexpr auto VTABLE{ VTABLE::IndividualClipAnimationSpeedContour };

		// members
		std::uint8_t unk58[0x20];  // 58
	};
	static_assert(sizeof(IndividualClipAnimationSpeedContour) == 0x78);

	/**
	 * A AnimationSpeedContour of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) SpeedSampledAnimationSpeedContour :
		public AnimationSpeedContour  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SpeedSampledAnimationSpeedContour };
		static constexpr auto VTABLE{ VTABLE::SpeedSampledAnimationSpeedContour };

		// members
		std::uint8_t unk58[0x50];  // 58
	};
	static_assert(sizeof(SpeedSampledAnimationSpeedContour) == 0xA8);
}
