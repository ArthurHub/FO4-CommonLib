#pragma once

namespace RE
{
	/**
	 * A class of the engine's. It takes 0x18 bytes on every version, not the 8 declared: the actor is at 08 and a mask of its
	 * casters in the byte at 10. A class a mod derives from it must leave both alone.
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

	/**
	 * A SaveLoadMagicCasterVisitor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) RevertSelectedSpellFunctor :
		public SaveLoadMagicCasterVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RevertSelectedSpellFunctor };
		static constexpr auto VTABLE{ VTABLE::RevertSelectedSpellFunctor };

		// override (SaveLoadMagicCasterVisitor)
		~RevertSelectedSpellFunctor() override;                         // 00
		bool operator()(MagicSystem::CastingSource a_source) override;  // 01

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(RevertSelectedSpellFunctor) == 0x18);
}
