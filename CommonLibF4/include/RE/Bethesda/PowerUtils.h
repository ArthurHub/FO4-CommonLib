#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTBTree.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/CRC.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	class TESObjectREFR;

	namespace Workshop
	{
		class ExtraData;
	}

	namespace PowerUtils
	{
		struct GridConnection
		{
		public:
			~GridConnection() noexcept {}  // NOLINT(modernize-use-equals-default)

			[[nodiscard]] bool operator==(const GridConnection&) const = default;

			// members
			std::uint32_t connection{ 0 };  // 0 - the powered object
			std::uint32_t connector{ 0 };   // 4 - how the object is connected
		};
		static_assert(sizeof(GridConnection) == 0x8);

		/**
		 * Collects the workshop objects a pylon or conduit can power without a wire.
		 */
		inline void GatherPotentialConnectionsAroundRadiator(TESObjectREFR& a_radiator, BSTScrapSet<TESObjectREFR*>& a_refs)
		{
			using func_t = decltype(&GatherPotentialConnectionsAroundRadiator);
			static REL::Relocation<func_t> func{ REL::RelocationID(668080, 2195084) };  // VR: checked
			return func(a_radiator, a_refs);
		}
	}

	template <>
	struct BSCRC32<PowerUtils::GridConnection>
	{
	public:
		[[nodiscard]] std::uint32_t operator()(const PowerUtils::GridConnection& a_connection) const noexcept
		{
			return detail::GenerateCRC32(
				std::span(
					reinterpret_cast<const std::uint8_t*>(std::addressof(a_connection)),
					sizeof(PowerUtils::GridConnection)));
		}
	};

	namespace PowerUtils
	{
		struct GridSaveLoadData
		{
		public:
			// members
			std::uint32_t  node{ 0 };   // 0
			GridConnection connection;  // 4
		};
		static_assert(sizeof(GridSaveLoadData) == 0xC);

		class PowerGrid
		{
		public:
			/**
			 * Whether a_ref is one of the grid's objects.
			 */
			[[nodiscard]] bool ContainsNode(TESObjectREFR* a_ref)
			{
				using func_t = decltype(&PowerGrid::ContainsNode);
				static REL::Relocation<func_t> func{ REL::RelocationID(1566016, 2195560) };  // VR: tested
				return func(this, a_ref);
			}

			/**
			 * Collects what the grid powers, by its power, each object's need, and the switches and logic gates between
			 * them. a_ref counts as switched off with a_isOff, and as on without. False when nothing is powered, as in a
			 * grid without capacity.
			 */
			[[nodiscard]] bool GatherPowered(BSTScrapSet<TESObjectREFR*>& a_powered, TESObjectREFR* a_ref, bool a_isOff)
			{
				using func_t = decltype(&PowerGrid::GatherPowered);
				static REL::Relocation<func_t> func{ REL::RelocationID(1175967, 2195569) };  // VR: checked
				return func(this, a_powered, a_ref, a_isOff);
			}

			// members
			BSTHashMap<std::uint32_t, BSTSet<GridConnection>*> adjacencyMap;      // 00 - maps powered objects to the objects they connect to
			BSTArray<GridSaveLoadData>                         loadGameData;      // 30
			std::uint32_t                                      loadElement{ 0 };  // 48
			BSTArray<std::uint32_t>                            currentlyPowered;  // 50
			float                                              capacity{ 0.0 };   // 68
			float                                              load{ 0.0 };       // 6C
		};
		static_assert(sizeof(PowerGrid) == 0x70);

		// Which connections a walk of the grid follows
		struct TraverseConnectionsOptions
		{
		public:
			// members
			std::uint32_t ignoreMode;  // 0
			bool          wiredOnly;   // 4
			bool          inputsOnly;  // 5
		};
		static_assert(sizeof(TraverseConnectionsOptions) == 0x8);

		// Whether the workshop object passes power on, as a pylon or a conduit.
		[[nodiscard]] inline bool ItemIsPowerConnection(const TESObjectREFR& a_refr)
		{
			using func_t = decltype(&PowerUtils::ItemIsPowerConnection);
			static REL::Relocation<func_t> func{ REL::RelocationID(17704, 2195078) };  // VR: tested
			return func(a_refr);
		}

		// Whether the workshop object only takes power, as a lamp.
		[[nodiscard]] inline bool ItemIsPowerReceiver(const TESObjectREFR& a_refr)
		{
			using func_t = decltype(&PowerUtils::ItemIsPowerReceiver);
			static REL::Relocation<func_t> func{ REL::RelocationID(210626, 2195060) };  // VR: tested
			return func(a_refr);
		}

		/**
		 * Whether a_refr cuts the power it would pass on: false for a power receiver (ItemIsPowerReceiver); else by
		 * its open state for the objects that have one, and by its two power actor values.
		 */
		[[nodiscard]] inline bool ItemInterruptsPower(const TESObjectREFR& a_refr)
		{
			using func_t = decltype(&PowerUtils::ItemInterruptsPower);
			static REL::Relocation<func_t> func{ REL::RelocationID(887716, 2195063) };  // VR: tested
			return func(a_refr);
		}

		/**
		 * Updates a_item's wireless connections in a_workshop after it moved: to the radiators now in its range, and
		 * its own when it is a radiator. f4sevr's LinkPower2_Internal.
		 */
		inline void UpdateMovingWirelessItem(TESObjectREFR& a_item, Workshop::ExtraData& a_workshop)
		{
			using func_t = decltype(&PowerUtils::UpdateMovingWirelessItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(958345, 2195088) };  // VR: tested
			return func(a_item, a_workshop);
		}

		/**
		 * Whether the workshop object makes power, as a generator.
		 */
		[[nodiscard]] inline bool ItemGeneratesPower(TESObjectREFR& a_refr)
		{
			using func_t = decltype(&ItemGeneratesPower);
			static REL::Relocation<func_t> func{ REL::RelocationID(1068273, 2195079) };  // VR: verified
			return func(a_refr);
		}

		/**
		 * Whether a_item is near enough to the power radiator a_radiator to be powered without a wire.
		 */
		[[nodiscard]] inline bool IsWithinRadiatorRange(TESObjectREFR& a_radiator, TESObjectREFR& a_item)
		{
			using func_t = decltype(&IsWithinRadiatorRange);
			static REL::Relocation<func_t> func{ REL::RelocationID(453585, 2195085) };  // VR: tested
			return func(a_radiator, a_item);
		}

		/**
		 * Connects a_item to the power radiator a_radiator in a_workshop's grids.
		 */
		inline void ConnectToRadiator(TESObjectREFR& a_radiator, TESObjectREFR& a_item, Workshop::ExtraData& a_workshop)
		{
			using func_t = decltype(&ConnectToRadiator);
			static REL::Relocation<func_t> func{ REL::RelocationID(1516679, 2195090) };  // VR: tested
			return func(a_radiator, a_item, a_workshop);
		}
	}
}
