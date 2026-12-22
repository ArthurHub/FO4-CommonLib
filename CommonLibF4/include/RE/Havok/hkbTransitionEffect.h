#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	/**
	 * A generator that runs a transition of a state machine from one generator to another.
	 */
	class __declspec(novtable) hkbTransitionEffect :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTransitionEffect };
		static constexpr auto VTABLE{ VTABLE::hkbTransitionEffect };

		~hkbTransitionEffect() override;  // 00

		// add
		virtual void Unk_1E();  // 1E
		virtual void Unk_1F();  // 1F
		virtual void Unk_20();  // 20
		virtual void Unk_21();  // 21
		virtual void Unk_22();  // 22 - computePatchedBindings

		// members
		std::int8_t   selfTransitionMode;  // 88
		std::int8_t   eventMode;           // 89
		std::int8_t   defaultEventMode;    // 8A
		void*         patchedBindingInfo;  // 90
		hkbGenerator* fromGenerator;       // 98
		hkbGenerator* toGenerator;         // A0
	};
	static_assert(sizeof(hkbTransitionEffect) == 0xA8);

	/**
	 * A transition that blends the pose from the generator it leaves into the one it enters over duration seconds.
	 */
	class __declspec(novtable) hkbBlendingTransitionEffect :
		public hkbTransitionEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBlendingTransitionEffect };
		static constexpr auto VTABLE{ VTABLE::hkbBlendingTransitionEffect };

		~hkbBlendingTransitionEffect() override;  // 00

		/**
		 * The effect's own update: advances timeInTransition by a_timestep and takes it off timeRemaining.
		 */
		void Update(const hkbContext& a_context, float a_timestep) override  // 08
		{
			using func_t = void (*)(hkbBlendingTransitionEffect*, const hkbContext&, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(1547691, 2282534) };  // VR: tested
			return func(this, a_context, a_timestep);
		}

		// add
		virtual void Unk_23();  // 23 - isSyncable
		virtual void Unk_24();  // 24
		virtual void Unk_25();  // 25
		virtual void Unk_26();  // 26 - getFromGeneratorSyncInfo
		virtual void Unk_27();  // 27

		// members
		float                 duration;                              // 0A8 - seconds
		float                 toGeneratorStartTimeFraction;          // 0AC
		std::uint16_t         flags;                                 // 0B0
		std::int8_t           endMode;                               // 0B2
		std::int8_t           blendCurve;                            // 0B3
		std::int16_t          alignmentBone;                         // 0B4
		hkVector4f            fromPos;                               // 0C0
		hkQuaternionf         fromRot;                               // 0D0
		hkVector4f            toPos;                                 // 0E0
		hkQuaternionf         toRot;                                 // 0F0
		hkVector4f            lastPos;                               // 100
		hkQuaternionf         lastRot;                               // 110
		hkArray<std::uint8_t> characterPoseAtBeginningOfTransition;  // 120
		float                 timeRemaining;                         // 130
		float                 timeInTransition;                      // 134
		std::int8_t           toGeneratorSelfTranstitionMode;        // 138
		bool                  initializeCharacterPose;               // 139
		bool                  alignThisFrame;                        // 13A
		bool                  alignmentFinished;                     // 13B
	};
	static_assert(sizeof(hkbBlendingTransitionEffect) == 0x140);
}
