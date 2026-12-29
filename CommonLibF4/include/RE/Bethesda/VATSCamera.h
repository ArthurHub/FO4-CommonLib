#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class Actor;
	class NiAVObject;
	class NiNode;
	class TESObjectREFR;

	namespace VATSCamera
	{
		class ModifierBase;

		/**
		 * Where a VATS camera is and what it sees.
		 */
		struct StateOutput
		{
		public:
			// members
			NiMatrix3 rotation;     // 00
			NiPoint3  translation;  // 30
			float     fov;          // 3C
		};
		static_assert(sizeof(StateOutput) == 0x40);

		/**
		 * A value that is pulled to where it should be as by a spring.
		 */
		template <class T>
		struct SpringData
		{
		public:
			// members
			T     value;  // 00
			T     velocity;
			float response;  // how hard it is pulled
		};

		/**
		 * A state of a VATS camera: its modifiers make the camera's place each frame, one after another.
		 */
		class __declspec(novtable) BaseState
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSCamera__BaseState };
			static constexpr auto VTABLE{ VTABLE::VATSCamera__BaseState };

			// add
			virtual ~BaseState();      // 00
			virtual void PreUpdate();  // 01 - PDB: VATSCamera::LookAtCameraState::PreUpdate(VATSCamera::StateOutput&,float)
			virtual void Unk_02();     // 02
			virtual void Unk_03();     // 03

			// members
			BSTArray<ModifierBase*> modifiers;  // 08 - members of the state itself
		};
		static_assert(sizeof(BaseState) == 0x20);

		/**
		 * The camera of the VATS menu. Its size isn't known, so don't make one.
		 */
		class BaseCamera
		{
		public:
			/**
			 * Moves the camera on by a_delta seconds, on the way to its state as long as that takes. The name is ours.
			 */
			void Update(float a_delta)
			{
				using func_t = decltype(&BaseCamera::Update);
				static REL::Relocation<func_t> func{ REL::VariantID(1013966, 2214907, 0x82E0A0) };  // VR: checked
				return func(this, a_delta);
			}

			// members
			StateOutput       current;     // 00
			StateOutput       previous;    // 40 - from the last state, to move on from
			BaseState*        state;       // 80 - null while it is off
			void*             unk88;       // 88 - an object whose first virtual Update calls when the way to the state ends
			NiPointer<NiNode> root;        // 90
			float             duration;    // 98 - of the way from the last state to this one, in seconds
			float             elapsed;     // 9C
			bool              movesRoot;   // A0 - whether Update moves root and sets the camera's field of view; true at first
			bool              isNewState;  // A1 - from a change of the state to the next Update
		};
	}

	namespace VATSCamera
	{
		/**
		 * Keeps the camera on a target. The engine allocates it together with another object (0x250, that one at +0x140).
		 */
		class __declspec(novtable) LookAtCameraState :
			public VATSCamera::BaseState  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSCamera__LookAtCameraState };
			static constexpr auto VTABLE{ VTABLE::VATSCamera__LookAtCameraState };

			// members
			NiPointer<TESObjectREFR>  lookAtTarget;          // 20
			NiPointer<NiAVObject>     lookAtPart;            // 28 - instead of a target
			SpringData<NiPoint3>      rotationSpring;        // 30 - angles
			float                     rotationTime;          // 4C
			SpringData<float>         fovSpring;             // 50
			float                     fovTime;               // 5C
			NiPointer<TESObjectREFR>* lookAtRefrTarget;      // 60 - from here to 70: what the target's modifier works with, all in this object
			SpringData<NiPoint3>*     lookAtRefrPosition;    // 68
			SpringData<float>*        lookAtRefrExtent;      // 70
			float                     transitionTime;        // 78
			std::uint32_t             pad7C;                 // 7C
			StateOutput               savedOutput;           // 80 - what the state starts from
			SpringData<NiPoint3>      targetPositionSpring;  // C0 - the middle of the target
			SpringData<float>         targetExtentSpring;    // DC - the target's radius
			std::uint8_t              modifierData[0x58];    // E8 - the state's five modifiers, a vtable and a pointer each
		};
		static_assert(sizeof(LookAtCameraState) == 0x140);
	}

	namespace VATSCamera
	{
		/**
		 * One step in making a camera's place. The engine's have a pointer to their data at 08.
		 */
		class __declspec(novtable) ModifierBase
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSCamera__ModifierBase };
			static constexpr auto VTABLE{ VTABLE::VATSCamera__ModifierBase };

			// add
			virtual void Unk_00();  // 00
		};
		static_assert(sizeof(ModifierBase) == 0x8);
	}

	namespace VATSCamera
	{
		/**
		 * Leaves the camera where it was put.
		 */
		class __declspec(novtable) StationaryCameraState :
			public VATSCamera::BaseState  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSCamera__StationaryCameraState };
			static constexpr auto VTABLE{ VTABLE::VATSCamera__StationaryCameraState };

			// members
			StateOutput  stateData;           // 20
			std::uint8_t modifierData[0x10];  // 60 - the state's modifier, a vtable and a pointer
		};
		static_assert(sizeof(StationaryCameraState) == 0x70);
	}

	namespace VATSCamera
	{
		/**
		 * Looks the way an actor looks.
		 */
		class __declspec(novtable) ActorLookCameraState :
			public VATSCamera::BaseState  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSCamera__ActorLookCameraState };
			static constexpr auto VTABLE{ VTABLE::VATSCamera__ActorLookCameraState };

			// override (VATSCamera::BaseState)
			~ActorLookCameraState() override;  // 00
			void PreUpdate() override;         // 01

			// members
			StateOutput      savedOutput;         // 20
			NiPoint3         actorAngles;         // 60
			NiPointer<Actor> actor;               // 70
			std::uint8_t     modifierData[0x28];  // 78 - the state's two modifiers, a vtable and a pointer each
		};
		static_assert(sizeof(ActorLookCameraState) == 0xA0);
	}
}
