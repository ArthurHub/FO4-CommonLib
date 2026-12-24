#pragma once

namespace RE
{
	class BGSGamebryoSequenceGenerator;
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IGamebryoSequenceGeneratorHolderSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::IGamebryoSequenceGeneratorHolderSingleton };
		static constexpr auto VTABLE{ VTABLE::IGamebryoSequenceGeneratorHolderSingleton };

		// add
		virtual ~IGamebryoSequenceGeneratorHolderSingleton();                                            // 00
		virtual void ActivateSequenceImpl();                                                             // 01 - PDB: BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl(hkbBehaviorGraph&,BGSGamebryoSequenceGenerator&,float&,hkArray<BGSGamebryoSequenceTrigger,hkContainerHeapAllocator>&)
		virtual bool DeactivateSequenceImpl(BGSGamebryoSequenceGenerator& a_gamebryoSequenceGenerator);  // 02
		virtual void UpdateSequenceImpl();                                                               // 03 - PDB: BGSGamebryoSequenceGeneratorHolderSingleton::UpdateSequenceImpl(BGSGamebryoSequenceGenerator&,float&)
	};
	static_assert(sizeof(IGamebryoSequenceGeneratorHolderSingleton) == 0x8);
}
