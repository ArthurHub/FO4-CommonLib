#pragma once

namespace RE
{
	/**
	 * A class of the engine's. It takes 0x10 bytes on every version, not the 8 declared: a BSFixedString is at 08, which its
	 * constructor makes and its destructor releases. A class a mod derives from it must leave 08 alone.
	 */
	class __declspec(novtable) CombatBlackboardMemberBase
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBlackboardMemberBase };
		static constexpr auto VTABLE{ VTABLE::CombatBlackboardMemberBase };

		// add
		virtual ~CombatBlackboardMemberBase();  // 00
		virtual void Unk_01();                  // 01
		virtual void Unk_02();                  // 02
		virtual void Unk_03();                  // 03
		virtual void Unk_04();                  // 04
		virtual void MergeObjects();            // 05 - PDB: CombatBlackboardMember<CombatBlackboardMemberBase,BSTSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSTScatterTableDefaultHashPolicy>>::MergeObjects(void*,void*)
		virtual void SaveObject();              // 06 - PDB: CombatBlackboardMember<CombatBlackboardMemberBase,BSTSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSTScatterTableDefaultHashPolicy>>::SaveObject(BGSSaveGameBuffer*,void*)
		virtual void LoadObject();              // 07 - PDB: CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior*>::LoadObject(BGSLoadGameBuffer*,void*)
	};
	static_assert(sizeof(CombatBlackboardMemberBase) == 0x8);
}
