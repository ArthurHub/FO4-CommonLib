#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/Bethesda/PipboyValue.h"

namespace RE
{
	class PipboyThrottleManager;

	class PipboyDataGroup :
		public BSTEventSource<PipboyValueChangedEvent>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyDataGroup };
		static constexpr auto VTABLE{ VTABLE::PipboyDataGroup };

		virtual ~PipboyDataGroup();  // 00

		// add
		virtual void Populate(bool a_arg1) = 0;  // 01
		virtual void DoClearData() = 0;          // 02
		virtual void DoClearSink() = 0;          // 03

		void LockDataGroup()
		{
			using func_t = decltype(&PipboyDataGroup::LockDataGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(287528, 2225147) };  // VR: checked
			return func(this);
		}

		void UnlockDataGroup()
		{
			using func_t = decltype(&PipboyDataGroup::UnlockDataGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(1165260, 2225148) };  // VR: checked
			return func(this);
		}

		// members
		REX::W32::CRITICAL_SECTION pipboyDataMutex;  // 60
		PipboyThrottleManager*     throttleManager;  // 88
		PipboyValue*               rootValue;        // 90
	};
	static_assert(sizeof(PipboyDataGroup) == 0x98);
}
