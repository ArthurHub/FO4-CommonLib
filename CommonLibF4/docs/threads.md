# Threads

The game thread is the one that runs the main loop, updates the world and starts the drawing of each frame. Change forms,
references, inventories and the scene graph on it. Many callbacks come on other threads.

| Your code | Runs on |
| --- | --- |
| `F4SEPlugin_Load` | The main thread, before the game starts |
| A message listener, for `kGameLoaded` | The game thread |
| A message listener, for a save or a load | The thread that saves or loads. Do not rely on it being the game thread |
| [A frame hook](hooks.md#a-complete-hook-run-work-on-the-game-thread) | The game thread, once a frame |
| [An event sink](events.md) | The thread that raises the event. `TESHitEvent` comes on a worker, and events of the menus can come on another thread than the frame's |
| `F4SE::TaskInterface::AddTask`, `AddUITask` | Any of the game's worker threads. Measured on VR 1.2.72, and `AddTask` on 1.11.240 too |
| Havok's contact events, modifiers and step listeners | Often a physics thread, inside the step. See [Havok](havok.md#what-goes-wrong) |
| A hook in a render function | On VR a second thread draws most of the world. On flat the game thread draws |
| `std::thread` and file watchers | A thread the game does not know |

## Handing work over

`AddTask` is often described as running on the main thread. It does not: F4SE runs the tasks from a function that the game's
workers call too. A task that touches the scene graph or the renderer there can hang or crash the game, and only now and then.

Use [a queue that your own frame hook empties](hooks.md#a-complete-hook-run-work-on-the-game-thread), or
`game::runOnGameThread` of [FO4-CommonFramework](https://github.com/ArthurHub/FO4-CommonFramework). Hand over plain values:

- a form ID, or a pointer to a record that comes from a plugin file
- an [`ObjectRefHandle`](../include/RE/Bethesda/BSPointerHandle.h) for a reference. Resolve it in the task and check for null
- no reference to an event, and no raw pointer to a reference or a 3D object

## Reading from another thread

- Inventories, physics worlds and some other parts have a lock. Take it for reading, as `BSAutoReadLock` on
  [`BGSInventoryList::rwLock`](actors-and-inventory.md#inspect-equipped-stacks) or
  [`hknpBSWorld::ReadLock`](havok.md#what-goes-wrong).
- Do not walk the form lists of `TESDataHandler` on a worker. The game adds to some of them as it runs. Copy the list
  on the game thread first.
- Havok's memory needs a thread that has a `hkMemoryRouter`. A thread of your own has none.
- A thread started in `F4SEPlugin_Load` begins only when the loader is done. Waiting for it there is a deadlock.
