#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	struct hknpBody;
	class TESObjectREFR;
	class TESObjectCELL;
	struct hknpEventHandlerInput;
	struct hknpEvent;

	class BGSMusicType;
	class TESRegion;

	struct BGSActorCellEvent;
	struct BGSHotloadCompletedEvent;

	/**
	 * One of a region's ambient sounds: the sound, its weathers, its chance. Its fields are not mapped.
	 */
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
			static REL::Relocation<PlayerRegionState**> singleton{ REL::RelocationID(777304, 2689135, 777304, 4796421) };  // VR: tested
			return *singleton;
		}

		/**
		 * Whether a place is inside one of the border regions of the player's cell. It keeps the answer in inBorderRegion.
		 */
		[[nodiscard]] bool CurrentBorderRegionPointTest(const NiPoint3& a_position)
		{
			using func_t = decltype(&PlayerRegionState::CurrentBorderRegionPointTest);
			static REL::Relocation<func_t> func{ REL::RelocationID(126515, 2233966) };  // VR: tested
			return func(this, a_position);
		}

		/**
		 * What the region at a place says: the same fields in the same order as PlayerRegionState has from regionSounds (18) on.
		 */
		struct Data;

		/**
		 * Collects what the regions at a place say.
		 */
		static void DetermineRegionStateFromLocation(TESObjectCELL& a_cell, const NiPoint3& a_position, Data& a_data)
		{
			using func_t = decltype(&PlayerRegionState::DetermineRegionStateFromLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(192570, 2233969) };  // VR: checked
			return func(a_cell, a_position, a_data);
		}

		/**
		 * The ambient sounds of the region the player is in now.
		 */
		void GetRegionSoundsCopy(BSTArray<TESRegionSound*>& a_sounds)
		{
			using func_t = decltype(&PlayerRegionState::GetRegionSoundsCopy);
			static REL::Relocation<func_t> func{ REL::RelocationID(1097292, 2233965) };  // VR: tested
			return func(this, a_sounds);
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1380275, 2208740) };  // VR: tested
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

		/**
		 * A physics body has entered a trigger's volume: the reference it belongs to is added to the trigger's list.
		 * The twin of BodyLeftTrigger.
		 */
		inline void BodyInTrigger(hknpBody& a_body, NiPointer<TESObjectREFR>& a_trigger)
		{
			using func_t = decltype(&BodyInTrigger);
			static REL::Relocation<func_t> func{ REL::VariantID(617804, 2208756, 0x62C450) };  // VR: checked
			return func(a_body, a_trigger);
		}

		/**
		 * A physics body has left a trigger's volume: its reference leaves the trigger's list with its last body.
		 */
		inline void BodyLeftTrigger(hknpBody& a_body, NiPointer<TESObjectREFR>& a_trigger)
		{
			using func_t = decltype(&BodyLeftTrigger);
			static REL::Relocation<func_t> func{ REL::RelocationID(921841, 2208757) };  // VR: checked
			return func(a_body, a_trigger);
		}

		/**
		 * What the physics world calls for a trigger's volume: BodyInTrigger or BodyLeftTrigger for the trigger's
		 * reference and the other body.
		 */
		inline void ContactEvent(const hknpEventHandlerInput& a_input, const hknpEvent& a_event)
		{
			using func_t = decltype(&ContactEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(343907, 2208739) };  // VR: checked
			return func(a_input, a_event);
		}
	}
}
