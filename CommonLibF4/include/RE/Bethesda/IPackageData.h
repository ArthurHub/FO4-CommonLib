#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IPackageData
	{
	public:
		static constexpr auto RTTI{ RTTI::IPackageData };
		static constexpr auto VTABLE{ VTABLE::IPackageData };

		// add
		virtual ~IPackageData();                                            // 00
		virtual void                 Unk_01();                              // 01
		virtual void                 Load();                                // 02 - PDB: BGSNamedPackageData<IPackageData>::Load(TESFile*)
		virtual void                 Copy();                                // 03 - PDB: BGSPackageDataBool::Copy(IPackageData*)
		virtual bool                 Compare(IPackageData* a_packageData);  // 04
		virtual void                 Validate();                            // 05 - PDB: BGSPackageDataTopic::Validate(BGSPackageDataValidationContext&)
		virtual void                 RemapInterruptData();                  // 06 - PDB: BGSPackageDataLocation::RemapInterruptData(PACK_INTERRUPT_TARGET,PACK_INTERRUPT_LOCATION,BSPointerHandle<TESObjectREFR>)
		virtual void                 SaveGame();                            // 07 - PDB: BGSPackageDataBool::SaveGame(BGSSaveFormBuffer*)
		virtual void                 LoadGame();                            // 08 - PDB: BGSPackageDataBool::LoadGame(BGSLoadFormBuffer*)
		virtual void                 Unk_09();                              // 09
		virtual void                 GetDescription() const;                // 0A - PDB: BGSPackageDataRefOLD::GetDescription(BSStringT<char,-1,DynamicMemoryManagementPol> &,TESForm *)const
		virtual const BSFixedString& GetTypeName() const;                   // 0B
		virtual void                 Unk_0C();                              // 0C
	};
	static_assert(sizeof(IPackageData) == 0x8);
}
