#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/NetImmerse/NiFlags.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiQuaternion.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class TESQuest;

	class bhkNPCollisionObject;
	class BSBlendTreadTransfInterpolator;
	class BSMasterParticleSystem;
	class NiBlendTransformInterpolator;
	class NiExtraData;
	class NiFloatData;
	class NiInterpolator;
	class NiPosData;
	class NiPSysModifier;

	class NiCloningProcess;

	class NiAVObject;
	class NiObjectNET;
	class NiUpdateData;
	class TESObjectREFR;

	class __declspec(novtable) NiTimeController :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTimeController };
		static constexpr auto VTABLE{ VTABLE::NiTimeController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiTimeController };

		// add
		void Start(float a_time)  // 28
		{
			REL::RelocateVirtual<decltype(&NiTimeController::Start)>(0x28, 0x2A, this, a_time);
		}

		void Stop()  // 29
		{
			REL::RelocateVirtual<decltype(&NiTimeController::Stop)>(0x29, 0x2B, this);
		}

		void Update(NiUpdateData& a_updateData)  // 2A
		{
			REL::RelocateVirtual<decltype(&NiTimeController::Update)>(0x2A, 0x2C, this, a_updateData);
		}

		void SetTarget(NiObjectNET* a_target)  // 2B
		{
			REL::RelocateVirtual<decltype(&NiTimeController::SetTarget)>(0x2B, 0x2D, this, a_target);
		}

		bool IsTransformController() const  // 2C
		{
			return REL::RelocateVirtual<decltype(&NiTimeController::IsTransformController)>(0x2C, 0x2E, this);
		}

		bool IsVertexController() const  // 2D
		{
			return REL::RelocateVirtual<decltype(&NiTimeController::IsVertexController)>(0x2D, 0x2F, this);
		}

		float ComputeScaledTime(float a_time)  // 2E
		{
			return REL::RelocateVirtual<decltype(&NiTimeController::ComputeScaledTime)>(0x2E, 0x30, this, a_time);
		}

		void OnPreDisplay()  // 2F
		{
			REL::RelocateVirtual<decltype(&NiTimeController::OnPreDisplay)>(0x2F, 0x31, this);
		}

		bool IsStreamable() const  // 30
		{
			return REL::RelocateVirtual<decltype(&NiTimeController::IsStreamable)>(0x30, 0x32, this);
		}

		bool TargetIsRequiredType() const  // 31
		{
			return REL::RelocateVirtual<decltype(&NiTimeController::TargetIsRequiredType)>(0x31, 0x33, this);
		}

		/**
		 * Copies this controller's members to its clone, as CreateClone does.
		 */
		void CopyMembers(NiTimeController* a_target, NiCloningProcess& a_cloning)
		{
			using func_t = decltype(&NiTimeController::CopyMembers);
			static REL::Relocation<func_t> func{ REL::RelocationID(596875, 2270160) };  // VR: checked
			return func(this, a_target, a_cloning);
		}

		// members
		NiTFlags<std::uint16_t, NiTimeController> flags;             // 10
		float                                     frequency;         // 14
		float                                     phase;             // 18
		float                                     loKeyTime;         // 1C
		float                                     hiKeyTime;         // 20
		float                                     startTime;         // 24
		float                                     lastTime;          // 28
		float                                     weightedLastTime;  // 2C
		float                                     scaledTime;        // 30
		NiObjectNET*                              target;            // 38
		NiPointer<NiTimeController>               next;              // 40
	};
	static_assert(sizeof(NiTimeController) == 0x48);

	/**
	 * A NiTimeController of the engine's. It adds no fields to NiTimeController.
	 */
	class __declspec(novtable) NiInterpController :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiInterpController };
		static constexpr auto VTABLE{ VTABLE::NiInterpController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiInterpController };
	};
	static_assert(sizeof(NiInterpController) == 0x48);

	/**
	 * A NiInterpController of the engine's.
	 */
	class __declspec(novtable) NiSingleInterpController :
		public NiInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSingleInterpController };
		static constexpr auto VTABLE{ VTABLE::NiSingleInterpController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiSingleInterpController };

		// members
		NiPointer<NiInterpolator> interpolator;  // 48
	};
	static_assert(sizeof(NiSingleInterpController) == 0x50);

	/**
	 * A NiSingleInterpController of the engine's. It adds no fields to NiSingleInterpController.
	 */
	class __declspec(novtable) NiPoint3InterpController :
		public NiSingleInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPoint3InterpController };
		static constexpr auto VTABLE{ VTABLE::NiPoint3InterpController };
	};
	static_assert(sizeof(NiPoint3InterpController) == 0x50);

	/**
	 * A NiPoint3InterpController of the engine's.
	 */
	class __declspec(novtable) BSEffectShaderPropertyColorController :
		public NiPoint3InterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEffectShaderPropertyColorController };
		static constexpr auto VTABLE{ VTABLE::BSEffectShaderPropertyColorController };

		// members
		std::uint32_t controlledVariable;  // 50 - which member of the property it drives
	};
	static_assert(sizeof(BSEffectShaderPropertyColorController) == 0x58);

	/**
	 * A NiSingleInterpController of the engine's. It adds no fields to NiSingleInterpController.
	 */
	class __declspec(novtable) NiFloatInterpController :
		public NiSingleInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatInterpController };
		static constexpr auto VTABLE{ VTABLE::NiFloatInterpController };
	};
	static_assert(sizeof(NiFloatInterpController) == 0x50);

	/**
	 * A NiFloatInterpController of the engine's.
	 */
	class __declspec(novtable) BSEffectShaderPropertyFloatController :
		public NiFloatInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEffectShaderPropertyFloatController };
		static constexpr auto VTABLE{ VTABLE::BSEffectShaderPropertyFloatController };

		// members
		std::uint32_t controlledVariable;  // 50 - which member of the property it drives
	};
	static_assert(sizeof(BSEffectShaderPropertyFloatController) == 0x58);

	/**
	 * A NiPoint3InterpController of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderPropertyColorController :
		public NiPoint3InterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderPropertyColorController };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderPropertyColorController };

		// members
		std::uint32_t controlledVariable;  // 50 - which member of the property it drives
	};
	static_assert(sizeof(BSLightingShaderPropertyColorController) == 0x58);

	/**
	 * A NiFloatInterpController of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderPropertyFloatController :
		public NiFloatInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderPropertyFloatController };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderPropertyFloatController };

		// members
		std::uint32_t controlledVariable;  // 50 - which member of the property it drives
	};
	static_assert(sizeof(BSLightingShaderPropertyFloatController) == 0x58);

	/**
	 * A NiFloatInterpController of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderPropertyUShortController :
		public NiFloatInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderPropertyUShortController };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderPropertyUShortController };

		// members
		std::uint32_t controlledVariable;  // 50 - which member of the property it drives
	};
	static_assert(sizeof(BSLightingShaderPropertyUShortController) == 0x58);

	/**
	 * A NiSingleInterpController of the engine's.
	 */
	class __declspec(novtable) NiPSysModifierCtlr :
		public NiSingleInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysModifierCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysModifierCtlr };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysModifierCtlr };

		// members
		BSFixedString   modifierName;  // 50
		NiPSysModifier* modifier;      // 58
	};
	static_assert(sizeof(NiPSysModifierCtlr) == 0x60);

	/**
	 * A NiPSysModifierCtlr of the engine's. It adds no fields to NiPSysModifierCtlr.
	 */
	class __declspec(novtable) NiPSysModifierFloatCtlr :
		public NiPSysModifierCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysModifierFloatCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysModifierFloatCtlr };
	};
	static_assert(sizeof(NiPSysModifierFloatCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysAirFieldAirFrictionCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysAirFieldAirFrictionCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysAirFieldAirFrictionCtlr };
	};
	static_assert(sizeof(NiPSysAirFieldAirFrictionCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysAirFieldInheritVelocityCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysAirFieldInheritVelocityCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysAirFieldInheritVelocityCtlr };
	};
	static_assert(sizeof(NiPSysAirFieldInheritVelocityCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysAirFieldSpreadCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysAirFieldSpreadCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysAirFieldSpreadCtlr };
	};
	static_assert(sizeof(NiPSysAirFieldSpreadCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysEmitterDeclinationCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterDeclinationCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterDeclinationCtlr };
	};
	static_assert(sizeof(NiPSysEmitterDeclinationCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysEmitterDeclinationVarCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterDeclinationVarCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterDeclinationVarCtlr };
	};
	static_assert(sizeof(NiPSysEmitterDeclinationVarCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysEmitterInitialRadiusCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterInitialRadiusCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterInitialRadiusCtlr };
	};
	static_assert(sizeof(NiPSysEmitterInitialRadiusCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysEmitterLifeSpanCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterLifeSpanCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterLifeSpanCtlr };
	};
	static_assert(sizeof(NiPSysEmitterLifeSpanCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysEmitterPlanarAngleCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterPlanarAngleCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterPlanarAngleCtlr };
	};
	static_assert(sizeof(NiPSysEmitterPlanarAngleCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysEmitterPlanarAngleVarCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterPlanarAngleVarCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterPlanarAngleVarCtlr };
	};
	static_assert(sizeof(NiPSysEmitterPlanarAngleVarCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysEmitterSpeedCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterSpeedCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterSpeedCtlr };
	};
	static_assert(sizeof(NiPSysEmitterSpeedCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysFieldAttenuationCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysFieldAttenuationCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysFieldAttenuationCtlr };
	};
	static_assert(sizeof(NiPSysFieldAttenuationCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysFieldMagnitudeCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysFieldMagnitudeCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysFieldMagnitudeCtlr };
	};
	static_assert(sizeof(NiPSysFieldMagnitudeCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysFieldMaxDistanceCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysFieldMaxDistanceCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysFieldMaxDistanceCtlr };
	};
	static_assert(sizeof(NiPSysFieldMaxDistanceCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysGravityStrengthCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysGravityStrengthCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysGravityStrengthCtlr };
	};
	static_assert(sizeof(NiPSysGravityStrengthCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysInitialRotAngleCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysInitialRotAngleCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysInitialRotAngleCtlr };
	};
	static_assert(sizeof(NiPSysInitialRotAngleCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysInitialRotAngleVarCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysInitialRotAngleVarCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysInitialRotAngleVarCtlr };
	};
	static_assert(sizeof(NiPSysInitialRotAngleVarCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysInitialRotSpeedCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysInitialRotSpeedCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysInitialRotSpeedCtlr };
	};
	static_assert(sizeof(NiPSysInitialRotSpeedCtlr) == 0x60);

	/**
	 * A NiPSysModifierFloatCtlr of the engine's. It adds no fields to NiPSysModifierFloatCtlr.
	 */
	class __declspec(novtable) NiPSysInitialRotSpeedVarCtlr :
		public NiPSysModifierFloatCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysInitialRotSpeedVarCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysInitialRotSpeedVarCtlr };
	};
	static_assert(sizeof(NiPSysInitialRotSpeedVarCtlr) == 0x60);

	/**
	 * A NiPSysModifierCtlr of the engine's. It adds no fields to NiPSysModifierCtlr.
	 */
	class __declspec(novtable) NiPSysModifierBoolCtlr :
		public NiPSysModifierCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysModifierBoolCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysModifierBoolCtlr };
	};
	static_assert(sizeof(NiPSysModifierBoolCtlr) == 0x60);

	/**
	 * A NiPSysModifierBoolCtlr of the engine's. It adds no fields to NiPSysModifierBoolCtlr.
	 */
	class __declspec(novtable) NiPSysModifierActiveCtlr :
		public NiPSysModifierBoolCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysModifierActiveCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysModifierActiveCtlr };
	};
	static_assert(sizeof(NiPSysModifierActiveCtlr) == 0x60);

	/**
	 * A NiPSysModifierCtlr of the engine's.
	 */
	class __declspec(novtable) NiPSysEmitterCtlr :
		public NiPSysModifierCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterCtlr };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysEmitterCtlr };

		// members
		NiPointer<NiInterpolator> emitterActiveInterpolator;  // 60
		std::uint8_t              unk68[0x8];                 // 68
		float                     lastScaledTime;             // 70
		float                     fracParticle;               // 74
		bool                      lastActive;                 // 78
	};
	static_assert(sizeof(NiPSysEmitterCtlr) == 0x80);

	/**
	 * A NiPSysEmitterCtlr of the engine's.
	 */
	class __declspec(novtable) BSPSysMultiTargetEmitterCtlr :
		public NiPSysEmitterCtlr  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysMultiTargetEmitterCtlr };
		static constexpr auto VTABLE{ VTABLE::BSPSysMultiTargetEmitterCtlr };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPSysMultiTargetEmitterCtlr };

		// members
		BSMasterParticleSystem* masterParticleSystem;  // 80
		std::uint16_t           maxEmitters;           // 88
	};
	static_assert(sizeof(BSPSysMultiTargetEmitterCtlr) == 0x90);

	/**
	 * A NiFloatInterpController of the engine's. It adds no fields to NiFloatInterpController.
	 */
	class __declspec(novtable) BSFrustumFOVController :
		public NiFloatInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFrustumFOVController };
		static constexpr auto VTABLE{ VTABLE::BSFrustumFOVController };
	};
	static_assert(sizeof(BSFrustumFOVController) == 0x50);

	/**
	 * A NiSingleInterpController of the engine's. It adds no fields to NiSingleInterpController.
	 */
	class __declspec(novtable) NiBoolInterpController :
		public NiSingleInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoolInterpController };
		static constexpr auto VTABLE{ VTABLE::NiBoolInterpController };
	};
	static_assert(sizeof(NiBoolInterpController) == 0x50);

	/**
	 * A NiPoint3InterpController of the engine's.
	 */
	class __declspec(novtable) NiLightColorController :
		public NiPoint3InterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiLightColorController };
		static constexpr auto VTABLE{ VTABLE::NiLightColorController };

		// members
		std::uint16_t colorFlags;  // 50 - bit 0: the ambient colour, else the diffuse one
	};
	static_assert(sizeof(NiLightColorController) == 0x58);

	/**
	 * A NiFloatInterpController of the engine's. It adds no fields to NiFloatInterpController.
	 */
	class __declspec(novtable) NiLightDimmerController :
		public NiFloatInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiLightDimmerController };
		static constexpr auto VTABLE{ VTABLE::NiLightDimmerController };
	};
	static_assert(sizeof(NiLightDimmerController) == 0x50);

	/**
	 * A NiFloatInterpController of the engine's. It adds no fields to NiFloatInterpController.
	 */
	class __declspec(novtable) NiLightRadiusController :
		public NiFloatInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiLightRadiusController };
		static constexpr auto VTABLE{ VTABLE::NiLightRadiusController };
	};
	static_assert(sizeof(NiLightRadiusController) == 0x50);

	/**
	 * A NiBoolInterpController of the engine's. It adds no fields to NiBoolInterpController.
	 */
	class __declspec(novtable) NiVisController :
		public NiBoolInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiVisController };
		static constexpr auto VTABLE{ VTABLE::NiVisController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiVisController };
	};
	static_assert(sizeof(NiVisController) == 0x50);

	/**
	 * A NiSingleInterpController of the engine's.
	 */
	class __declspec(novtable) NiExtraDataController :
		public NiSingleInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiExtraDataController };
		static constexpr auto VTABLE{ VTABLE::NiExtraDataController };

		// members
		BSFixedString          extraDataName;  // 50
		NiPointer<NiExtraData> extraData;      // 58
	};
	static_assert(sizeof(NiExtraDataController) == 0x60);

	/**
	 * A NiExtraDataController of the engine's. It adds no fields to NiExtraDataController.
	 */
	class __declspec(novtable) NiColorExtraDataController :
		public NiExtraDataController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiColorExtraDataController };
		static constexpr auto VTABLE{ VTABLE::NiColorExtraDataController };
	};
	static_assert(sizeof(NiColorExtraDataController) == 0x60);

	/**
	 * A NiExtraDataController of the engine's. It adds no fields to NiExtraDataController.
	 */
	class __declspec(novtable) NiFloatExtraDataController :
		public NiExtraDataController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatExtraDataController };
		static constexpr auto VTABLE{ VTABLE::NiFloatExtraDataController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiFloatExtraDataController };
	};
	static_assert(sizeof(NiFloatExtraDataController) == 0x60);

	/**
	 * A NiExtraDataController of the engine's.
	 */
	class __declspec(novtable) NiFloatsExtraDataController :
		public NiExtraDataController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatsExtraDataController };
		static constexpr auto VTABLE{ VTABLE::NiFloatsExtraDataController };

		// members
		std::int32_t  floatsExtraDataIndex;  // 60
		BSFixedString ctlrID;                // 68
	};
	static_assert(sizeof(NiFloatsExtraDataController) == 0x70);

	/**
	 * A NiExtraDataController of the engine's.
	 */
	class __declspec(novtable) NiFloatsExtraDataPoint3Controller :
		public NiExtraDataController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatsExtraDataPoint3Controller };
		static constexpr auto VTABLE{ VTABLE::NiFloatsExtraDataPoint3Controller };

		// members
		std::int32_t  floatsExtraDataIndex;  // 60
		BSFixedString ctlrID;                // 68
	};
	static_assert(sizeof(NiFloatsExtraDataPoint3Controller) == 0x70);

	/**
	 * A NiSingleInterpController of the engine's. It adds no fields to NiSingleInterpController.
	 */
	class __declspec(novtable) NiTransformController :
		public NiSingleInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTransformController };
		static constexpr auto VTABLE{ VTABLE::NiTransformController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiTransformController };
	};
	static_assert(sizeof(NiTransformController) == 0x50);

	/**
	 * A NiInterpController of the engine's.
	 */
	class __declspec(novtable) BSMultiTargetTreadTransfController :
		public NiInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiTargetTreadTransfController };
		static constexpr auto VTABLE{ VTABLE::BSMultiTargetTreadTransfController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiTargetTreadTransfController };

		// members
		BSBlendTreadTransfInterpolator* blendInterps;  // 48 - numInterps of them
		std::uint16_t                   numInterps;    // 50
		void**                          links;         // 58 - numLinks of them
		std::uint16_t                   numLinks;      // 60
	};
	static_assert(sizeof(BSMultiTargetTreadTransfController) == 0x68);

	/**
	 * A NiInterpController of the engine's.
	 */
	class __declspec(novtable) NiMultiTargetTransformController :
		public NiInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiMultiTargetTransformController };
		static constexpr auto VTABLE{ VTABLE::NiMultiTargetTransformController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiMultiTargetTransformController };

		// members
		NiBlendTransformInterpolator* blendInterps;  // 48 - numInterps of them
		NiAVObject**                  targets;       // 50
		std::uint16_t                 numInterps;    // 58
	};
	static_assert(sizeof(NiMultiTargetTransformController) == 0x60);

	/**
	 * A NiTimeController of the engine's.
	 */
	class __declspec(novtable) BSLagBoneController :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLagBoneController };
		static constexpr auto VTABLE{ VTABLE::BSLagBoneController };

		// members
		NiQuaternion localRotation;  // 48 - the node's own, which it goes back to
		NiPoint3     localPosition;  // 58
		float        linVelocity;    // 64
		float        rotVelocity;    // 68
		float        maxDistance;    // 6C
	};
	static_assert(sizeof(BSLagBoneController) == 0x70);

	/**
	 * A NiTimeController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPlayerDistanceCheckController :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPlayerDistanceCheckController };
		static constexpr auto VTABLE{ VTABLE::BSPlayerDistanceCheckController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPlayerDistanceCheckController };

		using Callback = void(NiAVObject* a_target, std::int32_t a_index, bool a_closer);

		// members
		float     checkDistances[2];  // 48
		float     lastDistance;       // 50
		Callback* callback;           // 58 - told which of checkDistances the player has just passed, and whether towards the target
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		float     delay;  // VR 60 - while quest is past stage 530 and before 600, the callback waits until this is 5 seconds
		TESQuest* quest;  // VR 68 - form 1ED86, looked up at the first update
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSPlayerDistanceCheckController) == 0x70);
#else
	static_assert(sizeof(BSPlayerDistanceCheckController) == 0x60);
#endif

	/**
	 * Takes a node's scale from one value to another until endTime.
	 */
	class __declspec(novtable) BSSimpleScaleController :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSimpleScaleController };
		static constexpr auto VTABLE{ VTABLE::BSSimpleScaleController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSSimpleScaleController };

		// members
		float startScale;  // 48
		float endScale;    // 4C
		float endTime;     // 50
	};
	static_assert(sizeof(BSSimpleScaleController) == 0x58);

	/**
	 * A NiTimeController of the engine's.
	 */
	class __declspec(novtable) NiFloatController :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatController };
		static constexpr auto VTABLE{ VTABLE::NiFloatController };

		// members
		std::uint32_t          lastIdx;    // 48
		NiPointer<NiFloatData> floatData;  // 50
	};
	static_assert(sizeof(NiFloatController) == 0x58);

	/**
	 * A NiTimeController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiKeyframeManager :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiKeyframeManager };
		static constexpr auto VTABLE{ VTABLE::NiKeyframeManager };

		// members
		std::uint8_t unk48[0x28];  // 48
	};
	static_assert(sizeof(NiKeyframeManager) == 0x70);

	/**
	 * A NiTimeController of the engine's.
	 */
	class __declspec(novtable) NiLookAtController :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiLookAtController };
		static constexpr auto VTABLE{ VTABLE::NiLookAtController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiLookAtController };

		// members
		std::uint16_t lookAtFlags;  // 48
		NiAVObject*   lookAt;       // 50
	};
	static_assert(sizeof(NiLookAtController) == 0x58);

	/**
	 * A NiTimeController of the engine's.
	 */
	class __declspec(novtable) NiPSysResetOnLoopCtlr :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysResetOnLoopCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysResetOnLoopCtlr };

		// members
		float lastScaledTime;  // 48 - the system is reset when the scaled time goes back
	};
	static_assert(sizeof(NiPSysResetOnLoopCtlr) == 0x50);

	/**
	 * A NiTimeController of the engine's. It adds no fields to NiTimeController.
	 */
	class __declspec(novtable) NiPSysUpdateCtlr :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysUpdateCtlr };
		static constexpr auto VTABLE{ VTABLE::NiPSysUpdateCtlr };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysUpdateCtlr };
	};
	static_assert(sizeof(NiPSysUpdateCtlr) == 0x48);

	/**
	 * A NiTimeController of the engine's.
	 */
	class __declspec(novtable) NiPathController :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPathController };
		static constexpr auto VTABLE{ VTABLE::NiPathController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPathController };

		// members
		std::uint16_t          pathFlags;      // 48
		std::uint32_t          lastPathIdx;    // 4C
		std::uint32_t          lastPctIdx;     // 50
		NiPointer<NiPosData>   pathData;       // 58
		NiPointer<NiFloatData> pctData;        // 60
		float*                 partialLength;  // 68
		float                  totalLength;    // 70
		float                  maxBankAngle;   // 74
		float                  smoothing;      // 78
		std::int16_t           followAxis;     // 7C
		float                  maxCurvature;   // 80
		std::int32_t           bankDir;        // 84
	};
	static_assert(sizeof(NiPathController) == 0x88);

	/**
	 * A NiFloatController of the engine's. It adds no fields to NiFloatController.
	 */
	class __declspec(novtable) NiRollController :
		public NiFloatController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiRollController };
		static constexpr auto VTABLE{ VTABLE::NiRollController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiRollController };
	};
	static_assert(sizeof(NiRollController) == 0x58);

	/**
	 * A NiTimeController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDoorHavokController :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDoorHavokController };
		static constexpr auto VTABLE{ VTABLE::BSDoorHavokController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSDoorHavokController };

		// members
		std::uint8_t unk48[0x8];  // 48
	};
	static_assert(sizeof(BSDoorHavokController) == 0x50);

	/**
	 * A NiFloatInterpController of the engine's. It adds no fields to NiFloatInterpController.
	 */
	class __declspec(novtable) BSNiAlphaPropertyTestRefController :
		public NiFloatInterpController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNiAlphaPropertyTestRefController };
		static constexpr auto VTABLE{ VTABLE::BSNiAlphaPropertyTestRefController };
	};
	static_assert(sizeof(BSNiAlphaPropertyTestRefController) == 0x50);

	/**
	 * The controller that keeps an attached reference's 3D on its parent's node (TESObjectREFR::AttachToParentRef3D).
	 */
	class __declspec(novtable) BSAttachRefController :
		public NiTimeController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAttachRefController };
		static constexpr auto VTABLE{ VTABLE::BSAttachRefController };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSAttachRefController };

		// members
		// RENAMED: parentRef and parentNode were unk48's last 0x10 bytes.
		std::uint16_t            attachFlags;  // 48
		NiTransform              offset;       // 50
		NiPointer<TESObjectREFR> parentRef;    // 90
		NiPointer<NiAVObject>    parentNode;   // 98
	};
	static_assert(offsetof(BSAttachRefController, parentRef) == 0x90);
	static_assert(sizeof(BSAttachRefController) == 0xA0);

	namespace TESObjectREFRSync
	{
		/**
		 * A NiTimeController of the engine's.
		 */
		class __declspec(novtable) REFRSyncController :
			public NiTimeController  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::TESObjectREFRSync__REFRSyncController };
			static constexpr auto VTABLE{ VTABLE::TESObjectREFRSync__REFRSyncController };

			// members
			ObjectRefHandle                 targetRef;        // 48
			ObjectRefHandle                 sourceRef;        // 4C
			NiPointer<NiAVObject>           sourceObject;     // 50 - the target follows it where source is null
			NiPointer<bhkNPCollisionObject> source;           // 58 - the body the target follows
			NiTransform                     extraTransform;   // 60
			bool                            syncTranslation;  // A0 - else the rotation only
		};
		static_assert(sizeof(REFRSyncController) == 0xB0);
	}
}
