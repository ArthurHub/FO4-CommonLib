#include "RE/Bethesda/IMenu.h"

#include "RE/Bethesda/PlayerCharacter.h"
#include "RE/Bethesda/TESDataHandler.h"

namespace RE
{
	/**
	 * The two versions of the engine's function differ: 1.10.163 and VR have the test of one screen, 1.10.984 and later
	 * the loop over all of them.
	 */
	void LoadingMenu::CollectLoadScreens(LoadScreenCandidates& a_candidates)
	{
		const auto handler = TESDataHandler::GetSingleton();
		if (!handler) {
			return;
		}
		static REL::Relocation<std::uintptr_t> target{ REL::RelocationID(1161803, 2249240) };  // VR: tested
		if (REL::Module::IsNG()) {
			using func_t = void (*)(TESDataHandler*, ENUM_FORM_ID, LoadScreenCandidates&);
			reinterpret_cast<func_t>(target.address())(handler, ENUM_FORM_ID::kLSCR, a_candidates);
		} else {
			using func_t = bool (*)(LoadScreenCandidates&, TESForm*);
			for (const auto screen : handler->GetFormArray<TESLoadScreen>()) {
				reinterpret_cast<func_t>(target.address())(a_candidates, screen);
			}
		}
	}

	/**
	 * The engine's defaults (its constructor, OG 477218): no bench, the player as the inventory source, no item,
	 * showFeaturedItemMessage set and the other flags clear.
	 */
	WorkbenchMenuBase::InitParams::InitParams()
	{
		workbenchFurniture.reset();
		inventorySource = RE::PlayerCharacter::GetPlayerHandle();
	}
}
