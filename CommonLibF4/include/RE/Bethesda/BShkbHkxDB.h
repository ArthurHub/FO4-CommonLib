#pragma once

#include "RE/Havok/hkLoader.h"

namespace RE
{
	class hkRootLevelContainer;

	// The data of an animation resource (the clip's file, a behavior project), one class per kind.
	class __declspec(novtable) BSAnimationDBData
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAnimationDBData };
		static constexpr auto VTABLE{ VTABLE::BSAnimationDBData };

		virtual ~BSAnimationDBData() = default;  // 00
	};
	static_assert(sizeof(BSAnimationDBData) == 0x8);

	namespace BShkbHkxDB
	{
		// The data of a loaded .hkx file. An animation resource points at its BSAnimationDBData part (+0x20), so
		// check the kind with BShkbHkxDBUtils::IsHkxDerivativeDBData before casting down.
		class __declspec(novtable) hkxDBData :
			public hkLoader,          // 00
			public BSAnimationDBData  // 20
		{
		public:
			static constexpr auto RTTI{ RTTI::BShkbHkxDB__hkxDBData };
			static constexpr auto VTABLE{ VTABLE::BShkbHkxDB__hkxDBData };

			// members
			hkRootLevelContainer* rootLevelContainer;  // 28: the file's contents, which the engine's clip lookup reads
		};
		static_assert(sizeof(hkxDBData) == 0x30);
	}

	namespace BShkbHkxDBUtils
	{
		// Whether the data is one of the two .hkx kinds (hkxDBData or ProjectDBData), whose file contents the engine
		// reads at hkxDBData::rootLevelContainer.
		[[nodiscard]] inline bool IsHkxDerivativeDBData(BSAnimationDBData& a_data)
		{
			using func_t = decltype(&IsHkxDerivativeDBData);
			static REL::Relocation<func_t> func{ REL::RelocationID(866220, 2256545) };  // VR: checked
			return func(a_data);
		}
	}
}
