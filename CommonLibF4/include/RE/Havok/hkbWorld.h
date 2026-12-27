#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkbAttachmentManager;
	class hkbCharacter;
	class hkbPhysicsInterface;
	class hkbSceneModifier;
	class hkCriticalSection;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbWorld :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbWorld };
		static constexpr auto VTABLE{ VTABLE::hkbWorld };

		/**
		 * Gives numbers to names, so that characters and behaviors that name the same thing find each other.
		 */
		struct SymbolLinker
		{
		public:
			// members
			hkArray<hkStringPtr>      names;  // 00 - by number
			hkStringMap<std::int32_t> ids;    // 10 - by name
		};
		static_assert(sizeof(SymbolLinker) == 0x28);

		// add
		virtual void Step();  // 04 - PDB: hkbWorld::step(float,hkJobQueue*,hkThreadPool*)

		// members
		hkArray<hkbSceneModifier*> sceneModifiers;             // 010 - counted: the constructor adds the engine's
		hkArray<hkbCharacter*>     characters;                 // 020 - counted
		hkArray<void*>             listeners;                  // 030 - told of steps, links and events
		SymbolLinker               eventLinker;                // 040
		SymbolLinker               variableLinker;             // 068
		SymbolLinker               attributeLinker;            // 90
		SymbolLinker               characterPropertyLinker;    // B8
		hkVector4f                 up;                         // 0E0
		hkbAttachmentManager*      attachmentManager;          // 0F0
		hkbPhysicsInterface*       physicsInterface;           // 0F8 - counted
		void*                      workingData;                // 100 - of the running step: the characters that take part, with their contexts and outputs
		hkCriticalSection*         criticalSection;            // 108 - nullptr when the world isn't for several threads
		void*                      sharedEvents;               // 110 - events for all characters: an array with a critical section
		bool                       isMultithreaded;            // 118
		std::uint8_t               jobStage;                   // 119 - which jobs GetMoreJobsMultithreaded hands out next
		bool                       isMultithreading;           // 11A - while several threads work on a step
		std::uint32_t              scriptDebuggerPort;         // 11C
		void*                      unloadedAnimationListener;  // 120 - counted
		float                      baseTimestep;               // 128 - the step the gains of the data are made for
		float                      timestep;                   // 12C - of the running step, -1 before the first
		std::uint8_t               simulationState;            // 130
		std::uint8_t               accumulateMotionState;      // 131
		std::uint8_t               pad132[0xE];                // 132
	};
	static_assert(sizeof(hkbWorld) == 0x140);
}
