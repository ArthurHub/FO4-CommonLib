#pragma once

namespace RE
{
	namespace BSScript
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) ITypeLinkedCallback
		{
		public:
			static constexpr auto RTTI{ RTTI::BSScript__ITypeLinkedCallback };
			static constexpr auto VTABLE{ VTABLE::BSScript__ITypeLinkedCallback };

			// add
			virtual ~ITypeLinkedCallback();  // 00
			virtual void Unk_01();           // 01
		};
		static_assert(sizeof(ITypeLinkedCallback) == 0x8);
	}
}
