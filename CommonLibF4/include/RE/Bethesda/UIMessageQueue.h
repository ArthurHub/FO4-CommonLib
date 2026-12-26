#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/UIMessage.h"

namespace RE
{
	class TESBoundObject;

	class UIMessageQueue :
		public BSTSingletonSDM<UIMessageQueue>  // 000
	{
	public:
		[[nodiscard]] static UIMessageQueue* GetSingleton()
		{
			static REL::Relocation<UIMessageQueue**> singleton{ REL::RelocationID(82123, 2689091, 82123, 4796377) };  // VR: tested
			return *singleton;
		}

		void AddMessage(const BSFixedString& a_menu, UI_MESSAGE_TYPE a_type)
		{
			using func_t = void (UIMessageQueue::*)(const BSFixedString&, UI_MESSAGE_TYPE);
			static REL::Relocation<func_t> func{ REL::RelocationID(1182019, 2284929) };  // VR: tested
			return func(this, a_menu, a_type);
		}

		/**
		 * Queues a message that carries its own data: the queue sets the data's menu and type and takes it over, leaving
		 * a_data empty. The data must come from the game's heap. The game's AddMessage<FaderData>, whose code doesn't
		 * depend on the data's type.
		 */
		void AddMessage(const BSFixedString& a_menu, UI_MESSAGE_TYPE a_type, msvc::unique_ptr<IUIMessageData>& a_data)
		{
			using func_t = void (UIMessageQueue::*)(const BSFixedString&, UI_MESSAGE_TYPE, msvc::unique_ptr<IUIMessageData>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(958593, 2249666) };  // VR: tested
			return func(this, a_menu, a_type, a_data);
		}

		/**
		 * Whether a message of a_type for a_menu waits in the queue.
		 */
		[[nodiscard]] bool HasMessage(const BSFixedString& a_menu, UI_MESSAGE_TYPE a_type)
		{
			using func_t = decltype(&UIMessageQueue::HasMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(290538, 2284930) };  // VR: tested
			return func(this, a_menu, a_type);
		}

		// members
		BSTSmallArray<msvc::unique_ptr<UIMessage>, 64> messages;        // 008
		BSSpinLock                                     uiMessagesLock;  // 218
	};
	static_assert(sizeof(UIMessageQueue) == 0x220);

	namespace SendUIMessage
	{
		/**
		 * Tells the open item menus that the inventory of a_ref changed, in a_object or with null in all of it. The engine's own
		 * changes of an inventory send it; nothing while no such menu is open.
		 */
		inline void SendInventoryUpdateMessage(const ObjectRefHandle& a_ref, TESBoundObject* a_object)
		{
			using func_t = decltype(&SendInventoryUpdateMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(34903, 2249654) };  // VR: checked
			return func(a_ref, a_object);
		}
	}
}
