#pragma once

#include "RE/Bethesda/AnimationSpeedInformation.h"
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
			static REL::Relocation<func_t> func{ REL::RelocationID(866220, 2256545) };  // VR: tested
			return func(a_data);
		}
	}

	/**
	 * A BSAnimationDBData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AnimationStanceDataSingletonDBData :
		public BSAnimationDBData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationStanceDataSingletonDBData };
		static constexpr auto VTABLE{ VTABLE::AnimationStanceDataSingletonDBData };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(AnimationStanceDataSingletonDBData) == 0x10);

	/**
	 * A BSAnimationDBData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) SubgraphAndOffsetDBData :
		public BSAnimationDBData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SubgraphAndOffsetDBData };
		static constexpr auto VTABLE{ VTABLE::SubgraphAndOffsetDBData };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(SubgraphAndOffsetDBData) == 0x10);

	namespace BShkbHkxDB
	{
		/**
		 * A BShkbHkxDB::hkxDBData of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) ProjectDBData :
			public BShkbHkxDB::hkxDBData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BShkbHkxDB__ProjectDBData };
			static constexpr auto VTABLE{ VTABLE::BShkbHkxDB__ProjectDBData };

			// members
			std::uint8_t unk30[0x168];  // 30
		};
		static_assert(sizeof(ProjectDBData) == 0x198);
	}

	/**
	 * A BSAnimationDBData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AnimationSpeedInformationDBData :
		public BSAnimationDBData,         // 00
		public AnimationSpeedInformation  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationSpeedInformationDBData };
		static constexpr auto VTABLE{ VTABLE::AnimationSpeedInformationDBData };

		// members
		std::uint8_t unk38[0x8];  // 38
	};
	static_assert(sizeof(AnimationSpeedInformationDBData) == 0x40);
}
