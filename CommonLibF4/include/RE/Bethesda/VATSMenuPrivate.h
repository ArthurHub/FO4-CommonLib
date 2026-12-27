#pragma once

#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/Bethesda/SWFToCodeFunctionHandler.h"

namespace RE
{
	struct WeaponFiredEvent;

	namespace VATSMenuPrivate
	{
		/**
		 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) VatsMenuObj :
			public BSGFxShaderFXTarget,                    // 00
			public BSInputEventUser,                       // B0
			public BSTEventSink<WeaponFiredEvent>,         // C0
			public BSTEventSink<TESContainerChangedEvent>  // C8
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSMenuPrivate__VatsMenuObj };
			static constexpr auto VTABLE{ VTABLE::VATSMenuPrivate__VatsMenuObj };

			class FXPartInfo;

			// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			std::uint8_t unkD0[0x13E8];  // VR D0
#else
			std::uint8_t unkD0[0x1510];  // D0
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(VatsMenuObj) == 0x14B8);
#else
		static_assert(sizeof(VatsMenuObj) == 0x15E0);
#endif

		/**
		 * Whether V.A.T.S. can target the reference now; false for an empty handle or one without 3D.
		 */
		[[nodiscard]] inline bool IsValidVATSTarget(const ObjectRefHandle& a_ref, bool a_unk2)
		{
			using func_t = bool (*)(const ObjectRefHandle&, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(989489, 2224730) };  // VR: tested
			return func(a_ref, a_unk2);
		}

		/**
		 * Whether V.A.T.S. can target the actor now.
		 */
		[[nodiscard]] inline bool IsValidVATSTarget(const ActorHandle& a_actor, bool a_unk2)
		{
			using func_t = bool (*)(const ActorHandle&, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(391948, 2224729) };  // VR: tested
			return func(a_actor, a_unk2);
		}
	}

	namespace VATSMenuPrivate
	{
		/**
		 * What the VATS menu's movie calls: SelectPart, QueueAction, StartPlayback, CycleTarget, ExecuteCritical,
		 * CancelPlayback.
		 */
		class __declspec(novtable) ASFunctionHandler :
			public SWFToCodeFunctionHandler  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSMenuPrivate__ASFunctionHandler };
			static constexpr auto VTABLE{ VTABLE::VATSMenuPrivate__ASFunctionHandler };

			// override (SWFToCodeFunctionHandler)
			~ASFunctionHandler() override;           // 00
			void Call(const Params&) override;       // 01
			void MapCodeObjectFunctions() override;  // 02

			// members
			VatsMenuObj* menu;  // 10 - the menu it calls
		};
		static_assert(sizeof(ASFunctionHandler) == 0x18);

		/**
		 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped. VR does not have it.
		 */
		class __declspec(novtable) VatsMenuObj::FXPartInfo :
			public BSGFxShaderFXTarget  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSMenuPrivate__VatsMenuObj__FXPartInfo };
			static constexpr auto VTABLE{ VTABLE::VATSMenuPrivate__VatsMenuObj__FXPartInfo };

			// members
			std::uint8_t unkB0[0x168];  // B0
		};
		static_assert(sizeof(VatsMenuObj::FXPartInfo) == 0x218);
	}
}
