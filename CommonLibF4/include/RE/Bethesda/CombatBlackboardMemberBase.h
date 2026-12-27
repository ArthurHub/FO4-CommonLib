#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	/**
	 * A class of the engine's: the base of what the combat keeps under a key.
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

		// members
		BSFixedString unk08;  // 08 - from the constructor's argument
	};
	static_assert(sizeof(CombatBlackboardMemberBase) == 0x10);

	/**
	 * A CombatBlackboardMemberBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatStaticBlackboardMemberBase :
		public CombatBlackboardMemberBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatStaticBlackboardMemberBase };
		static constexpr auto VTABLE{ VTABLE::CombatStaticBlackboardMemberBase };

		// override (CombatBlackboardMemberBase)
		~CombatStaticBlackboardMemberBase() override;  // 00

		// members
		std::uint32_t unk10;  // 10 - zero when made
	};
	static_assert(sizeof(CombatStaticBlackboardMemberBase) == 0x18);
}
