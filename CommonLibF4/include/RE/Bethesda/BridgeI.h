#pragma once

namespace RE
{
	namespace BGSMod::Property
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) BridgeI
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSMod__Property__BridgeI };
			static constexpr auto VTABLE{ VTABLE::BGSMod__Property__BridgeI };

			// add
			virtual void Unk_00();                                                                                                        // 00
			virtual void GetPropertyIndex();                                                                                              // 01 - PDB: BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyIndex(char*)
			virtual void Unk_02();                                                                                                        // 02
			virtual void Unk_03();                                                                                                        // 03
			virtual void Unk_04();                                                                                                        // 04
			virtual void Unk_05();                                                                                                        // 05
			virtual void Unk_06();                                                                                                        // 06
			virtual void GetViewablePropertyName();                                                                                       // 07 - PDB: BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetViewablePropertyName(uint)
			virtual void ApplyMods(void* a_object, BGSObjectInstanceExtra& a_objectInstanceExtra, TESBoundObject* a_boundObject);         // 09 - result unproven (void kept)
			virtual void ApplyMods(void* a_object, BGSMod::Property::Mod* a_mod, TESBoundObject* a_boundObject, std::uint32_t a_number);  // 08 - result unproven (void kept)
			virtual void Unk_0A();                                                                                                        // 0A
		};
		static_assert(sizeof(BridgeI) == 0x8);
	}
}
