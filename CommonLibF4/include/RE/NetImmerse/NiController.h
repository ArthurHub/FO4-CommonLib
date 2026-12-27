#pragma once

#include "RE/Bethesda/BSTHashMap.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTArray.h"
#include "RE/NetImmerse/NiTimeController.h"

namespace RE
{
	class BSAnimNote;
	class BSAnimNoteListener;
	class NiAVObjectPalette;
	class NiBlendInterpolator;
	class NiControllerSequence;
	class NiInterpolator;
	class NiTextKeyExtraData;
	class NiStringPalette;

	class NiControllerManager :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiControllerManager };
		static constexpr auto VTABLE{ VTABLE::NiControllerManager };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiControllerManager };

		[[nodiscard]] static NiControllerManager* GetNiControllerManager(const NiObjectNET* a_object)
		{
			using func_t = decltype(&NiControllerManager::GetNiControllerManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(1013515, 2271798) };
			return func(a_object);
		}

		[[nodiscard]] NiControllerSequence* GetSequenceByName(const BSFixedString& a_name)
		{
			using func_t = decltype(&NiControllerManager::GetSequenceByName);
			static REL::Relocation<func_t> func{ REL::RelocationID(846648, 2192808) };
			return func(this, a_name);
		}

		[[nodiscard]] NiControllerSequence* GetSequenceAt(std::uint16_t a_index)
		{
			if (a_index >= 0 && a_index < sequenceArray.size()) {
				return sequenceArray[a_index].get();
			}

			return nullptr;
		}

		[[nodiscard]] std::uint16_t GetSequenceCount() const noexcept
		{
			return sequenceArray.size();
		}

		/**
		 * Adds a_sequence (owned by no other manager) under a_name, or under its own name when a_name is empty; with
		 * a_storeTargets it binds the sequence's targets under the manager's target. False when it can't be added.
		 */
		bool AddSequence(NiControllerSequence* a_sequence, const BSFixedString& a_name, bool a_storeTargets)
		{
			using func_t = decltype(&NiControllerManager::AddSequence);
			static REL::Relocation<func_t> func{ REL::RelocationID(403471, 2271765) };  // VR: tested
			return func(this, a_sequence, a_name, a_storeTargets);
		}

		/**
		 * A temporary sequence holding a_sequence's current pose, owned by the manager: an inactive one of
		 * tempBlendSeqs again (its targets cleared), else a new one added there. a_partner isn't read.
		 */
		NiControllerSequence* CreateTempBlendSequence(NiControllerSequence* a_sequence, NiControllerSequence* a_partner)
		{
			using func_t = decltype(&NiControllerManager::CreateTempBlendSequence);
			static REL::Relocation<func_t> func{ REL::RelocationID(1345233, 2271801) };  // VR: tested
			return func(this, a_sequence, a_partner);
		}

		/**
		 * Deactivates every active sequence (NiControllerSequence::Deactivate with a_easeOutTime, no transition).
		 */
		void DeactivateAll(float a_easeOutTime)
		{
			using func_t = decltype(&NiControllerManager::DeactivateAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(597628, 2201391) };  // VR: tested
			return func(this, a_easeOutTime);
		}

		/**
		 * The temporary sequences CreateTempBlendSequence made: size of capacity entries in use, each owning a reference.
		 */
		struct TempBlendSequences
		{
		public:
			// members
			NiPointer<NiControllerSequence>* data;      // 00
			std::uint32_t                    capacity;  // 08
			std::uint32_t                    size;      // 0C
		};
		static_assert(sizeof(TempBlendSequences) == 0x10);

		// members
		NiTObjectArray<NiPointer<NiControllerSequence>>  sequenceArray;                 // 48
		std::byte                                        activeSequences[0x70 - 0x60];  // 60 - TODO
		BSTHashMap<BSFixedString, NiControllerSequence*> stringMap;                     // 70
		BSAnimNoteListener*                              listener;                      // A0
		bool                                             cumulative;                    // A8
		std::byte                                        padA9[0xB0 - 0xA9];            // A9
		// RETYPED: was std::byte[0x10].
		TempBlendSequences           tempBlendSeqs;  // B0
		NiPointer<NiAVObjectPalette> objectPalette;  // C0
	};
	static_assert(sizeof(NiControllerManager) == 0xC8);

	class NiControllerSequence :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiControllerSequence };
		static constexpr auto VTABLE{ VTABLE::NiControllerSequence };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiControllerSequence };

		enum class AnimState
		{
			kInactive = 0x0,
			kAnimating = 0x1,
			kEaseIn = 0x2,
			kEaseOut = 0x3,
			kTransSource = 0x4,
			kTransDest = 0x5,
			kMorphSource = 0x6
		};

		class IDTag
		{
		public:
			// members
			BSFixedString avObjectName;    // 00
			BSFixedString propertyType;    // 08
			BSFixedString ctrlType;        // 10
			BSFixedString ctrlID;          // 18
			BSFixedString interpolatorID;  // 20
		};
		static_assert(sizeof(IDTag) == 0x28);

		/**
		 * One of the sequence's interpolators, the controller it drives and the blend interpolator between them.
		 */
		class InterpArrayItem
		{
		public:
			// members
			NiPointer<NiInterpolator>     interpolator;      // 00
			NiPointer<NiInterpController> interpController;  // 08 - ClearTargets releases it
			NiBlendInterpolator*          blendInterp;       // 10 - ClearTargets drops it
			std::uint8_t                  unk18;             // 18 - ClearValues sets the global OG 1299508
			std::uint8_t                  unk19;             // 19 - ClearValues sets 0xFF
		};
		static_assert(sizeof(InterpArrayItem) == 0x20);

		bool Activate(std::uint8_t a_priority, bool a_startOver, float a_weight, float a_easeInTime, NiControllerSequence* a_timeSyncSeq, bool a_transition)
		{
			using func_t = decltype(&NiControllerSequence::Activate);
			static REL::Relocation<func_t> func{ REL::RelocationID(829033, 2271861) };
			return func(this, a_priority, a_startOver, a_weight, a_easeInTime, a_timeSyncSeq, a_transition);
		}

		/**
		 * Deactivates the sequence if it is animating, then releases each item's interpolator controller and drops
		 * its blend interpolator; the interpolators stay.
		 */
		void ClearTargets()
		{
			using func_t = decltype(&NiControllerSequence::ClearTargets);
			static REL::Relocation<func_t> func{ REL::RelocationID(44632, 2271860) };  // VR: tested
			return func(this);
		}

		/**
		 * Fills a_pose with this sequence's current pose (CreateTempBlendSequence's step): with a_reset its items are
		 * cleared first; it takes this one's frequency and key times, then each bound item's pose interpolator.
		 * a_numInterpolators and a_partner aren't read.
		 */
		void PopulatePoseSequence(NiControllerSequence* a_pose, std::uint32_t a_numInterpolators, NiControllerSequence* a_partner, bool a_reset)
		{
			using func_t = decltype(&NiControllerSequence::PopulatePoseSequence);
			static REL::Relocation<func_t> func{ REL::RelocationID(853472, 2271866) };  // VR: tested
			return func(this, a_pose, a_numInterpolators, a_partner, a_reset);
		}

		// add
		/**
		 * Stops an animating sequence: at once with a_easeOutTime 0, else it eases out over that time (a_transition
		 * marks it a transition's source). False when it isn't animating.
		 */
		bool Deactivate(float a_easeOutTime, bool a_transition)  // 28
		{
			return REL::RelocateVirtual<decltype(&NiControllerSequence::Deactivate)>(0x28, 0x2A, this, a_easeOutTime, a_transition);
		}

		/**
		 * Moves the sequence to a_time: its state (easing, transitions) and, with a_updateInterpolators, its
		 * interpolators' values.
		 */
		void Update(float a_time, bool a_updateInterpolators)
		{
			using func_t = decltype(&NiControllerSequence::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(687157, 2271858) };  // VR: tested
			return func(this, a_time, a_updateInterpolators);
		}

		/**
		 * Sets the weight and the time of each of the sequence's interpolators in its blend. 1.10.984 and later have
		 * it inlined.
		 */
		void SetInterpsWeightAndTime(float a_weight, float a_easeSpinner, float a_time)
		{
			using func_t = decltype(&NiControllerSequence::SetInterpsWeightAndTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(1505243, 0) };  // VR: checked
			return func(this, a_weight, a_easeSpinner, a_time);
		}

		// members
		BSFixedString                         name;                     // 10
		std::uint32_t                         arraySize;                // 18
		std::uint32_t                         arrayGrowBy;              // 1C
		InterpArrayItem*                      interpArray;              // 20
		IDTag*                                idTagArray;               // 28
		float                                 seqWeight;                // 30
		NiPointer<NiTextKeyExtraData>         textKeys;                 // 38
		std::byte                             cycleType[4];             // 40
		float                                 frequency;                // 44
		float                                 beginKeyTime;             // 48
		float                                 endKeyTime;               // 4C
		float                                 lastTime;                 // 50
		float                                 weightedLastTime;         // 54
		float                                 lastScaledTime;           // 58
		NiControllerManager*                  owner;                    // 60
		REX::EnumSet<AnimState, std::int32_t> state;                    // 68
		float                                 offset;                   // 6C
		float                                 startTime;                // 70
		float                                 endTime;                  // 74
		float                                 destFrame;                // 78
		NiControllerSequence*                 partnerSequence;          // 80
		BSFixedString                         accumRootName;            // 88
		NiAVObject*                           accumRoot;                // 90
		NiPointer<NiStringPalette>            deprecatedStringPalette;  // 98
		std::int16_t                          curAnimNIdx;              // A0
		NiPointer<BSAnimNote>*                animNotes;                // A8
		std::uint16_t                         numNotes;                 // B0
		bool                                  removableObjects;         // B2
	};
	static_assert(sizeof(NiControllerSequence) == 0xB8);
}
