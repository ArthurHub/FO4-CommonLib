#pragma once

#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiColorData.h"
#include "RE/NetImmerse/NiFloatData.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiInterpolator :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiInterpolator };

		// members
		float lastTime;  // 10
	};
	static_assert(sizeof(NiInterpolator) == 0x18);

	/**
	 * A NiInterpolator of the engine's. It adds no fields to NiInterpolator.
	 */
	class __declspec(novtable) NiKeyBasedInterpolator :
		public NiInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiKeyBasedInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiKeyBasedInterpolator };
	};
	static_assert(sizeof(NiKeyBasedInterpolator) == 0x18);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) NiColorInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiColorInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiColorInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiColorInterpolator };

		// members
		NiColorA               value;      // 18
		NiPointer<NiColorData> data;       // 28
		std::uint32_t          lastIndex;  // 30
	};
	static_assert(sizeof(NiColorInterpolator) == 0x38);

	/**
	 * A NiInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplineInterpolator :
		public NiInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineInterpolator };

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(NiBSplineInterpolator) == 0x30);

	/**
	 * A NiBSplineInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplineColorInterpolator :
		public NiBSplineInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineColorInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineColorInterpolator };

		// members
		std::uint8_t unk30[0x18];  // 30
	};
	static_assert(sizeof(NiBSplineColorInterpolator) == 0x48);

	/**
	 * A NiBSplineColorInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplineCompColorInterpolator :
		public NiBSplineColorInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineCompColorInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineCompColorInterpolator };

		// members
		std::uint8_t unk48[0x8];  // 48
	};
	static_assert(sizeof(NiBSplineCompColorInterpolator) == 0x50);

	/**
	 * A NiBSplineInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplineFloatInterpolator :
		public NiBSplineInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineFloatInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineFloatInterpolator };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(NiBSplineFloatInterpolator) == 0x38);

	/**
	 * A NiBSplineFloatInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplineCompFloatInterpolator :
		public NiBSplineFloatInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineCompFloatInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineCompFloatInterpolator };

		// members
		std::uint8_t unk38[0x8];  // 38
	};
	static_assert(sizeof(NiBSplineCompFloatInterpolator) == 0x40);

	/**
	 * A NiBSplineInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplinePoint3Interpolator :
		public NiBSplineInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplinePoint3Interpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplinePoint3Interpolator };

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(NiBSplinePoint3Interpolator) == 0x40);

	/**
	 * A NiBSplinePoint3Interpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplineCompPoint3Interpolator :
		public NiBSplinePoint3Interpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineCompPoint3Interpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineCompPoint3Interpolator };

		// members
		std::uint8_t unk40[0x8];  // 40
	};
	static_assert(sizeof(NiBSplineCompPoint3Interpolator) == 0x48);

	/**
	 * A NiBSplineInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplineTransformInterpolator :
		public NiBSplineInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineTransformInterpolator };

		// members
		std::uint8_t unk30[0x30];  // 30
	};
	static_assert(sizeof(NiBSplineTransformInterpolator) == 0x60);

	/**
	 * A NiBSplineTransformInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplineCompTransformInterpolator :
		public NiBSplineTransformInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineCompTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineCompTransformInterpolator };

		// members
		std::uint8_t unk60[0x18];  // 60
	};
	static_assert(sizeof(NiBSplineCompTransformInterpolator) == 0x78);

	/**
	 * A NiKeyBasedInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiTransformInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiTransformInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiTransformInterpolator };

		// members
		std::uint8_t unk18[0x30];  // 18
	};
	static_assert(sizeof(NiTransformInterpolator) == 0x48);

	/**
	 * A NiTransformInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSRotAccumTransfInterpolator :
		public NiTransformInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRotAccumTransfInterpolator };
		static constexpr auto VTABLE{ VTABLE::BSRotAccumTransfInterpolator };

		// members
		std::uint8_t unk48[0x10];  // 48
	};
	static_assert(sizeof(BSRotAccumTransfInterpolator) == 0x58);

	/**
	 * A NiKeyBasedInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTreadTransfInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTreadTransfInterpolator };
		static constexpr auto VTABLE{ VTABLE::BSTreadTransfInterpolator };

		// members
		std::uint8_t unk18[0x20];  // 18
	};
	static_assert(sizeof(BSTreadTransfInterpolator) == 0x38);

	/**
	 * A NiKeyBasedInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBoolInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoolInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBoolInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBoolInterpolator };

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(NiBoolInterpolator) == 0x30);

	/**
	 * A NiBoolInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBoolTimelineInterpolator :
		public NiBoolInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoolTimelineInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBoolTimelineInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBoolTimelineInterpolator };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(NiBoolTimelineInterpolator) == 0x38);

	/**
	 * A NiKeyBasedInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPathInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPathInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiPathInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPathInterpolator };

		// members
		std::uint8_t unk18[0x60];  // 18
	};
	static_assert(sizeof(NiPathInterpolator) == 0x78);

	/**
	 * A NiKeyBasedInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPoint3Interpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPoint3Interpolator };
		static constexpr auto VTABLE{ VTABLE::NiPoint3Interpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPoint3Interpolator };

		// members
		std::uint8_t unk18[0x20];  // 18
	};
	static_assert(sizeof(NiPoint3Interpolator) == 0x38);

	/**
	 * A NiKeyBasedInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiQuaternionInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiQuaternionInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiQuaternionInterpolator };

		// members
		std::uint8_t unk18[0x20];  // 18
	};
	static_assert(sizeof(NiQuaternionInterpolator) == 0x38);

	/**
	 * A NiInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBlendInterpolator :
		public NiInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBlendInterpolator };

		// members
		std::uint8_t unk18[0x30];  // 18
	};
	static_assert(sizeof(NiBlendInterpolator) == 0x48);

	/**
	 * A NiBlendInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBlendAccumTransformInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendAccumTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendAccumTransformInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBlendAccumTransformInterpolator };

		// members
		std::uint8_t unk48[0x30];  // 48
	};
	static_assert(sizeof(NiBlendAccumTransformInterpolator) == 0x78);

	/**
	 * A NiBlendInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSBlendTreadTransfInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBlendTreadTransfInterpolator };
		static constexpr auto VTABLE{ VTABLE::BSBlendTreadTransfInterpolator };

		// members
		std::uint8_t unk48[0x8];  // 48
	};
	static_assert(sizeof(BSBlendTreadTransfInterpolator) == 0x50);

	/**
	 * A NiBlendInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBlendBoolInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendBoolInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendBoolInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBlendBoolInterpolator };

		// members
		std::uint8_t unk48[0x8];  // 48
	};
	static_assert(sizeof(NiBlendBoolInterpolator) == 0x50);

	/**
	 * A NiBlendInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBlendColorInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendColorInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendColorInterpolator };

		// members
		std::uint8_t unk48[0x18];  // 48
	};
	static_assert(sizeof(NiBlendColorInterpolator) == 0x60);

	/**
	 * A NiBlendInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBlendFloatInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendFloatInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendFloatInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBlendFloatInterpolator };

		// members
		std::uint8_t unk48[0x8];  // 48
	};
	static_assert(sizeof(NiBlendFloatInterpolator) == 0x50);

	/**
	 * A NiBlendInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBlendPoint3Interpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendPoint3Interpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendPoint3Interpolator };

		// members
		std::uint8_t unk48[0x10];  // 48
	};
	static_assert(sizeof(NiBlendPoint3Interpolator) == 0x58);

	/**
	 * A NiBlendInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBlendQuaternionInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendQuaternionInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendQuaternionInterpolator };

		// members
		std::uint8_t unk48[0x10];  // 48
	};
	static_assert(sizeof(NiBlendQuaternionInterpolator) == 0x58);

	/**
	 * A NiBlendInterpolator of the engine's. It adds no fields to NiBlendInterpolator.
	 */
	class __declspec(novtable) NiBlendTransformInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendTransformInterpolator };
	};
	static_assert(sizeof(NiBlendTransformInterpolator) == 0x48);

	/**
	 * A NiInterpolator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiLookAtInterpolator :
		public NiInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiLookAtInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiLookAtInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiLookAtInterpolator };

		// members
		std::uint8_t unk18[0x50];  // 18
	};
	static_assert(sizeof(NiLookAtInterpolator) == 0x68);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) NiFloatInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiFloatInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiFloatInterpolator };

		// members
		float                  value;      // 18
		NiPointer<NiFloatData> data;       // 20
		std::uint32_t          lastIndex;  // 28
	};
	static_assert(sizeof(NiFloatInterpolator) == 0x30);
}
