#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Havok/hknpCollisionFilter.h"

namespace RE
{
	enum class COL_LAYER : std::uint32_t;

	/**
	 * The game's collision layers: which COL_LAYER collides with which. One static instance, made at the start;
	 * each world's collision filter (hknpWorld::GetCollisionFilter) is this instance.
	 */
	class __declspec(novtable) bhkCollisionFilter :
		public hknpCollisionFilter  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCollisionFilter };
		static constexpr auto VTABLE{ VTABLE::bhkCollisionFilter };

		[[nodiscard]] static bhkCollisionFilter* GetSingleton()
		{
			static REL::Relocation<bhkCollisionFilter**> singleton{ REL::RelocationID(469495, 2690149, 469495, 4797438) };  // VR: checked
			return *singleton;
		}

		/**
		 * The engine's constructor, in place at this (sizeof(bhkCollisionFilter) bytes; the class is abstract): the layer
		 * table the game starts with, names 0..46 and the 29 biped part names from its tables. The game's one instance differs
		 * after the data load, whose BGSCollisionLayer forms rewrite its layers. It also points GetSingleton() at this: a
		 * caller points it back.
		 */
		bhkCollisionFilter* ctor()
		{
			using func_t = decltype(&bhkCollisionFilter::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(427367, 2278060) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets whether two layers collide, both ways. All worlds share the filter; a pair that already touches keeps its state
		 * until its collision caches are rebuilt (hknpWorld::RebuildBodyCollisionCaches).
		 */
		void SetLayerCollision(COL_LAYER a_layerA, COL_LAYER a_layerB, bool a_collide)
		{
			using func_t = decltype(&bhkCollisionFilter::SetLayerCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(717051, 2278070) };  // VR: tested
			return func(this, a_layerA, a_layerB, a_collide);
		}

		/**
		 * Sets all the layers that a_layer collides with, a bit each, and the other way for the layers up to 46.
		 */
		void SetMultiLayerCollision(COL_LAYER a_layer, std::uint64_t a_layers)
		{
			using func_t = decltype(&bhkCollisionFilter::SetMultiLayerCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(1062079, 2278071) };  // VR: tested
			return func(this, a_layer, a_layers);
		}

		/**
		 * The layer of this name, by layerNames. False when there is none.
		 */
		bool FindLayerByName(const BSFixedString& a_name, COL_LAYER& a_layer) const
		{
			using func_t = decltype(&bhkCollisionFilter::FindLayerByName);
			static REL::Relocation<func_t> func{ REL::RelocationID(652490, 2278062) };  // VR: tested
			return func(this, a_name, a_layer);
		}

		// members
		// The filter's rules for two filter infos, first match: bit 14 on either, no; system group (bits 16 to 31) 0 on
		// either, yes whatever the layers; then the layers must collide. In one group the layers 8, 32 and 33 also look at
		// the parts (bits 8 to 12).
		std::uint32_t unk018;                  // 018
		std::uint32_t nextSystemGroup;         // 01C - the last one given to an object that came to a world without its own: 10 to 65535, then 10 again
		std::uint32_t partCollidesWith[32];    // 020 - by body part: the parts it collides with in its own ragdoll, a bit each
		std::uint32_t keepsNoSystemGroup[64];  // 0A0 - by COL_LAYER, not 0 for trees, water and terrain: bhkWorld::AddObject gives such an object no system group
		std::uint64_t layerCollidesWith[64];   // 1A0 - by COL_LAYER, a bit for each layer
		std::uint64_t layersWithFlag1;         // 3A0 - the layers whose BGSCollisionLayer has flag 0x1; a linked character controller collides only with these
		std::uint64_t layersWithFlag2;         // 3A8 - flag 0x2
		BSFixedString layerNames[64];          // 3B0 - by COL_LAYER: "UNIDENTIFIED", "STATIC", ...
		std::uint32_t layerDebugColors[64];    // 5B0 - BGSCollisionLayer::debugColor
		BSFixedString partNames[32];           // 6B0 - by body part, 29 in use: "OTHER", ...
	};
	static_assert(sizeof(bhkCollisionFilter) == 0x7B0);
}
