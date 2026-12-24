#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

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
