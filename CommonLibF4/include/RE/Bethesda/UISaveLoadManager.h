#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) UISaveLoadManager :
		public BSTSingletonSDM<UISaveLoadManager>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::UISaveLoadManager };
		static constexpr auto VTABLE{ VTABLE::UISaveLoadManager };

		// add
		virtual ~UISaveLoadManager();  // 00

		/**
		 * What PerformSaveValidityChecks calls for an answer.
		 */
		using Callback_t = void();

		/**
		 * The check whether a save may be loaded as it is. The retail games have none: it calls a_accepted, unless
		 * that is null, and returns true. The first argument, the manager, isn't read.
		 */
		[[nodiscard]] static bool PerformSaveValidityChecks(void* a_unused, Callback_t* a_accepted, Callback_t* a_declined)
		{
			using func_t = decltype(&UISaveLoadManager::PerformSaveValidityChecks);
			static REL::Relocation<func_t> func{ REL::RelocationID(1281237, 2249680) };  // VR: checked
			return func(a_unused, a_accepted, a_declined);
		}

		// members
		std::uint64_t unk10[0xA];  // 10
	};
	static_assert(sizeof(UISaveLoadManager) == 0x60);
}
