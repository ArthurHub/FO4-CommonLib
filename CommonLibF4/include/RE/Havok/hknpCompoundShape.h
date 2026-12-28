#pragma once

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMemoryAllocator.h"
#include "RE/Havok/hkMemoryRouter.h"
#include "RE/Havok/hknpCompositeShape.h"
#include "RE/Havok/hknpShapeInstance.h"
#include "RE/Havok/hknpShapeSignals.h"

namespace RE
{
	/// Construction info for a compound shape.
	struct hknpCompoundShapeCinfo
	{
	public:
		// RETYPED: was REL::ID, which has no 1.10.984 or 1.11.x ID and stopped those games with the missing-ID box.
		static constexpr REL::RelocationID ConstructorID{ 1066123, 2257225 };  // FO4VR 0x1416E1CF0

		/// True when FO4VR's constructor starts with the expected code.
		[[nodiscard]] static bool VRCodeMatches()
		{
			static constexpr std::uint8_t code[]{ 0x33, 0xC0, 0x48, 0x89, 0x11, 0x44, 0x89, 0x41 };
			return REL::code_matches(ConstructorID.address(), code);
		}

		/// Without a_massConfig the shape gets no mass properties.
		hknpCompoundShapeCinfo(const hknpShapeInstance* a_instances, std::int32_t a_numInstances, hknpShape::MassConfig* a_massConfig = nullptr)
		{
			using func_t = hknpCompoundShapeCinfo* (*)(hknpCompoundShapeCinfo*, const hknpShapeInstance*, std::int32_t, hknpShape::MassConfig*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1066123, 2257225) };  // VR: checked
			func(this, a_instances, a_numInstances, a_massConfig);
		}

		// members
		const hknpShapeInstance* instances;         // 00
		std::int32_t             numInstances;      // 08
		std::int32_t             instanceCapacity;  // 0C - the shape reserves max(numInstances, instanceCapacity)
		// RENAMED: was unk10.
		bool         isMutable;  // 10 - the shape's isMutable; hknpDynamicCompoundShape sets it anyway
		std::uint8_t pad11[7];   // 11
		// RETYPED: was void*.
		hknpShape::MassConfig* massConfig;      // 18
		hknpShapeInstanceId*   instanceIdsOut;  // 20 - receives each instance's id, in order; may be nullptr
	};
	static_assert(sizeof(hknpCompoundShapeCinfo) == 0x28);

	/**
	 * The base of the shapes made of child shapes, each in an hknpShapeInstance. An instance's ID is its index, and its
	 * shape key too, in the top numShapeKeyBits bits.
	 */
	class __declspec(novtable) hknpCompoundShape :
		public hknpCompositeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompoundShape };
		static constexpr auto VTABLE{ VTABLE::hknpCompoundShape };

		// add
		virtual bool UpdateAabb();                                                    // 1E - true when aabb has changed
		virtual void GetInstanceAabb(hknpShapeInstanceId a_id, hkAabb& a_out) const;  // 1F

		/**
		 * The child of that ID, or nullptr when there is none: the array has free slots.
		 */
		[[nodiscard]] const hknpShapeInstance* GetInstance(hknpShapeInstanceId a_id) const
		{
			if (a_id.value < 0 || a_id.value >= numInstances || instances[a_id.value].IsFree()) {
				return nullptr;
			}
			return std::addressof(instances[a_id.value]);
		}

		// members
		hknpShapeInstance* instances;                 // 60 - instance array, indexed by hknpShapeInstanceId
		std::int32_t       numInstances;              // 68 - array size, free slots included
		std::int32_t       instanceCapacityAndFlags;  // 6C
		std::int32_t       firstFreeInstance;         // 70 - head of the free-slot list, -1 when none
		hkAabb             aabb;                      // 80
		hkBool             isMutable;                 // A0 - only then GetMutationSignals gives mutationSignals
		hknpShapeSignals   mutationSignals;           // A8
	};
	static_assert(sizeof(hknpCompoundShape) == 0xC0);

	namespace detail
	{
		/**
		 * Builds a compound with its engine constructor, in memory of the Havok heap of the calling thread, which the
		 * engine frees it to. nullptr when the thread has no Havok heap or the allocation fails.
		 */
		template <class Shape>
		[[nodiscard]] Shape* CreateCompoundShape(const hknpCompoundShapeCinfo& a_cinfo, REL::RelocationID a_constructor)
		{
			auto* router = hkMemoryRouter::GetInstancePtr();
			void* storage = router && router->heap ? router->heap->BlockAlloc(static_cast<std::int32_t>(sizeof(Shape))) : nullptr;
			if (!storage) {
				return nullptr;
			}
			std::memset(storage, 0, sizeof(Shape));
			using func_t = Shape* (*)(void*, const hknpCompoundShapeCinfo&);
			const REL::Relocation<func_t> func{ a_constructor };
			return func(storage, a_cinfo);
		}
	}
}
