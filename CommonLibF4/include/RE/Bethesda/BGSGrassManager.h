#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class TESObjectCELL;
	struct CreateGrassParams;
	class GrassParam;
	class BSInstanceTriShape;

	/**
	 * The engine's grass: one object, made at start-up. Only the fields up to 81 are known, so the class can't be made or
	 * copied here, and has no size check.
	 */
	class BGSGrassManager
	{
	public:
		BGSGrassManager() = delete;
		BGSGrassManager(const BGSGrassManager&) = delete;
		BGSGrassManager& operator=(const BGSGrassManager&) = delete;

		/**
		 * Null until the start-up makes it.
		 */
		[[nodiscard]] static BGSGrassManager* GetSingleton()
		{
			static REL::Relocation<BGSGrassManager**> singleton{ REL::RelocationID(347939, 2689083, 347939, 4796369) };  // VR: tested
			return *singleton;
		}

		/**
		 * Sets enabled. true counts only while bDrawShaderGrass:Grass is on and fGrassStartFadeDistance:Grass is at least 0.5
		 * above fGrassMinStartFadeDistance:Grass, else it is false too. The console's ToggleGrass also hides grassNode, and
		 * loads or removes the cells' grass.
		 */
		void SetEnabled(bool a_enabled)
		{
			using func_t = decltype(&BGSGrassManager::SetEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(331518, 2193861) };  // VR: tested
			return func(this, a_enabled);
		}

		/**
		 * Makes the grass of an exterior cell from its landscape's textures. It stops when *a_cancel turns true.
		 */
		void AddCellGrass(TESObjectCELL& a_cell, bool* a_cancel)
		{
			using func_t = decltype(&BGSGrassManager::AddCellGrass);
			static REL::Relocation<func_t> func{ REL::RelocationID(171173, 2193854) };  // VR: checked
			return func(this, a_cell, a_cancel);
		}

		/**
		 * Adds one kind of grass to a cell's merged grass shapes, and returns how many instances.
		 */
		[[nodiscard]] std::uint32_t CreateGrass(CreateGrassParams& a_params)
		{
			using func_t = decltype(&BGSGrassManager::CreateGrass);
			static REL::Relocation<func_t> func{ REL::RelocationID(583964, 2193864) };  // VR: checked
			return func(this, a_params);
		}

		/**
		 * The shape a kind of grass is drawn with in a block of cells, which is made when it isn't there; a_key is its
		 * key in the manager's table.
		 */
		[[nodiscard]] BSInstanceTriShape* LoadGrassType(GrassParam* a_param, std::int32_t a_x, std::int32_t a_y, std::uint64_t& a_key, BSFixedString& a_name)
		{
			using func_t = decltype(&BGSGrassManager::LoadGrassType);
			static REL::Relocation<func_t> func{ REL::RelocationID(273529, 2193866) };  // VR: checked
			return func(this, a_param, a_x, a_y, a_key, a_name);
		}

		/**
		 * Removes an exterior cell's grass.
		 */
		void RemoveCellGrass(TESObjectCELL& a_cell)
		{
			using func_t = decltype(&BGSGrassManager::RemoveCellGrass);
			static REL::Relocation<func_t> func{ REL::RelocationID(334567, 2193857) };  // VR: checked
			return func(this, a_cell);
		}

		// members (the same on every runtime)
		bool                          unk00;                       // 00
		bool                          savingData;                  // 01
		std::uint8_t                  unk02[0x6];                  // 02
		std::uint8_t                  grassTypes[0x30];            // 08 - a hash map: the shape for each kind of grass and block of cells
		BSNonReentrantSpinLock        grassTypesLock;              // 38
		BSNonReentrantSpinLock        attachQueueLock;             // 3C
		BSTArray<BSInstanceTriShape*> attachQueue;                 // 40 - counted: the shapes to attach to grassNode
		float                         grassRadius;                 // 58 - from the settings of its fade distance and range
		NiPointer<NiNode>             grassNode;                   // 60 - the node ToggleGrass hides (its culled flag says whether grass is shown)
		std::int32_t                  grassEvaluationSize;         // 68
		std::int32_t                  grassEvaluationSizeSquared;  // 6C
		std::uint32_t                 grassEvaluationRadius;       // 70 - 128 times the size
		std::uint16_t*                instanceData;                // 78
		bool                          enabled;                     // 80 - see SetEnabled
	};
	static_assert(offsetof(BGSGrassManager, grassNode) == 0x60);
	static_assert(offsetof(BGSGrassManager, enabled) == 0x80);
}
