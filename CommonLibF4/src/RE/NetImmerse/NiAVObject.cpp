#include "RE/NetImmerse/NiAVObject.h"

#include "RE/Bethesda/BSGeometry.h"
#include "RE/Bethesda/BSVisit.h"
#include "RE/NetImmerse/NiCollisionObject.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiUpdateData.h"

namespace RE
{
	NiAVObject::NiAVObject()
	{
		stl::emplace_vtable(this);
		local.MakeIdentity();
		world.MakeIdentity();
		previousWorld.MakeIdentity();
		flags.flags = 0xE;
	}

	NiAVObject::~NiAVObject() {}  // NOLINT(modernize-use-equals-default)

	void NiAVObject::CullGeometry(bool a_cull)
	{
		BSVisit::TraverseScenegraphGeometries(this, [&](BSGeometry* a_geo) -> BSVisit::BSVisitControl {
			a_geo->SetAppCulled(a_cull);
			return BSVisit::BSVisitControl::kContinue;
		});
	}

	void NiAVObject::CullNode(bool a_cull)
	{
		BSVisit::TraverseScenegraphObjects(this, [&](NiAVObject* a_object) -> BSVisit::BSVisitControl {
			a_object->SetAppCulled(a_cull);
			return BSVisit::BSVisitControl::kContinue;
		});
	}

	/**
	 * The engine's update: clears a_data's two counters (+0x12, +0x14), runs the downward pass, then the parent's upward
	 * pass unless a_data's flag 0x200 is set.
	 */
	void NiAVObject::Update(NiUpdateData& a_data)
	{
		using func_t = decltype(&NiAVObject::Update);
		static REL::Relocation<func_t> func{ REL::RelocationID(121052, 2270101) };  // VR: checked
		return func(this, a_data);
	}
}
