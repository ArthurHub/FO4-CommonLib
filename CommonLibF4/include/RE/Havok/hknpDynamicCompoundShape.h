#pragma once

// hknpDynamicCompoundShape — a compound shape whose children can move at runtime
//
// A compound shape is a list of child shapes (hknpShapeInstance), each placed by its own
// transform inside the parent body. The dynamic variant lets you move the children after the
// shape is built: change instance transforms with hknpShapeInstance::SetTransform, then hand
// them to UpdateInstances. Articulated furniture such as a power armor frame uses one for its
// collision.
//
// Usage (replace a body's compound with a copy whose children you can move):
//   std::array<RE::hknpShapeInstance, N> children = ...;     // copied from the original
//   std::array<RE::hknpShapeInstanceId, N> ids{};
//   RE::hknpCompoundShapeCinfo cinfo{ children.data(), N };
//   cinfo.instanceIdsOut = ids.data();
//   auto* shape = RE::hknpDynamicCompoundShape::Create(cinfo);  // holds one reference
//   ...
//   movedChildren[i] = *shape->GetInstance(ids[i]);             // the compound's own records, then SetTransform
//   shape->UpdateInstances(ids.data(), N, movedChildren.data());
//   shape->RemoveReference();                                  // when you no longer need it
//
// Layout and functions verified in Fallout4VR.exe 1.2.72: constructor 0x1416E42B0 and
// destructor 0x1416E4450 (vtable 0x142E017C8, last member at +0xC0), compound base
// constructor 0x1416E2BE0 (instance array at +0x60, size +0x68, flags +0x6C, free list +0x70).

#include "RE/Havok/hknpCompoundShape.h"

namespace RE
{
	class __declspec(novtable) hknpDynamicCompoundShape :
		public hknpCompoundShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDynamicCompoundShape };
		static constexpr auto VTABLE{ VTABLE::hknpDynamicCompoundShape };

		// RETYPED: was REL::ID, which has no 1.10.984 or 1.11.x ID and stopped those games with the missing-ID box.
		static constexpr REL::RelocationID ConstructorID{ 1316944, 2257246 };  // FO4VR 0x1416E42B0
		// RETYPED: was REL::ID, which has no 1.10.984 or 1.11.x ID and stopped those games with the missing-ID box.
		static constexpr REL::RelocationID UpdateInstancesID{ 1248513, 2257252 };  // FO4VR 0x1416E4850

		/// True when FO4VR's constructor and UpdateInstances start with the expected code.
		[[nodiscard]] static bool VRCodeMatches()
		{
			static constexpr std::uint8_t constructor[]{ 0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x74 };
			static constexpr std::uint8_t updateInstances[]{ 0x48, 0x89, 0x5C, 0x24, 0x18, 0x55, 0x41, 0x54 };
			return REL::code_matches(ConstructorID.address(), constructor) &&
			       REL::code_matches(UpdateInstancesID.address(), updateInstances);
		}

		/// Allocates a shape from the Havok heap of the calling thread and builds it from a_cinfo.
		/// Returns nullptr when the thread has no Havok heap or the allocation fails.
		/// The new shape holds one reference: release it with RemoveReference.
		[[nodiscard]] static hknpDynamicCompoundShape* Create(const hknpCompoundShapeCinfo& a_cinfo)
		{
			return detail::CreateCompoundShape<hknpDynamicCompoundShape>(a_cinfo, REL::RelocationID(1316944, 2257246));  // VR: tested
		}

		/// Replaces the instances named by a_ids with the records in a_instances. Havok's updateInstances.
		/// Each record must start as a copy of this compound's own, *GetInstance(id), then moved with
		/// SetTransform: it carries the child's place in the compound's tree (+0x3C), and another one
		/// moves the box of another child.
		void UpdateInstances(const hknpShapeInstanceId* a_ids, std::int32_t a_count, const hknpShapeInstance* a_instances)
		{
			using func_t = void (*)(hknpDynamicCompoundShape*, const hknpShapeInstanceId*, std::int32_t, const hknpShapeInstance*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1248513, 2257252) };  // VR: tested
			func(this, a_ids, a_count, a_instances);
		}

		// members
		hkReferencedObject* boundingVolumeData;  // C0 - counted, a hknpDynamicCompoundShapeData
	};
	static_assert(sizeof(hknpDynamicCompoundShape) == 0xD0);
}
