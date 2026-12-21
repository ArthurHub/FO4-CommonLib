#include "RE/Bethesda/Actor.h"

#include "RE/Bethesda/ActiveEffect.h"
#include "RE/Bethesda/TESBoundAnimObjects.h"
#include "RE/Bethesda/TESBoundObjects.h"

namespace RE
{
	/**
	 * The effect's target when it is an actor, else null.
	 */
	Actor* ActiveEffect::GetTargetActor() const
	{
		return target && target->MagicTargetIsActor() ? static_cast<Actor*>(target) : nullptr;
	}

	TESNPC* Actor::GetNPC() const noexcept
	{
		const auto objRef = GetObjectReference();
		assert(objRef->GetFormType() == ENUM_FORM_ID::kNPC_);
		return static_cast<TESNPC*>(objRef);
	}
}
