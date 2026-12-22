#pragma once

namespace RE
{
	namespace BSResource
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) ArchiveFoundStreamCB
		{
		public:
			static constexpr auto RTTI{ RTTI::BSResource__ArchiveFoundStreamCB };
			static constexpr auto VTABLE{ VTABLE::BSResource__ArchiveFoundStreamCB };

			// add
			virtual ~ArchiveFoundStreamCB();  // 00
			virtual void Unk_01();            // 01
		};
		static_assert(sizeof(ArchiveFoundStreamCB) == 0x8);
	}
}
