#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) IFadeDoneCallback :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IFadeDoneCallback };
		static constexpr auto VTABLE{ VTABLE::IFadeDoneCallback };

		// add
		virtual ~IFadeDoneCallback();   // 00
		virtual void OnFadeComplete();  // 01 - PDB: ScopeMenuUtil::FadeCallback::OnFadeComplete(void)

		// members
		std::uint8_t unk0C[0x4];  // 0C
	};
	static_assert(sizeof(IFadeDoneCallback) == 0x10);

	namespace ScopeMenuUtil
	{
		/**
		 * A IFadeDoneCallback of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) FadeCallback :
			public IFadeDoneCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ScopeMenuUtil__FadeCallback };
			static constexpr auto VTABLE{ VTABLE::ScopeMenuUtil__FadeCallback };

			// members
			std::uint8_t unk10[0x18];  // 10
		};
		static_assert(sizeof(FadeCallback) == 0x28);
	}
}
