#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/IOTask.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiNode;
	class TESObjectREFR;

	/**
	 * What loads the models of references: it makes their loading tasks for the IO manager and clones the results. Its
	 * fields are not mapped.
	 */
	class ModelLoader
	{
	public:
		[[nodiscard]] static ModelLoader* GetSingleton()
		{
			static REL::Relocation<ModelLoader**> singleton{ REL::RelocationID(1349853, 2688870, 1349853, 4796161) };  // VR: tested
			return *singleton;
		}

		/**
		 * Queues the load of a_ref's 3D at a_priority, as a cell's attach does. a_ref keeps its 3D when it has one:
		 * TESObjectREFR::Set3D(nullptr) first to load it again.
		 */
		void QueueReference(TESObjectREFR* a_ref, IO_TASK_PRIORITY a_priority, bool a_allowReferenceQueuing)
		{
			using func_t = decltype(&ModelLoader::QueueReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(83541, 2191867) };  // VR: tested
			return func(this, a_ref, a_priority, a_allowReferenceQueuing);
		}

		/**
		 * Queues the build of an NPC reference's head, a child of a_parent when given, and returns its task in a_task.
		 */
		void QueueHead(const ObjectRefHandle& a_ref, NiPointer<QueuedHead>& a_task, IO_TASK_PRIORITY a_priority, QueuedFile* a_parent)
		{
			using func_t = decltype(&ModelLoader::QueueHead);
			static REL::Relocation<func_t> func{ REL::RelocationID(283657, 2191866) };  // VR: tested
			return func(this, a_ref, a_task, a_priority, a_parent);
		}

		/**
		 * Loads the models of the addon nodes (BSValueNode) under a_node into the model cache, at once. It attaches none.
		 */
		void LoadAddons(NiNode* a_node)
		{
			using func_t = decltype(&ModelLoader::LoadAddons);
			static REL::Relocation<func_t> func{ REL::RelocationID(392281, 2191890) };  // VR: checked
			return func(this, a_node);
		}

		// members
		std::uint64_t   unk00;                // 00
		std::uint64_t   queuedReferences[6];  // 08 - a hash map: the task of each reference whose 3D is being loaded
		std::uint64_t   delayedQueue[6];      // 38 - a hash map
		BSReadWriteLock referencesLock;       // 68
	};
}
