#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) IPathingNodeGenerator
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathingNodeGenerator };
		static constexpr auto VTABLE{ VTABLE::IPathingNodeGenerator };

		// add
		virtual ~IPathingNodeGenerator();  // 00
		virtual void Unk_01();             // 01 - IPathingNodeGenerator::AddPathingNode
		virtual void Unk_02();             // 02
		virtual void Unk_03();             // 03

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(IPathingNodeGenerator) == 0x10);

	/**
	 * A IPathingNodeGenerator of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) GroundPathPathingNodeGenerator :
		public IPathingNodeGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GroundPathPathingNodeGenerator };
		static constexpr auto VTABLE{ VTABLE::GroundPathPathingNodeGenerator };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(GroundPathPathingNodeGenerator) == 0x28);

	/**
	 * A IPathingNodeGenerator of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) WaterPathPathingNodeGenerator :
		public IPathingNodeGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WaterPathPathingNodeGenerator };
		static constexpr auto VTABLE{ VTABLE::WaterPathPathingNodeGenerator };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(WaterPathPathingNodeGenerator) == 0x38);
}
