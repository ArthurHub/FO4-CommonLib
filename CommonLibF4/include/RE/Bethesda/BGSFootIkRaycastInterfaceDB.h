#pragma once

#include "RE/Bethesda/BSIFootIkRaycastInterfaceDB.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSIFootIkRaycastInterfaceDB of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSFootIkRaycastInterfaceDB :
		public BSIFootIkRaycastInterfaceDB,                  // 00
		public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSFootIkRaycastInterfaceDB };
		static constexpr auto VTABLE{ VTABLE::BGSFootIkRaycastInterfaceDB };

		/**
		 * The game's one, or null before it is made.
		 */
		[[nodiscard]] static BGSFootIkRaycastInterfaceDB* GetSingleton()
		{
			static REL::Relocation<BGSFootIkRaycastInterfaceDB**> data{ REL::VariantID(1127541, 2690997, 0x5A38C30, 4798290) };  // VR: checked
			return *data;
		}

		/**
		 * Makes the singleton, once at the start of the game.
		 */
		static void InitSDM()
		{
			using func_t = decltype(&BGSFootIkRaycastInterfaceDB::InitSDM);
			static REL::Relocation<func_t> func{ REL::RelocationID(926963, 2214354) };  // VR: checked
			return func();
		}

		/**
		 * The constructor, which InitSDM calls on the exe's own object.
		 */
		[[nodiscard]] BGSFootIkRaycastInterfaceDB* ctor()
		{
			using func_t = decltype(&BGSFootIkRaycastInterfaceDB::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(1220813, 2214351, 0x7F7EC0) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t unk09[0x4F];  // 09
	};
	static_assert(sizeof(BGSFootIkRaycastInterfaceDB) == 0x58);
}
