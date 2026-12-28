#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiNode;
}

namespace RE::BGSBodyPartDefs
{
	enum class CAUSE_OF_DEATH
	{
		kCauseOfDeathNone = -1,
		kCauseOfDeathExplosion = 0,
		kCauseOfDeathGun = 1,
		kCauseOfDeathBluntWeapon = 2,
		kCauseOfDeathHandToHand = 3,
		kCauseOfDeathObjectImpact = 4,
		kCauseOfDeathPoison = 5,
		kCauseOfDeathDecapitation = 6,
	};

	enum class LIMB_ENUM
	{
		kNone = -1,
		kTorso = 0,
		kHead1 = 1,
		kEye1 = 2,
		kLookAt1 = 3,
		kFlyGrab = 4,
		kHead2 = 5,
		kLeftArm1 = 6,
		kLeftArm2 = 7,
		kRightArm1 = 8,
		kRightArm2 = 9,
		kLeftLeg1 = 10,
		kLeftLeg2 = 11,
		kLeftLeg3 = 12,
		kRightLeg1 = 13,
		kRightLeg2 = 14,
		kRightLeg3 = 15,
		kBrain = 16,
		kWeapon = 17,
		kRoot = 18,
		kCom = 19,
		kPelvis = 20,
		kCamera = 21,
		kOffsetRoot = 22,
		kLeftFoot = 23,
		kRightFoot = 24,
		kFaceTargetSource = 25,
		kTotal = 26,
	};

	struct HitReactionData
	{
	public:
		// members
		BSFixedString chainStart;  // 00
		BSFixedString chainEnd;    // 08
		BSFixedString variableX;   // 10
		BSFixedString variableY;   // 18
		BSFixedString variableZ;   // 20
	};
	static_assert(sizeof(HitReactionData) == 0x28);
}

namespace RE
{
	/**
	 * Cuts limbs off actors, in jobs of its own.
	 */
	class BGSDismembermentManager
	{
	public:
		/**
		 * One cut on its way: the actor's skin and bones, and the gore cap. Its fields are not mapped.
		 */
		struct DismemberState;

		/**
		 * What one cut is made from: the actor, the limb, the cause. Its fields are not mapped.
		 */
		struct DISMEMBERMENT_CREATION_DATA;

		/**
		 * Cuts one skinned shape along a limb's plane. A job calls it.
		 */
		[[nodiscard]] bool DoCut(DismemberState& a_state, NiPointer<NiNode>& a_limb)
		{
			using func_t = decltype(&BGSDismembermentManager::DoCut);
			static REL::Relocation<func_t> func{ REL::RelocationID(1477377, 2196669) };  // VR: checked
			return func(this, a_state, a_limb);
		}

		/**
		 * Queues a cut. HookSites::DismemberQueue is the call of it a mod rewrites. 1.10.984 and later have it
		 * inlined.
		 */
		void QueueDismemberment(DISMEMBERMENT_CREATION_DATA& a_data)
		{
			using func_t = decltype(&BGSDismembermentManager::QueueDismemberment);
			static REL::Relocation<func_t> func{ REL::RelocationID(102565, 0) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * The one object, or null.
		 */
		[[nodiscard]] static BGSDismembermentManager* GetSingleton()
		{
			static REL::Relocation<BGSDismembermentManager**> singleton{ REL::RelocationID(913200, 2689329, 913200, 4796618) };  // VR: checked
			return *singleton;
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t           states[0x8280];                // 00 - from 40: the cuts on their way, in lockless queues
		BSNonReentrantSpinLock finalizeDismembermentMapLock;  // 8280
		std::uint64_t          finalizeDismembermentMap[6];   // 8288 - a hash map by the reference
		NiPoint3A              refPoseBinormal;               // 82C0
		NiPoint3A              refPoseTangent;                // 82D0
		float                  finalCutOffset;                // 82E0
#else
		std::uint8_t           states[0x8400];                // 00 - from 80: the cuts on their way, in lockless queues
		BSNonReentrantSpinLock finalizeDismembermentMapLock;  // 8400
		std::uint64_t          finalizeDismembermentMap[6];   // 8408 - a hash map by the reference
		NiPoint3A              refPoseBinormal;               // 8440
		NiPoint3A              refPoseTangent;                // 8450
		float                  finalCutOffset;                // 8460
#endif
	};
}
