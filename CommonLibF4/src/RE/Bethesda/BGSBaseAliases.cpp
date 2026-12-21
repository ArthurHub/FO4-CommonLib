#include "RE/Bethesda/BGSBaseAliases.h"

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BGSStoryManagerTreeForm.h"
#include "RE/Bethesda/FormUtil.h"

namespace RE
{
	/**
	 * The script VM's type of the alias, from its QType(): what the VM takes with the alias to make its handle.
	 */
	VMTypeID BGSBaseAlias::GetVMTypeID() const
	{
		const std::string_view type{ QType().c_str() };
		if (type == BGSRefAlias::TYPE) {
			return BGSRefAlias::TYPE_ID;
		} else if (type == BGSLocAlias::TYPE) {
			return BGSLocAlias::TYPE_ID;
		} else if (type == BGSRefCollectionAlias::TYPE) {
			return BGSRefCollectionAlias::TYPE_ID;
		}
		return BGSBaseAlias::TYPE_ID;
	}

	/**
	 * The reference the alias holds in its quest (TESQuest::GetAliasedRef), or null.
	 */
	TESObjectREFR* BGSRefAlias::GetReference() const
	{
		if (!owningQuest) {
			return nullptr;
		}
		BSPointerHandle<TESObjectREFR> handle;
		owningQuest->GetAliasedRef(std::addressof(handle), aliasID);
		return handle.get().get();
	}

	/**
	 * The actor the alias holds, or null where it holds none or a reference that isn't an actor.
	 */
	Actor* BGSRefAlias::GetActorReference() const
	{
		const auto ref = GetReference();
		return ref ? ref->As<Actor>() : nullptr;
	}
}
