#pragma once

namespace RE
{
	namespace BSTreeManager
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) IQueryCullingCamera
		{
		public:
			static constexpr auto RTTI{ RTTI::BSTreeManager__IQueryCullingCamera };
			static constexpr auto VTABLE{ VTABLE::BSTreeManager__IQueryCullingCamera };

			// add
			virtual ~IQueryCullingCamera();  // 00
			virtual void Unk_01();           // 01
		};
		static_assert(sizeof(IQueryCullingCamera) == 0x8);
	}
}
