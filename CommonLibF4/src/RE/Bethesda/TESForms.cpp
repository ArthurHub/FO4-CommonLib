#include "RE/Bethesda/TESForms.h"

#include "RE/Bethesda/BGSDefaultObjectManager.h"
#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/FormFactory.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/Bethesda/TESWorldSpace.h"

namespace RE
{
	/**
	 * The name the form type's factory gives (IFormFactory::GetFormName), or "UNKNOWN" for a type without a factory. This
	 * is the game's body: its own function takes the type on 1.10.163 and VR, the form on 1.10.984 and later.
	 */
	const char* TESForm::GetFormTypeName(ENUM_FORM_ID a_formType)
	{
		const auto factories = IFormFactory::GetFormFactories();
		const auto index = static_cast<std::size_t>(std::to_underlying(a_formType));
		const auto factory = index < factories.size() ? factories[index] : nullptr;
		return factory ? factory->GetFormName() : "UNKNOWN";
	}

	bool BGSLocation::IsChild(const BGSLocation* a_possibleChild) const
	{
		if (a_possibleChild) {
			for (auto it = a_possibleChild->parentLoc; it; it = it->parentLoc) {
				if (this == it) {
					return true;
				}
			}
		}
		return false;
	}

	bool BGSLocation::IsParent(const BGSLocation* a_possibleParent) const
	{
		if (a_possibleParent) {
			for (auto it = parentLoc; it; it = it->parentLoc) {
				if (a_possibleParent == it) {
					return true;
				}
			}
		}
		return false;
	}

	/**
	 * Calls a_callback on each reference of the cell, the last one first, so that the one it is given may go from the cell.
	 * kStop ends the walk and is returned. The cell's references are locked meanwhile.
	 */
	BSContainer::ForEachResult TESObjectCELL::ForEachReference(const std::function<BSContainer::ForEachResult(TESObjectREFR*)>& a_callback)
	{
		const BSAutoLock locker{ spinLock };
		for (auto i = references.size(); i > 0; --i) {
			if (i > references.size()) {
				continue;
			}
			const auto ref = references[i - 1];
			if (ref && a_callback(ref.get()) == BSContainer::ForEachResult::kStop) {
				return BSContainer::ForEachResult::kStop;
			}
		}
		return BSContainer::ForEachResult::kContinue;
	}

	/**
	 * The same for the references within a_radius of a_origin.
	 */
	BSContainer::ForEachResult TESObjectCELL::ForEachReferenceInRange(const NiPoint3& a_origin, float a_radius, const std::function<BSContainer::ForEachResult(TESObjectREFR*)>& a_callback)
	{
		return ForEachReference([&](TESObjectREFR* a_ref) {
			return a_origin.GetSquaredDistance(a_ref->GetPosition()) <= a_radius * a_radius ? a_callback(a_ref) : BSContainer::ForEachResult::kContinue;
		});
	}

	TESWaterForm* TESObjectCELL::GetWaterType() const noexcept
	{
		const auto xWater = extraList ? extraList->GetByType<ExtraCellWaterType>() : nullptr;
		auto       water = xWater ? xWater->water : nullptr;
		if (!water) {
			water = IsExterior() && worldSpace ? worldSpace->GetWaterType() : nullptr;
			if (!water) {
				REL::Relocation<TESWaterForm**> defaultWater{ REL::RelocationID(289864, 2691845, 289864, 4799138) };
				water = *defaultWater;
			}
		}

		return water;
	}
}
