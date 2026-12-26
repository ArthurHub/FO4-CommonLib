#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class BGSMusicType;
	class TESRegion;

	struct BGSActorCellEvent;
	struct BGSHotloadCompletedEvent;
	struct TESRegionSound;

	/**
	 * What the regions at the player's place ask for: the sounds, the music, the weathers, the borders. The game works it out when the
	 * player changes cells. Hold the lock to read it from another thread.
	 */
	class __declspec(novtable) PlayerRegionState :
		public BSTEventSink<BGSActorCellEvent>,         // 00
		public BSTEventSink<BGSHotloadCompletedEvent>,  // 08
		public BSTSingletonSDM<PlayerRegionState>       // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerRegionState };
		static constexpr auto VTABLE{ VTABLE::PlayerRegionState };

		/**
		 * The game's one state; null before the game has made the player.
		 */
		[[nodiscard]] static PlayerRegionState* GetSingleton()
		{
			static REL::Relocation<PlayerRegionState**> singleton{ REL::RelocationID(777304, 2689135, 777304, 4796421) };  // VR: checked
			return *singleton;
		}

		/**
		 * Whether a place is inside one of the border regions of the player's cell. It keeps the answer in inBorderRegion.
		 */
		[[nodiscard]] bool CurrentBorderRegionPointTest(const NiPoint3& a_position)
		{
			using func_t = decltype(&PlayerRegionState::CurrentBorderRegionPointTest);
			static REL::Relocation<func_t> func{ REL::RelocationID(126515, 2233966) };  // VR: checked
			return func(this, a_position);
		}

		// members
		BSTArray<TESRegionSound*>          regionSounds;         // 18
		BSTArray<TESRegion*>               borderRegions;        // 30
		TESRegion*                         weatherRegion;        // 48 - the region whose weathers the sky runs; Sky::ForceWeather clears it
		BGSMusicType*                      regionMusic;          // 50
		float                              occlusionAccuracy;    // 58 - the largest of the regions the player is in
		float                              lodDistanceModifier;  // 5C - the smallest
		bool                               unk60;                // 60
		bool                               inBorderRegion;       // 61 - as CurrentBorderRegionPointTest found last
		std::uint32_t                      pad64;                // 64
		BSReadWriteLock                    lock;                 // 68
		BSTEventSource<BGSActorCellEvent>* playerCellEvents;     // 70
	};
	static_assert(sizeof(PlayerRegionState) == 0x78);
	static_assert(offsetof(PlayerRegionState, regionSounds) == 0x18);
	static_assert(offsetof(PlayerRegionState, weatherRegion) == 0x48);
	static_assert(offsetof(PlayerRegionState, lock) == 0x68);

	namespace ActiveTriggers
	{
		/**
		 * Whether a reference stands in a trigger volume now.
		 */
		[[nodiscard]] inline bool IsRefInTrigger(const ObjectRefHandle& a_ref, const ObjectRefHandle& a_trigger)
		{
			using func_t = decltype(&IsRefInTrigger);
			static REL::Relocation<func_t> func{ REL::RelocationID(1380275, 2208740) };  // VR: checked
			return func(a_ref, a_trigger);
		}

		/**
		 * How many references stand in a trigger volume now.
		 */
		[[nodiscard]] inline std::uint32_t GetNumRefsInTrigger(const ObjectRefHandle& a_trigger)
		{
			using func_t = decltype(&GetNumRefsInTrigger);
			static REL::Relocation<func_t> func{ REL::RelocationID(1100844, 2208742) };  // VR: checked
			return func(a_trigger);
		}
	}
}
