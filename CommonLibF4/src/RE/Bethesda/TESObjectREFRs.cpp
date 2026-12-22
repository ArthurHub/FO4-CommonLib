#include "RE/Bethesda/TESObjectREFRs.h"

#include "RE/Bethesda/BSAnimationGraph.h"
#include "RE/NetImmerse/NiAVObject.h"

namespace RE
{
	BIPOBJECT::~BIPOBJECT()
	{
		Dtor();
		stl::memzero(this);
	}

	/**
	 * True when the holder has a graph manager: the answer of GetAnimationGraphManagerImpl, as the engine's own
	 * function (1.10.984 and later: 2214533) gives it.
	 */
	bool IAnimationGraphManagerHolder::HasAnimationGraphManager() const
	{
		BSTSmartPointer<BSAnimationGraphManager> manager;
		return GetAnimationGraphManagerImpl(manager);
	}

	TESObjectREFR* TESObjectREFR::FindReferenceFor3D(NiAVObject* a_object3D)
	{
		using func_t = decltype(&TESObjectREFR::FindReferenceFor3D);
		static REL::Relocation<func_t> func{ REL::RelocationID(766937, 2201082) };  // VR: tested
		return func(a_object3D);
	}

}
