#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/Bethesda/UserEvents.h"

namespace RE
{
	class InputEnableLayerDestroyedEvent;
	class OtherEventEnabledEvent;
	class UserEventEnabledEvent;

	namespace OtherInputEvents
	{
		enum class OTHER_EVENT_FLAG
		{
			kAll = static_cast<std::underlying_type_t<OTHER_EVENT_FLAG>>(-1),

			kJournalTabs = 1 << 0,
			kActivation = 1 << 1,
			kFastTravel = 1 << 2,
			kPOVChange = 1 << 3,
			kVATS = 1 << 4,
			kFavorites = 1 << 5,
			kPipboyLight = 1 << 6,
			kZKey = 1 << 7,
			kRunning = 1 << 8,
			kCursor = 1 << 9,
			kSprinting = 1 << 10,
		};

		inline OTHER_EVENT_FLAG operator|(OTHER_EVENT_FLAG lhs, OTHER_EVENT_FLAG rhs)
		{
			using U = std::underlying_type_t<OTHER_EVENT_FLAG>;
			return static_cast<OTHER_EVENT_FLAG>(static_cast<U>(lhs) | static_cast<U>(rhs));
		}

		inline OTHER_EVENT_FLAG operator&(OTHER_EVENT_FLAG lhs, OTHER_EVENT_FLAG rhs)
		{
			using U = std::underlying_type_t<OTHER_EVENT_FLAG>;
			return static_cast<OTHER_EVENT_FLAG>(static_cast<U>(lhs) & static_cast<U>(rhs));
		}

		inline OTHER_EVENT_FLAG operator~(OTHER_EVENT_FLAG value)
		{
			return static_cast<OTHER_EVENT_FLAG>(~static_cast<std::underlying_type_t<OTHER_EVENT_FLAG>>(value));
		}
	}

	using OEFlag = OtherInputEvents::OTHER_EVENT_FLAG;

	class BSInputEnableLayer
	{
	public:
		F4_HEAP_REDEFINE_NEW(BSInputEnableLayer);

		constexpr BSInputEnableLayer() noexcept {}  // NOLINT(modernize-use-equals-default)

		[[nodiscard]] std::uint32_t DecRef() const
		{
			using func_t = decltype(&BSInputEnableLayer::DecRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(659989, 2268272) };
			return func(this);
		}

		std::uint32_t IncRef() const
		{
			stl::atomic_ref myRefCount{ refCount };
			return ++myRefCount;
		}

		// members
		std::uint32_t         layerID;   // 00
		mutable std::uint32_t refCount;  // 04
	};
	static_assert(sizeof(BSInputEnableLayer) == 0x08);

	class BSInputEnableManager :
		public BSTSingletonSDM<BSInputEnableManager>,          // 000
		public BSTEventSource<UserEventEnabledEvent>,          // 008
		public BSTEventSource<OtherEventEnabledEvent>,         // 060
		public BSTEventSource<InputEnableLayerDestroyedEvent>  // 0B8
	{
	public:
		class IDebugNameFunctor;
		struct EnableLayer
		{
		public:
			// members
			REX::EnumSet<UEFlag, std::uint32_t> inputUserEvents;   // 00
			REX::EnumSet<OEFlag, std::uint32_t> otherInputEvents;  // 04
		};
		static_assert(sizeof(EnableLayer) == 0x08);

		[[nodiscard]] static BSInputEnableManager* GetSingleton()
		{
			static REL::Relocation<BSInputEnableManager**> singleton{ REL::RelocationID(781703, 2689007, 781703, 4796297) };
			return *singleton;
		}

		bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer>& a_layer, const char* a_debugName)
		{
			using func_t = decltype(&BSInputEnableManager::AllocateNewLayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(537494, 2268244) };
			return func(this, a_layer, a_debugName);
		}

		/**
		 * AllocateNewLayer's body: releases what a_layer holds, then gives it a new layer (under layerLock), its debug
		 * name from a_debugName. False when no layer was free.
		 */
		bool AllocateNewLayerImpl(BSTSmartPointer<BSInputEnableLayer>& a_layer, IDebugNameFunctor& a_debugName)
		{
			using func_t = decltype(&BSInputEnableManager::AllocateNewLayerImpl);
			static REL::Relocation<func_t> func{ REL::RelocationID(1046474, 2268268) };  // VR: tested
			return func(this, a_layer, a_debugName);
		}

		void ClearForcedState()
		{
			BSAutoLock locker(cacheLock);
			forceEnableInputUserEventsFlags.reset();
			forceOtherInputEventsFlags.reset();
		}

		void EnableUserEvent(std::uint32_t a_layerID, UEFlag a_userEventFlags, bool a_enable, UserEvents::SENDER_ID a_senderID)
		{
			using func_t = decltype(&BSInputEnableManager::EnableUserEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1432984, 2268263) };
			return func(this, a_layerID, a_userEventFlags, a_enable, a_senderID);
		}

		// TODO: this doesn't seem to work in VR
		void EnableOtherEvent(std::uint32_t a_layerID, OEFlag a_otherEventFlags, bool a_enable, UserEvents::SENDER_ID a_senderID)
		{
			using func_t = decltype(&BSInputEnableManager::EnableOtherEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1419268, 2268265) };
			return func(this, a_layerID, a_otherEventFlags, a_enable, a_senderID);
		}

		/**
		 * Whether every one of a_otherEventFlags is enabled: forced on, or enabled in the cached flags of all layers.
		 * Takes cacheLock.
		 */
		[[nodiscard]] bool OtherEventEnabled(OEFlag a_otherEventFlags)
		{
			using func_t = decltype(&BSInputEnableManager::OtherEventEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1027893, 2268249) };  // VR: tested
			return func(this, a_otherEventFlags);
		}

		/**
		 * Whether every one of a_userEventFlags is enabled: one of them forced on (forceEnableInputUserEventsFlags), or
		 * all of them in cachedInputUserEventsFlags. Takes cacheLock.
		 */
		[[nodiscard]] bool UserEventEnabled(UEFlag a_userEventFlags)
		{
			using func_t = decltype(&BSInputEnableManager::UserEventEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(243830, 2268248) };  // VR: tested
			return func(this, a_userEventFlags);
		}

		/**
		 * Sets or clears a_userEventFlags' bits in forceEnableInputUserEventsFlags (0x120), the forced user events.
		 */
		void ForceUserEventEnabled(UEFlag a_userEventFlags, bool a_enable)
		{
			BSAutoLock locker(cacheLock);
			if (a_enable) {
				forceEnableInputUserEventsFlags.set(a_userEventFlags);
			} else {
				forceEnableInputUserEventsFlags.reset(a_userEventFlags);
			}
		}

		/**
		 * Sets or clears a_otherEventFlags' bits in forceOtherInputEventsFlags (0x124), which OtherEventEnabled reads as
		 * enabled whatever the cached flags say; the engine's own ForceOtherEventEnabled does the same.
		 */
		void ForceOtherEventEnabled(OEFlag a_otherEventFlags, bool a_enable)
		{
			BSAutoLock locker(cacheLock);
			if (a_enable) {
				forceOtherInputEventsFlags.set(a_otherEventFlags);
			} else {
				forceOtherInputEventsFlags.reset(a_otherEventFlags);
			}
		}

		/**
		 * Sets or clears a_otherEventFlags' bits in forceEnableInputUserEventsFlags (0x120), the forced user events, on every
		 * runtime. VR keeps flat's offsets here: its own ForceOtherEventEnabled (VR 0x1BACF20) writes 0x124, which
		 * OtherEventEnabled reads, as ForceOtherEventEnabled does. Deprecated: it forces user events, not other events.
		 */
		[[deprecated("Use ForceOtherEventEnabled: VR keeps flat's layout here, and this forces user events (0x120), not other events (0x124)")]] void ForceOtherEventEnabledVR(OEFlag a_otherEventFlags, bool a_enable)
		{
			BSAutoLock locker(cacheLock);
			if (a_enable) {
				forceEnableInputUserEventsFlags.set(static_cast<UEFlag>(a_otherEventFlags));
			} else {
				forceEnableInputUserEventsFlags.reset(static_cast<UEFlag>(a_otherEventFlags));
			}
		}

		// members
		BSSpinLock                                    cacheLock;                        // 110
		REX::EnumSet<UEFlag, std::uint32_t>           cachedInputUserEventsFlags;       // 118
		REX::EnumSet<OEFlag, std::uint32_t>           cachedOtherInputEventsFlags;      // 11C
		REX::EnumSet<UEFlag, std::uint32_t>           forceEnableInputUserEventsFlags;  // 120
		REX::EnumSet<OEFlag, std::uint32_t>           forceOtherInputEventsFlags;       // 124
		BSSpinLock                                    layerLock;                        // 128
		BSTArray<BSInputEnableManager::EnableLayer>   layers;                           // 130
		BSTArray<BSTSmartPointer<BSInputEnableLayer>> layerWrappers;                    // 148
		BSTArray<BSFixedString>                       debugNames;                       // 160
		bool                                          isCurrentlyInSaveLoad;            // 178
	};
	static_assert(offsetof(BSInputEnableManager, cacheLock) == 0x110);
	static_assert(offsetof(BSInputEnableManager, forceOtherInputEventsFlags) == 0x124);
	static_assert(offsetof(BSInputEnableManager, layerLock) == 0x128);
	static_assert(sizeof(BSInputEnableManager) == 0x180);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSInputEnableManager::IDebugNameFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSInputEnableManager__IDebugNameFunctor };
		static constexpr auto VTABLE{ VTABLE::BSInputEnableManager__IDebugNameFunctor };

		// add
		virtual void Unk_00();  // 00
	};
	static_assert(sizeof(BSInputEnableManager::IDebugNameFunctor) == 0x8);

	/**
	 * The enabled actions outside the user events changed. BSInputEnableManager sends it.
	 */
	class OtherEventEnabledEvent
	{
	public:
		// members
		REX::EnumSet<OtherInputEvents::OTHER_EVENT_FLAG, std::int32_t> newOtherEventFlag;  // 0
		REX::EnumSet<OtherInputEvents::OTHER_EVENT_FLAG, std::int32_t> oldOtherEventFlag;  // 4
		REX::EnumSet<UserEvents::SENDER_ID, std::int32_t>              senderID;           // 8
	};
	static_assert(sizeof(OtherEventEnabledEvent) == 0xC);

	/**
	 * An input enable layer lost its last reference and was freed. BSInputEnableManager sends it.
	 */
	class InputEnableLayerDestroyedEvent
	{
	public:
		// members
		std::uint32_t layerID;  // 0
	};
	static_assert(sizeof(InputEnableLayerDestroyedEvent) == 0x4);
}
