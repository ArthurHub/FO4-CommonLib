# Actors and inventory

An actor is a reference in the world. An inventory entry groups copies of one base object, such as a rifle.
Two rifles with different attachments can share the entry while belonging to different stacks.

## Find the right object

| What you have | What to use |
| --- | --- |
| The player in a loaded game | [`PlayerCharacter::GetSingleton()`](../include/RE/Bethesda/PlayerCharacter.h) |
| A full form ID from the running game | [`TESForm::GetFormByID<T>(id)`](../include/RE/Bethesda/TESForms.h) |
| A file name and an ID local to that file | [`TESDataHandler::LookupForm(localID, fileName)`](../include/RE/Bethesda/TESDataHandler.h) on the data handler singleton |
| A reference you need again later in the session | [`ObjectRefHandle`](../include/RE/Bethesda/BSPointerHandle.h) from `ref.GetHandle()` |

Check lookups for null. The file-based lookup accounts for the current load order, including light plugins.
For a handle, call `get()` and keep the returned `NiPointer` alive while using the reference. A nonempty handle
can refer to an object that has since disappeared.

```cpp
#include "RE/Fallout.h"

std::optional<RE::NiPoint3> PositionOf(RE::ObjectRefHandle handle)
{
    if (auto ref = handle.get()) {
        return ref->GetPosition();
    }
    return std::nullopt;
}
```

For an actor's height, [`Actor::GetHeight()`](../include/RE/Bethesda/Actor.h) returns game units.
An actor in high process caches the first result. Calling it again after changing scale can give the old height.

## Count items

Choose the quantity first. For example, three rifles in two stacks contribute one entry, two stacks and three copies.

| Question | API |
| --- | --- |
| How many different entries does this reference hold? | `TESObjectREFR::GetInventoryItemCount()` |
| How many copies of one object are in this list? | `BGSInventoryList::GetCount(object)` |
| How many copies are in this entry? | `BGSInventoryItem::GetCount()` |
| How many copies share this stack's extra data? | `BGSInventoryItem::Stack::GetCount()` |

[`GetInventoryItem(object)`](../include/RE/Bethesda/TESObjectREFRs.h) returns a borrowed entry pointer.
Adding or removing **any** item may move the entry. Look it up again after the change.

## Inspect equipped stacks

Call this on the game thread with a live actor. [`ForEachStack`](../include/RE/Bethesda/TESObjectREFRs.h)
takes no lock, so hold the list's read lock during traversal. The first callback selects entries. The second
returns `true` to continue or `false` to end the entire traversal.

```cpp
#include "RE/Fallout.h"

std::vector<RE::TESFormID> EquippedStacks(RE::Actor& actor)
{
    std::vector<RE::TESFormID> ids;
    if (auto* list = actor.inventoryList) {
        const RE::BSAutoReadLock lock{ list->rwLock };
        list->ForEachStack(
            [](const RE::BGSInventoryItem& item) { return item.object != nullptr; },
            [&](const RE::BGSInventoryItem& item, const RE::BGSInventoryItem::Stack& stack) {
                if (stack.IsEquipped()) {
                    ids.push_back(item.object->GetFormID());
                }
                return true;
            });
    }
    return ids;
}
```

This returns one base form ID per equipped stack. Duplicate IDs are possible. Perform equipment changes after
releasing the lock. For a single equip index, [`Actor::GetEquippedItem`](../include/RE/Bethesda/Actor.h)
returns an instance whose `object` is null when the slot is empty.

A stack index belongs to one entry and can change when stacks merge.
[`BGSInventoryItem::IsQuestObject(index)`](../include/RE/Bethesda/BGSInventoryItem.h) checks just that stack.
Passing `-1` returns false. Use `TESObjectREFR::HasQuestObject()` to ask whether the reference carries any quest item.

When using [`ActorEquipManager::EquipObject`](../include/RE/Bethesda/Actor.h), leave `a_forceEquip` false
if the player should be able to swap the item. Setting it locks the slot until the item is unequipped.
