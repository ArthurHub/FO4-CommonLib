# Messages and events

Use F4SE messages for the plugin lifecycle. Use the game's event sources for things that happen during play,
such as a menu closing, an item moving or an actor dying.

## Choose when to register

The [starter plugin](getting-started.md) registers its message listener once, in `F4SEPlugin_Load` after
`F4SE::Init`. The default sender is F4SE. See [MessagingInterface](../include/F4SE/Interfaces.h).

| Message | Typical work |
| --- | --- |
| `kPostLoad` | Connect to another plugin after the DLLs have loaded |
| `kGameLoaded` | Register a UI sink at the main menu. A save may not be loaded yet |
| `kPreLoadGame` | Release state associated with the previous save |
| `kPostLoadGame` | Resolve references again after a successful load |
| `kNewGame` | Reset state for a new game |

## Log menus opening and closing

Add `#include "RE/Fallout.h"` to the starter plugin and replace its `OnMessage` function with the code below.
Open and close the Pip-Boy in game and look for the menu name in the plugin log.

```cpp
class MenuLog final : public RE::BSTEventSink<RE::MenuOpenCloseEvent>
{
public:
    RE::BSEventNotifyControl ProcessEvent(
        const RE::MenuOpenCloseEvent& event,
        RE::BSTEventSource<RE::MenuOpenCloseEvent>*) override
    {
        F4SE::log::info("{} {}", event.menuName.c_str(), event.opening ? "opened" : "closed");
        return RE::BSEventNotifyControl::kContinue;
    }
};

void OnMessage(F4SE::MessagingInterface::Message* message)
{
    if (message->type == F4SE::MessagingInterface::kGameLoaded) {
        if (auto* ui = RE::UI::GetSingleton()) {
            static MenuLog sink;
            ui->RegisterSink<RE::MenuOpenCloseEvent>(&sink);
        } else {
            F4SE::log::error("UI unavailable at kGameLoaded");
        }
    }
}
```

[UI](../include/RE/Bethesda/UI.h) owns the event source. The source stores a pointer to the sink, so the
example gives the sink static lifetime. For a shorter-lived sink, call `UnregisterSink` on the same source
before destroying it and ensure any callback in progress has returned.

## Find another event

Start with the payload in [Events.h](../include/RE/Bethesda/Events.h). Some events, including
`TESContainerChangedEvent`, provide their own `GetEventSource()`. For others, search for
`BSTEventSource<EventName>` to find the object that publishes them. For a container change,
`baseObjectFormID` identifies the item type and `oldContainerFormID` and `newContainerFormID` identify the
two sides of the transfer. See [actors and inventory](actors-and-inventory.md).

[Dispatch](../include/RE/Bethesda/BSTEvent.h) calls sinks synchronously under the source lock.
Return `kContinue` to let other sinks receive the event. `kStop` ends dispatch to later sinks.
Keep the callback short. For deferred work, copy the values you need and queue a task through
`F4SE::GetTaskInterface()->AddTask(...)` when the interface is available. Event references expire after dispatch.
