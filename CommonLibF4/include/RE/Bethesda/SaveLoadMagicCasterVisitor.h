#pragma once

namespace RE
{
	/**
	 * A class of the engine's. 0x8 on 1.10.163 and VR; 0x18 on 1.10.984 and later (its sized delete), so a class a mod
	 * derives from it must not put its own fields at 08 there.
	 */
	class __declspec(novtable) SaveLoadMagicCasterVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::SaveLoadMagicCasterVisitor };
		static constexpr auto VTABLE{ VTABLE::SaveLoadMagicCasterVisitor };

		// add
		virtual ~SaveLoadMagicCasterVisitor();                         // 00
		virtual bool operator()(MagicSystem::CastingSource a_source);  // 01
	};
	static_assert(sizeof(SaveLoadMagicCasterVisitor) == 0x8);

	/**
	 * A SaveLoadMagicCasterVisitor of the engine's, 0x20 with the same offsets and size on all four runtimes. Its fields are not
	 * mapped.
	 */
	class __declspec(novtable) LoadGameMagicCasterVisitor :
		public SaveLoadMagicCasterVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadGameMagicCasterVisitor };
		static constexpr auto VTABLE{ VTABLE::LoadGameMagicCasterVisitor };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(LoadGameMagicCasterVisitor) == 0x20);

	/**
	 * A SaveLoadMagicCasterVisitor of the engine's, 0x28 with the same offsets and size on all four runtimes. Its fields are not
	 * mapped.
	 */
	class __declspec(novtable) SaveGameMagicCasterVisitor :
		public SaveLoadMagicCasterVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SaveGameMagicCasterVisitor };
		static constexpr auto VTABLE{ VTABLE::SaveGameMagicCasterVisitor };

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(SaveGameMagicCasterVisitor) == 0x28);
}
