#pragma once

namespace RE
{
	namespace VATSCamera
	{
		/**
		 * A class of the engine's. Its fields are not mapped.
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
			std::uint8_t unk08[0x18];  // 08
		};
		static_assert(sizeof(BaseState) == 0x20);
	}

	namespace VATSCamera
	{
		/**
		 * A VATSCamera::BaseState of the engine's. Its fields are not mapped. The engine allocates it together with
		 * another object (0x250, that one at +0x140).
		 */
		class __declspec(novtable) LookAtCameraState :
			public VATSCamera::BaseState  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSCamera__LookAtCameraState };
			static constexpr auto VTABLE{ VTABLE::VATSCamera__LookAtCameraState };

			// members
			std::uint8_t unk20[0x120];  // 20
		};
		static_assert(sizeof(LookAtCameraState) == 0x140);
	}

	namespace VATSCamera
	{
		/**
		 * A class of the engine's.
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
		 * A VATSCamera::BaseState of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) StationaryCameraState :
			public VATSCamera::BaseState  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSCamera__StationaryCameraState };
			static constexpr auto VTABLE{ VTABLE::VATSCamera__StationaryCameraState };

			// members
			std::uint8_t unk20[0x50];  // 20
		};
		static_assert(sizeof(StationaryCameraState) == 0x70);
	}

	namespace VATSCamera
	{
		/**
		 * A BaseState of the engine's. Its fields are not mapped.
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
			std::uint8_t unk20[0x80];  // 20
		};
		static_assert(sizeof(ActorLookCameraState) == 0xA0);
	}
}
