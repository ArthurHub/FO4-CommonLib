#pragma once

#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpShape.h"
#include "RE/Havok/hknpShapeKeyMask.h"
#include "RE/Havok/hknpShapeSignals.h"

namespace RE
{
	class hknpConvexShape;

	class __declspec(novtable) hknpDecoratorShape :
		public hknpShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDecoratorShape };
		static constexpr auto VTABLE{ VTABLE::hknpDecoratorShape };

		// members
		const hknpShape* coreShape;      // 30
		std::int32_t     coreShapeSize;  // 38
	};
	static_assert(offsetof(hknpDecoratorShape, coreShape) == 0x30);
	static_assert(sizeof(hknpDecoratorShape) == 0x40);

	class __declspec(novtable) hknpScaledConvexShapeBase :
		public hknpDecoratorShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpScaledConvexShapeBase };
		static constexpr auto VTABLE{ VTABLE::hknpScaledConvexShapeBase };

		// members
		hkVector4f scale;        // 40 - the lowest bit of w is set when the three are equal
		hkVector4f translation;  // 50 - after the scale, what keeps the surface where it belongs
	};
	static_assert(sizeof(hknpScaledConvexShapeBase) == 0x60);

	/**
	 * Another convex shape at a scale, which it holds one reference on.
	 */
	class __declspec(novtable) hknpScaledConvexShape :
		public hknpScaledConvexShapeBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpScaledConvexShape };
		static constexpr auto VTABLE{ VTABLE::hknpScaledConvexShape };

		// members
		hknpShapeSignals mutationSignals;  // 60
	};
	static_assert(sizeof(hknpScaledConvexShape) == 0x70);

	/**
	 * A hknpDecoratorShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpMaskedShape :
		public hknpDecoratorShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMaskedShape };
		static constexpr auto VTABLE{ VTABLE::hknpMaskedShape };
		struct MaskWrapper;

		// add
		virtual void Unk_1E();  // 1E - hknpMaskedShape::resetMask
		virtual void Unk_1F();  // 1F - hknpMaskedShape::commitChanges

		// members
		std::uint8_t unk40[0x30];  // 40
	};
	static_assert(sizeof(hknpMaskedShape) == 0x70);

	/**
	 * A hknpShapeKeyMask of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hknpMaskedShape::MaskWrapper :
		public hknpShapeKeyMask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMaskedShape__MaskWrapper };
		static constexpr auto VTABLE{ VTABLE::hknpMaskedShape__MaskWrapper };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(hknpMaskedShape::MaskWrapper) == 0x10);
}
