#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSIRagdollContactListenerModifierSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIRagdollContactListenerModifierSingleton };
		static constexpr auto VTABLE{ VTABLE::BSIRagdollContactListenerModifierSingleton };

		// add
		virtual ~BSIRagdollContactListenerModifierSingleton();  // 00
		virtual void ModifyListenerAttachmentImpl();            // 01 - PDB: BSRagdollContactListenerModifierInterface::ModifyListenerAttachmentImpl(hkbContext&,BSRagdollContactListenerModifier&,bool)
		virtual void Unk_02();                                  // 02
	};
	static_assert(sizeof(BSIRagdollContactListenerModifierSingleton) == 0x8);
}
