#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class BGSRegisteredStoryEvent;

	class BGSStoryEvent
	{
	public:
		// members
		std::uint32_t id;              // 00
		std::uint32_t index;           // 04
		std::uint64_t memberArray[6];  // 08
	};
	static_assert(sizeof(BGSStoryEvent) == 0x38);

	class BGSStoryEventManager :
		public BSTSingletonImplicit<BGSStoryEventManager>
	{
	public:
		[[nodiscard]] static BGSStoryEventManager* GetSingleton()
		{
			static REL::Relocation<BGSStoryEventManager**> singleton{ REL::RelocationID(1160067, 2693504, 1160067, 4800796) };
			return *singleton;
		}

		std::uint32_t AddEvent(std::uint32_t a_index, const void* a_event)
		{
			using func_t = std::uint32_t (BGSStoryEventManager::*)(std::uint32_t, const void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(312533, 2214088) };
			return func(this, a_index, a_event);
		}

		template <class T>
		std::uint32_t AddEvent(const T& a_event)
		{
			return AddEvent(T::EVENT_INDEX(), &a_event);
		}

		// members
		BSTArray<BGSRegisteredStoryEvent>        registeredEventArray;  // 00
		BSTHashMap<std::uint32_t, std::uint32_t> registeredEventIDMap;  // 18
		BSTArray<BGSStoryEvent>                  eventArray;            // 48
		BSSpinLock                               eventArrayLock;        // 60
	};
	static_assert(sizeof(BGSStoryEventManager) == 0x68);

	struct BGSCraftItemEvent
	{
	public:
		BGSCraftItemEvent(TESObjectREFR* a_workbench, BGSLocation* a_location, TESForm* a_baseObject) :
			location(a_location), createdItemBase(a_baseObject)
		{
			if (a_workbench) {
				workbench = a_workbench->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1382765, 2663409) };
			return *eventIdx;
		}

		// members
		ObjectRefHandle workbench;        // 00
		BGSLocation*    location;         // 08
		TESForm*        createdItemBase;  // 10
	};
	static_assert(sizeof(BGSCraftItemEvent) == 0x18);

	struct BGSHackTerminal
	{
	public:
		BGSHackTerminal(TESObjectREFR* a_terminal, std::uint32_t a_success) :
			success(a_success)
		{
			if (a_terminal) {
				terminal = a_terminal->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1186942, 2663434) };
			return *eventIdx;
		}

		// members
		ObjectRefHandle terminal;  // 00
		std::uint32_t   success;   // 04
	};
	static_assert(sizeof(BGSHackTerminal) == 0x08);

	/**
	 * The story event of a pickpocket attempt: the victim and whether it succeeded.
	 */
	struct BGSPickPocketEvent
	{
	public:
		BGSPickPocketEvent(TESObjectREFR* a_target, std::uint32_t a_success) :
			success(a_success)
		{
			if (a_target) {
				target = a_target->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(505459, 2663435) };  // VR: tested
			return *eventIdx;
		}

		// members
		ObjectRefHandle target;   // 00
		std::uint32_t   success;  // 04
	};
	static_assert(sizeof(BGSPickPocketEvent) == 0x08);

	struct BGSPickLockEvent
	{
	public:
		BGSPickLockEvent(TESObjectREFR* a_actor, TESObjectREFR* a_lockRef, bool a_isCrime)
		{
			ctor(a_actor, a_lockRef, a_isCrime);
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(701969, 2663410) };
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;       // 00
		ObjectRefHandle lockObject;  // 04
		std::uint32_t   isCrime;     // 08

	private:
		BGSPickLockEvent* ctor(TESObjectREFR* a_actor, TESObjectREFR* a_lockRef, bool a_isCrime)
		{
			using func_t = decltype(&BGSPickLockEvent::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(193329, 2214021) };
			return func(this, a_actor, a_lockRef, a_isCrime);
		}
	};
	static_assert(sizeof(BGSPickLockEvent) == 0x0C);
}
