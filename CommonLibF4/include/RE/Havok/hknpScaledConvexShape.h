#pragma once

#include "RE/Havok/hkMemoryRouter.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpShape.h"
#include "RE/Havok/hknpShapeKeyMask.h"
#include "RE/Havok/hknpShapeSignals.h"

namespace RE
{
	class hknpConvexShape;
	struct hknpShapeKeyMask;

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
	 * A hknpDecoratorShape of the engine's.
	 */
	class __declspec(novtable) hknpMaskedShape :
		public hknpDecoratorShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMaskedShape };
		static constexpr auto VTABLE{ VTABLE::hknpMaskedShape };
		struct MaskWrapper;

		// add
		virtual void ResetMask();      // 1E - PDB: hknpMaskedShape::resetMask(void)
		virtual bool CommitChanges();  // 1F

		/**
		 * Wraps a composite shape so that single triangles of it can be switched off: take them out through GetMask, then
		 * CommitChanges. Holds a reference to a_shape and has one the caller owns. It has no properties of its own: lend it
		 * a_shape's, or hits have no material, and take them back before it goes. Null when the thread has no Havok heap.
		 */
		[[nodiscard]] static hknpMaskedShape* Create(const hknpShape* a_shape)
		{
			auto* router = hkMemoryRouter::GetInstancePtr();
			void* storage = router && router->heap ? router->heap->BlockAlloc(0x70) : nullptr;
			return storage ? Construct(storage, a_shape) : nullptr;
		}

		/**
		 * Create in memory the caller has: 0x70 bytes of the thread's Havok heap, which the shape is freed to.
		 */
		static hknpMaskedShape* Construct(void* a_storage, const hknpShape* a_shape)
		{
			using func_t = decltype(&hknpMaskedShape::Construct);
			static REL::Relocation<func_t> func{ REL::RelocationID(236588, 2280866) };  // VR: tested
			return func(a_storage, a_shape);
		}

		/**
		 * The mask of a_shape's keys, all switched on at first. Change it only with the world locked for writing when a body has
		 * the shape.
		 */
		[[nodiscard]] hknpShapeKeyMask* GetMask() const noexcept { return REL::RelocateMember<hknpShapeKeyMask* const>(this, 0x40); }

		// members
		hknpShapeKeyMask* mask;               // 40
		std::uint8_t      maskWrapper[0x10];  // 48 - a MaskWrapper
		hknpShapeSignals  mutationSignals;    // 58
		std::int32_t      maskSize;           // 68
	};
	static_assert(sizeof(hknpMaskedShape) == 0x70);

	/**
	 * A hknpShapeKeyMask of the engine's.
	 */
	struct __declspec(novtable) hknpMaskedShape::MaskWrapper :
		public hknpShapeKeyMask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMaskedShape__MaskWrapper };
		static constexpr auto VTABLE{ VTABLE::hknpMaskedShape__MaskWrapper };

		// members
		void* maskedShape;  // 08
	};
	static_assert(sizeof(hknpMaskedShape::MaskWrapper) == 0x10);
}
