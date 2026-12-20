#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMemoryAllocator.h"
#include "RE/Havok/hkMemoryRouter.h"
#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStopwatch.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkClass;
	class hkSocket;
	class hkVisualDebuggerClient;
	class hkVisualDebuggerTrackedObject;
	class hkVtableClassRegistry;

	/**
	 * The server of Havok's visual debugger. The game never makes one, and it has none of the physics' viewers, so a client
	 * gets no more than the general processes.
	 */
	class __declspec(novtable) hkVisualDebugger :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkVisualDebugger };
		static constexpr auto VTABLE{ VTABLE::hkVisualDebugger };

		using TrackCallback = void (*)(void*, const hkClass*, hkBool, std::uint64_t, void*);

		static constexpr std::int32_t kDefaultPort = 25001;

		/**
		 * Makes one from Havok's heap, with the calling thread's hkMemoryRouter. Give it back with RemoveReference. The
		 * contexts stay the caller's and must outlive it; the registry is counted.
		 */
		[[nodiscard]] static hkVisualDebugger* Create(const hkArray<hkProcessContext*>& a_contexts, const hkVtableClassRegistry* a_classRegistry = nullptr)
		{
			using func_t = hkVisualDebugger* (*)(void*, const hkArray<hkProcessContext*>&, const hkVtableClassRegistry*);
			static REL::Relocation<func_t> func{ REL::VariantID(1503084, 2263295, 0x1A47750) };  // VR: tested
			void*                          memory = hkMemoryRouter::GetInstance().heap->BlockAlloc(sizeof(hkVisualDebugger));
			return memory ? func(memory, a_contexts, a_classRegistry) : nullptr;
		}

		// add
		virtual void Step(float a_frameTimeInMs = 0.0f);  // 04 - takes new clients in and sends them the frame
		virtual void PollForNewClients();                 // 05

		void AddContext(hkProcessContext* a_context)
		{
			using func_t = decltype(&hkVisualDebugger::AddContext);
			static REL::Relocation<func_t> func{ REL::VariantID(136058, 2263313, 0x1A490D0) };  // VR: tested
			func(this, a_context);
		}

		/**
		 * Adds to the names of the processes that a client starts with.
		 */
		void AddDefaultProcess(const char* a_name)
		{
			using func_t = decltype(&hkVisualDebugger::AddDefaultProcess);
			static REL::Relocation<func_t> func{ REL::VariantID(926323, 2263302, 0x1A48280) };  // VR: tested
			func(this, a_name);
		}

		/**
		 * Opens the port for clients. server stays nullptr when that fails.
		 */
		void Serve(std::int32_t a_port = kDefaultPort)
		{
			using func_t = decltype(&hkVisualDebugger::Serve);
			static REL::Relocation<func_t> func{ REL::VariantID(1036317, 2263296, 0x1A47980) };  // VR: checked
			func(this, a_port);
		}

		/**
		 * Drops the clients and closes the port.
		 */
		void Shutdown()
		{
			using func_t = decltype(&hkVisualDebugger::Shutdown);
			static REL::Relocation<func_t> func{ REL::RelocationID(156043, 2263300) };  // VR: tested
			func(this);
		}

		// members
		hkSocket*                              server;                     // 10 - nullptr until Serve
		bool                                   suppressPollForNewClients;  // 18
		hkArray<hkVisualDebuggerClient>        clients;                    // 20
		hkArray<hkProcessContext*>             contexts;                   // 30
		hkArray<hkVisualDebuggerTrackedObject> trackedObjects;             // 40
		hkArray<TrackCallback>                 trackCallbacks;             // 50
		hkArray<void*>                         trackCallbackHandles;       // 60
		const hkVtableClassRegistry*           classRegistry;              // 70 - counted
		hkArray<hkStringPtr>                   defaultProcesses;           // 78
		hkArray<hkStringPtr>                   requiredProcesses;          // 88
		hkBool                                 timingFrame;                // 98
		hkStopwatch                            frameTimer;                 // A0
		hkBool                                 overrideFrameTimeIfZero;    // D0
	};
	static_assert(sizeof(hkVisualDebugger) == 0xD8);
}
