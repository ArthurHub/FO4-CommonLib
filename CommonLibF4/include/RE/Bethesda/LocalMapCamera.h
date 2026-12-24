#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/TESCamera.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiCamera;

	/**
	 * The camera the local map renders through, built in place in the local map's renderer. 0x68 on every runtime: its
	 * constructor (1.10.163 575728, VR 0x1E8170) writes to 0x64, 1.10.984/1.11.240 free it with 0x68 (sized delete).
	 */
	class __declspec(novtable) LocalMapCamera :
		public TESCamera  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LocalMapCamera };
		static constexpr auto VTABLE{ VTABLE::LocalMapCamera };

		/**
		 * The local map camera's only state, made and set by LocalMapCamera's constructor (allocated 0x50 on every
		 * runtime).
		 */
		class __declspec(novtable) DefaultState :
			public TESCameraState  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LocalMapCamera__DefaultState };
			static constexpr auto VTABLE{ VTABLE::LocalMapCamera__DefaultState };

			// members
			NiPoint3      unk28;  // 28 - the constructor sets both points to the same three globals as LocalMapCamera's
			NiPoint3      unk34;  // 34
			float         unk40;  // 40 - 1.0 from the constructor
			float         unk44;  // 44
			std::uint32_t unk48;  // 48
		};
		static_assert(sizeof(DefaultState) == 0x50);

		// members
		NiPoint3                      unk38;         // 38
		NiPoint3                      unk44;         // 44
		BSTSmartPointer<DefaultState> defaultState;  // 50
		NiPointer<NiCamera>           camera;        // 58 - the NiCamera the constructor makes
		float                         zRotation;     // 60 - SetZRotation (1.10.163 972949) takes it
	};
	static_assert(sizeof(LocalMapCamera) == 0x68);
}
