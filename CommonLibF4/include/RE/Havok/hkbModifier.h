#pragma once

#include "RE/Havok/hkbNode.h"
#include "RE/Havok/hkbStateListener.h"

namespace RE
{
	/**
	 * A hkbNode of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbModifier :
		public hkbNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbModifier };
		static constexpr auto VTABLE{ VTABLE::hkbModifier };

		// add
		virtual void Modify();                                                                          // 17 - PDB: hkbCharacterControllerModifier::modify(hkbContext&,hkbGeneratorOutput&)
		virtual void PredictiveModify();                                                                // 18 - PDB: hkbJigglerModifier::predictiveModify(hkbContext&,hkbGeneratorOutput&,float)
		virtual void ModifySyncInfo(hkbContext& a_context, hkbGeneratorSyncInfo& a_generatorSyncInfo);  // 19
		virtual void ModifyPartitionInfo();                                                             // 1A - PDB: hkbMirrorModifier::modifyPartitionInfo(hkbContext&,hkbGeneratorPartitionInfo&)

		// members
		std::uint8_t unk50[0x8];  // 50
	};
	static_assert(sizeof(hkbModifier) == 0x58);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSComputeAddBoneAnimModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSComputeAddBoneAnimModifier };
		static constexpr auto VTABLE{ VTABLE::BSComputeAddBoneAnimModifier };

		// members
		std::uint8_t unk58[0x48];  // 58
	};
	static_assert(sizeof(BSComputeAddBoneAnimModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDecomposeVectorModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDecomposeVectorModifier };
		static constexpr auto VTABLE{ VTABLE::BSDecomposeVectorModifier };

		// members
		std::uint8_t unk58[0x28];  // 58
	};
	static_assert(sizeof(BSDecomposeVectorModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDirectAtModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDirectAtModifier };
		static constexpr auto VTABLE{ VTABLE::BSDirectAtModifier };

		// members
		std::uint8_t unk58[0x158];  // 58
	};
	static_assert(sizeof(BSDirectAtModifier) == 0x1B0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDistTriggerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDistTriggerModifier };
		static constexpr auto VTABLE{ VTABLE::BSDistTriggerModifier };

		// members
		std::uint8_t unk58[0x38];  // 58
	};
	static_assert(sizeof(BSDistTriggerModifier) == 0x90);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSEventEveryNEventsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEventEveryNEventsModifier };
		static constexpr auto VTABLE{ VTABLE::BSEventEveryNEventsModifier };

		// members
		std::uint8_t unk58[0x30];  // 58
	};
	static_assert(sizeof(BSEventEveryNEventsModifier) == 0x88);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSEventOnDeactivateModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEventOnDeactivateModifier };
		static constexpr auto VTABLE{ VTABLE::BSEventOnDeactivateModifier };

		// members
		std::uint8_t unk58[0x10];  // 58
	};
	static_assert(sizeof(BSEventOnDeactivateModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSEventOnFalseToTrueModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEventOnFalseToTrueModifier };
		static constexpr auto VTABLE{ VTABLE::BSEventOnFalseToTrueModifier };

		// members
		std::uint8_t unk58[0x50];  // 58
	};
	static_assert(sizeof(BSEventOnFalseToTrueModifier) == 0xA8);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSGetTimeStepModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGetTimeStepModifier };
		static constexpr auto VTABLE{ VTABLE::BSGetTimeStepModifier };

		// members
		std::uint8_t unk58[0x8];  // 58
	};
	static_assert(sizeof(BSGetTimeStepModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSIStateManagerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIStateManagerModifier };
		static constexpr auto VTABLE{ VTABLE::BSIStateManagerModifier };
		class BSIStateManagerStateListener;

		// members
		std::uint8_t unk58[0x30];  // 58
	};
	static_assert(sizeof(BSIStateManagerModifier) == 0x88);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSInterpValueModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSInterpValueModifier };
		static constexpr auto VTABLE{ VTABLE::BSInterpValueModifier };

		// members
		std::uint8_t unk58[0x18];  // 58
	};
	static_assert(sizeof(BSInterpValueModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSIsActiveModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIsActiveModifier };
		static constexpr auto VTABLE{ VTABLE::BSIsActiveModifier };

		// members
		std::uint8_t unk58[0x10];  // 58
	};
	static_assert(sizeof(BSIsActiveModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSLookAtModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLookAtModifier };
		static constexpr auto VTABLE{ VTABLE::BSLookAtModifier };

		// members
		std::uint8_t unk58[0x2D8];  // 58
	};
	static_assert(sizeof(BSLookAtModifier) == 0x330);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSModifyOnceModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSModifyOnceModifier };
		static constexpr auto VTABLE{ VTABLE::BSModifyOnceModifier };

		// members
		std::uint8_t unk58[0x28];  // 58
	};
	static_assert(sizeof(BSModifyOnceModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPassByTargetTriggerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPassByTargetTriggerModifier };
		static constexpr auto VTABLE{ VTABLE::BSPassByTargetTriggerModifier };

		// members
		std::uint8_t unk58[0x58];  // 58
	};
	static_assert(sizeof(BSPassByTargetTriggerModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSRagdollContactListenerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRagdollContactListenerModifier };
		static constexpr auto VTABLE{ VTABLE::BSRagdollContactListenerModifier };

		// members
		std::uint8_t unk58[0x20];  // 58
	};
	static_assert(sizeof(BSRagdollContactListenerModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSpeedSamplerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSpeedSamplerModifier };
		static constexpr auto VTABLE{ VTABLE::BSSpeedSamplerModifier };

		// members
		std::uint8_t unk58[0x10];  // 58
	};
	static_assert(sizeof(BSSpeedSamplerModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTimerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTimerModifier };
		static constexpr auto VTABLE{ VTABLE::BSTimerModifier };

		// members
		std::uint8_t unk58[0x20];  // 58
	};
	static_assert(sizeof(BSTimerModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTweenerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTweenerModifier };
		static constexpr auto VTABLE{ VTABLE::BSTweenerModifier };

		// members
		std::uint8_t unk58[0x78];  // 58
	};
	static_assert(sizeof(BSTweenerModifier) == 0xD0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbAlignBoneModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAlignBoneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbAlignBoneModifier };

		// members
		std::uint8_t unk58[0x58];  // 58
	};
	static_assert(sizeof(hkbAlignBoneModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbAttachmentModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAttachmentModifier };
		static constexpr auto VTABLE{ VTABLE::hkbAttachmentModifier };

		// members
		std::uint8_t unk58[0x78];  // 58
	};
	static_assert(sizeof(hkbAttachmentModifier) == 0xD0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbAttributeModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAttributeModifier };
		static constexpr auto VTABLE{ VTABLE::hkbAttributeModifier };

		// members
		std::uint8_t unk58[0x10];  // 58
	};
	static_assert(sizeof(hkbAttributeModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterControllerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterControllerModifier };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterControllerModifier };

		// members
		std::uint8_t unk58[0x58];  // 58
	};
	static_assert(sizeof(hkbCharacterControllerModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCombineTransformsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCombineTransformsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbCombineTransformsModifier };

		// members
		std::uint8_t unk58[0x78];  // 58
	};
	static_assert(sizeof(hkbCombineTransformsModifier) == 0xD0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbComputeDirectionModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeDirectionModifier };
		static constexpr auto VTABLE{ VTABLE::hkbComputeDirectionModifier };

		// members
		std::uint8_t unk58[0x48];  // 58
	};
	static_assert(sizeof(hkbComputeDirectionModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbComputeRotationFromAxisAngleModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeRotationFromAxisAngleModifier };
		static constexpr auto VTABLE{ VTABLE::hkbComputeRotationFromAxisAngleModifier };

		// members
		std::uint8_t unk58[0x38];  // 58
	};
	static_assert(sizeof(hkbComputeRotationFromAxisAngleModifier) == 0x90);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbComputeRotationToTargetModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeRotationToTargetModifier };
		static constexpr auto VTABLE{ VTABLE::hkbComputeRotationToTargetModifier };

		// members
		std::uint8_t unk58[0x78];  // 58
	};
	static_assert(sizeof(hkbComputeRotationToTargetModifier) == 0xD0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbComputeWorldFromModelModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeWorldFromModelModifier };
		static constexpr auto VTABLE{ VTABLE::hkbComputeWorldFromModelModifier };

		// members
		std::uint8_t unk58[0x8];  // 58
	};
	static_assert(sizeof(hkbComputeWorldFromModelModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbDampingModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDampingModifier };
		static constexpr auto VTABLE{ VTABLE::hkbDampingModifier };

		// members
		std::uint8_t unk58[0x68];  // 58
	};
	static_assert(sizeof(hkbDampingModifier) == 0xC0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbModifierWrapper :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbModifierWrapper };
		static constexpr auto VTABLE{ VTABLE::hkbModifierWrapper };

		// members
		std::uint8_t unk58[0x8];  // 58
	};
	static_assert(sizeof(hkbModifierWrapper) == 0x60);

	/**
	 * A hkbModifierWrapper of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbDelayedModifier :
		public hkbModifierWrapper  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDelayedModifier };
		static constexpr auto VTABLE{ VTABLE::hkbDelayedModifier };

		// members
		std::uint8_t unk60[0x10];  // 60
	};
	static_assert(sizeof(hkbDelayedModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbDetectCloseToGroundModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDetectCloseToGroundModifier };
		static constexpr auto VTABLE{ VTABLE::hkbDetectCloseToGroundModifier };

		// members
		std::uint8_t unk58[0x28];  // 58
	};
	static_assert(sizeof(hkbDetectCloseToGroundModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEvaluateExpressionModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEvaluateExpressionModifier };
		static constexpr auto VTABLE{ VTABLE::hkbEvaluateExpressionModifier };

		// members
		std::uint8_t unk58[0x20];  // 58
	};
	static_assert(sizeof(hkbEvaluateExpressionModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEvaluateHandleModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEvaluateHandleModifier };
		static constexpr auto VTABLE{ VTABLE::hkbEvaluateHandleModifier };

		// members
		std::uint8_t unk58[0x98];  // 58
	};
	static_assert(sizeof(hkbEvaluateHandleModifier) == 0xF0);

	/**
	 * A hkbModifierWrapper of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEventDrivenModifier :
		public hkbModifierWrapper  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventDrivenModifier };
		static constexpr auto VTABLE{ VTABLE::hkbEventDrivenModifier };

		// members
		std::uint8_t unk60[0x10];  // 60
	};
	static_assert(sizeof(hkbEventDrivenModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEventsFromRangeModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventsFromRangeModifier };
		static constexpr auto VTABLE{ VTABLE::hkbEventsFromRangeModifier };

		// members
		std::uint8_t unk58[0x20];  // 58
	};
	static_assert(sizeof(hkbEventsFromRangeModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbExtractRagdollPoseModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbExtractRagdollPoseModifier };
		static constexpr auto VTABLE{ VTABLE::hkbExtractRagdollPoseModifier };

		// members
		std::uint8_t unk58[0x8];  // 58
	};
	static_assert(sizeof(hkbExtractRagdollPoseModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbFootIkControlsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbFootIkControlsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbFootIkControlsModifier };

		// members
		std::uint8_t unk58[0x88];  // 58
	};
	static_assert(sizeof(hkbFootIkControlsModifier) == 0xE0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbFootIkModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbFootIkModifier };
		static constexpr auto VTABLE{ VTABLE::hkbFootIkModifier };

		// members
		std::uint8_t unk58[0x88];  // 58
	};
	static_assert(sizeof(hkbFootIkModifier) == 0xE0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbGetHandleOnBoneModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGetHandleOnBoneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbGetHandleOnBoneModifier };

		// members
		std::uint8_t unk58[0x18];  // 58
	};
	static_assert(sizeof(hkbGetHandleOnBoneModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbGetUpModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGetUpModifier };
		static constexpr auto VTABLE{ VTABLE::hkbGetUpModifier };

		// members
		std::uint8_t unk58[0x38];  // 58
	};
	static_assert(sizeof(hkbGetUpModifier) == 0x90);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbGetWorldFromModelModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGetWorldFromModelModifier };
		static constexpr auto VTABLE{ VTABLE::hkbGetWorldFromModelModifier };

		// members
		std::uint8_t unk58[0x28];  // 58
	};
	static_assert(sizeof(hkbGetWorldFromModelModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbGravityModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGravityModifier };
		static constexpr auto VTABLE{ VTABLE::hkbGravityModifier };

		// members
		std::uint8_t unk58[0x48];  // 58
	};
	static_assert(sizeof(hkbGravityModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbHandIkControlsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandIkControlsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbHandIkControlsModifier };

		// members
		std::uint8_t unk58[0x10];  // 58
	};
	static_assert(sizeof(hkbHandIkControlsModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbHandIkModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandIkModifier };
		static constexpr auto VTABLE{ VTABLE::hkbHandIkModifier };

		// members
		std::uint8_t unk58[0x28];  // 58
	};
	static_assert(sizeof(hkbHandIkModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbJigglerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbJigglerModifier };
		static constexpr auto VTABLE{ VTABLE::hkbJigglerModifier };

		// members
		std::uint8_t unk58[0x40];  // 58
	};
	static_assert(sizeof(hkbJigglerModifier) == 0x98);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbKeyframeBonesModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbKeyframeBonesModifier };
		static constexpr auto VTABLE{ VTABLE::hkbKeyframeBonesModifier };

		// members
		std::uint8_t unk58[0x18];  // 58
	};
	static_assert(sizeof(hkbKeyframeBonesModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbLookAtModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLookAtModifier };
		static constexpr auto VTABLE{ VTABLE::hkbLookAtModifier };

		// members
		std::uint8_t unk58[0xA8];  // 58
	};
	static_assert(sizeof(hkbLookAtModifier) == 0x100);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbMirrorModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbMirrorModifier };
		static constexpr auto VTABLE{ VTABLE::hkbMirrorModifier };

		// members
		std::uint8_t unk58[0x8];  // 58
	};
	static_assert(sizeof(hkbMirrorModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbModifierList :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbModifierList };
		static constexpr auto VTABLE{ VTABLE::hkbModifierList };

		// members
		std::uint8_t unk58[0x10];  // 58
	};
	static_assert(sizeof(hkbModifierList) == 0x68);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbMoveBoneAttachmentModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbMoveBoneAttachmentModifier };
		static constexpr auto VTABLE{ VTABLE::hkbMoveBoneAttachmentModifier };

		// members
		std::uint8_t unk58[0x18];  // 58
	};
	static_assert(sizeof(hkbMoveBoneAttachmentModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbMoveCharacterModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbMoveCharacterModifier };
		static constexpr auto VTABLE{ VTABLE::hkbMoveCharacterModifier };

		// members
		std::uint8_t unk58[0x28];  // 58
	};
	static_assert(sizeof(hkbMoveCharacterModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbPoweredRagdollControlsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPoweredRagdollControlsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbPoweredRagdollControlsModifier };

		// members
		std::uint8_t unk58[0x48];  // 58
	};
	static_assert(sizeof(hkbPoweredRagdollControlsModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbRigidBodyRagdollControlsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRigidBodyRagdollControlsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbRigidBodyRagdollControlsModifier };

		// members
		std::uint8_t unk58[0x58];  // 58
	};
	static_assert(sizeof(hkbRigidBodyRagdollControlsModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbRotateCharacterModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRotateCharacterModifier };
		static constexpr auto VTABLE{ VTABLE::hkbRotateCharacterModifier };

		// members
		std::uint8_t unk58[0x28];  // 58
	};
	static_assert(sizeof(hkbRotateCharacterModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbSenseHandleModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSenseHandleModifier };
		static constexpr auto VTABLE{ VTABLE::hkbSenseHandleModifier };

		// members
		std::uint8_t unk58[0x98];  // 58
	};
	static_assert(sizeof(hkbSenseHandleModifier) == 0xF0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbSequence :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSequence };
		static constexpr auto VTABLE{ VTABLE::hkbSequence };

		// members
		std::uint8_t unk58[0xA8];  // 58
	};
	static_assert(sizeof(hkbSequence) == 0x100);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbSetWorldFromModelModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSetWorldFromModelModifier };
		static constexpr auto VTABLE{ VTABLE::hkbSetWorldFromModelModifier };

		// members
		std::uint8_t unk58[0x38];  // 58
	};
	static_assert(sizeof(hkbSetWorldFromModelModifier) == 0x90);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbStateDependentModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateDependentModifier };
		static constexpr auto VTABLE{ VTABLE::hkbStateDependentModifier };

		// members
		std::uint8_t unk58[0x30];  // 58
	};
	static_assert(sizeof(hkbStateDependentModifier) == 0x88);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbTimerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTimerModifier };
		static constexpr auto VTABLE{ VTABLE::hkbTimerModifier };

		// members
		std::uint8_t unk58[0x20];  // 58
	};
	static_assert(sizeof(hkbTimerModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbTransformVectorModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTransformVectorModifier };
		static constexpr auto VTABLE{ VTABLE::hkbTransformVectorModifier };

		// members
		std::uint8_t unk58[0x58];  // 58
	};
	static_assert(sizeof(hkbTransformVectorModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbTwistModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTwistModifier };
		static constexpr auto VTABLE{ VTABLE::hkbTwistModifier };

		// members
		std::uint8_t unk58[0x48];  // 58
	};
	static_assert(sizeof(hkbTwistModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSAlignBoneModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAlignBoneModifier };
		static constexpr auto VTABLE{ VTABLE::BSAlignBoneModifier };

		// members
		std::uint8_t unk58[0x88];  // 58
	};
	static_assert(sizeof(BSAlignBoneModifier) == 0xE0);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSAssignVariablesModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAssignVariablesModifier };
		static constexpr auto VTABLE{ VTABLE::BSAssignVariablesModifier };

		// members
		std::uint8_t unk58[0xC0];  // 58
	};
	static_assert(sizeof(BSAssignVariablesModifier) == 0x118);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDirectAtCapturePoseModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDirectAtCapturePoseModifier };
		static constexpr auto VTABLE{ VTABLE::BSDirectAtCapturePoseModifier };

		// members
		std::uint8_t unk58[0x8];  // 58
	};
	static_assert(sizeof(BSDirectAtCapturePoseModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSLimbCycleModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLimbCycleModifier };
		static constexpr auto VTABLE{ VTABLE::BSLimbCycleModifier };

		// members
		std::uint8_t unk58[0x50];  // 58
	};
	static_assert(sizeof(BSLimbCycleModifier) == 0xA8);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSLimbIKModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLimbIKModifier };
		static constexpr auto VTABLE{ VTABLE::BSLimbIKModifier };

		// members
		std::uint8_t unk58[0x28];  // 58
	};
	static_assert(sizeof(BSLimbIKModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSLookAtCapturePoseModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLookAtCapturePoseModifier };
		static constexpr auto VTABLE{ VTABLE::BSLookAtCapturePoseModifier };

		// members
		std::uint8_t unk58[0x8];  // 58
	};
	static_assert(sizeof(BSLookAtCapturePoseModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSRandomAlarmModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRandomAlarmModifier };
		static constexpr auto VTABLE{ VTABLE::BSRandomAlarmModifier };

		// members
		std::uint8_t unk58[0x20];  // 58
	};
	static_assert(sizeof(BSRandomAlarmModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSReverseSpineTwistModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSReverseSpineTwistModifier };
		static constexpr auto VTABLE{ VTABLE::BSReverseSpineTwistModifier };

		// members
		std::uint8_t unk58[0xA8];  // 58
	};
	static_assert(sizeof(BSReverseSpineTwistModifier) == 0x100);

	/**
	 * A hkbModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSRootTwistModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRootTwistModifier };
		static constexpr auto VTABLE{ VTABLE::BSRootTwistModifier };

		// members
		std::uint8_t unk58[0x38];  // 58
	};
	static_assert(sizeof(BSRootTwistModifier) == 0x90);

	/**
	 * A hkbStateListener of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSIStateManagerModifier::BSIStateManagerStateListener :
		public hkbStateListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIStateManagerModifier__BSIStateManagerStateListener };
		static constexpr auto VTABLE{ VTABLE::BSIStateManagerModifier__BSIStateManagerStateListener };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BSIStateManagerModifier::BSIStateManagerStateListener) == 0x18);
}
