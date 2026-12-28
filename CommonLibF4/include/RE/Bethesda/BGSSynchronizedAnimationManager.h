#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class BGSActionData;

	class BGSSynchronizedAnimationInstance;

	struct AnimationDataSetupEvent;
	struct AnimationDataCleanupEvent;

	class __declspec(novtable) BGSSynchronizedAnimationManager :
		public BSTEventSink<AnimationDataSetupEvent>,            // 00
		public BSTEventSink<AnimationDataCleanupEvent>,          // 08
		public BSTSingletonSDM<BGSSynchronizedAnimationManager>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSynchronizedAnimationManager };
		static constexpr auto VTABLE{ VTABLE::BGSSynchronizedAnimationManager };

		virtual ~BGSSynchronizedAnimationManager();  // 00

		// override
		virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent&, BSTEventSource<AnimationDataSetupEvent>*) override;      // 01
		virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent&, BSTEventSource<AnimationDataCleanupEvent>*) override;  // 02

		[[nodiscard]] static BGSSynchronizedAnimationManager* GetSingleton()
		{
			static REL::Relocation<BGSSynchronizedAnimationManager**> singleton{ REL::RelocationID(1346879, 2690996, 1346879, 4798289) };
			return *singleton;
		}

		[[nodiscard]] bool IsReferenceInSynchronizedScene(const ObjectRefHandle& a_ref)
		{
			using func_t = decltype(&BGSSynchronizedAnimationManager::IsReferenceInSynchronizedScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(915329, 2214437) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * Ends every paired animation the reference has a part in.
		 */
		void RemoveScenesContainingReference(const ObjectRefHandle& a_ref)
		{
			using func_t = decltype(&BGSSynchronizedAnimationManager::RemoveScenesContainingReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(435062, 2214441) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Whether an action's idle is a paired animation that may start now; a_handled says whether the manager took
		 * the action.
		 */
		[[nodiscard]] bool EvaluateAction(BGSActionData& a_action, bool& a_handled)
		{
			using func_t = decltype(&BGSSynchronizedAnimationManager::EvaluateAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(666374, 2214431) };  // VR: checked
			return func(this, a_action, a_handled);
		}

		/**
		 * Starts the paired animation EvaluateAction has prepared, or drops it.
		 */
		void PostEvaluateAction(BGSActionData& a_action, bool a_success)
		{
			using func_t = decltype(&BGSSynchronizedAnimationManager::PostEvaluateAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(92904, 2214432) };  // VR: checked
			return func(this, a_action, a_success);
		}

		/**
		 * Whether the two references play in the same paired animation.
		 */
		[[nodiscard]] bool AreReferencesInSameScene(const ObjectRefHandle& a_first, const ObjectRefHandle& a_second)
		{
			using func_t = decltype(&BGSSynchronizedAnimationManager::AreReferencesInSameScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(1499752, 2214440) };  // VR: checked
			return func(this, a_first, a_second);
		}

		/**
		 * Everyone in the paired animation a_ref plays in. False without one.
		 */
		[[nodiscard]] bool FindSceneCharacters(const ObjectRefHandle& a_ref, BSScrapArray<ObjectRefHandle>& a_characters)
		{
			using func_t = decltype(&BGSSynchronizedAnimationManager::FindSceneCharacters);
			static REL::Relocation<func_t> func{ REL::RelocationID(410688, 2214435) };  // VR: checked
			return func(this, a_ref, a_characters);
		}

		// members
		BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance>> currentSynchAnims;  // 18
		BSReadWriteLock                                             synchAnimsLock;     // 30
		std::int32_t                                                atomicSyncLock;     // 38
		BSSpinLock                                                  internalsLock;      // 3C
	};
	static_assert(sizeof(BGSSynchronizedAnimationManager) == 0x48);
}
