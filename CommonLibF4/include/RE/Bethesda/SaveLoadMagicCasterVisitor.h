#pragma once

namespace RE
{
	class Actor;
	class BGSLoadFormBuffer;
	class BGSSaveFormBuffer;

	/**
	 * Visits an actor's magic casters, one for each MagicSystem::CastingSource, when a save writes or reads the actor.
	 */
	class __declspec(novtable) SaveLoadMagicCasterVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::SaveLoadMagicCasterVisitor };
		static constexpr auto VTABLE{ VTABLE::SaveLoadMagicCasterVisitor };

		// add
		virtual ~SaveLoadMagicCasterVisitor();                         // 00
		virtual bool operator()(MagicSystem::CastingSource a_source);  // 01

		// members
		Actor*       actor;       // 08
		std::uint8_t casterMask;  // 10 - a bit for each source that has a caster
	};
	static_assert(sizeof(SaveLoadMagicCasterVisitor) == 0x18);

	/**
	 * A SaveLoadMagicCasterVisitor of the engine's, 0x20 with the same offsets and size on all four runtimes.
	 */
	class __declspec(novtable) LoadGameMagicCasterVisitor :
		public SaveLoadMagicCasterVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadGameMagicCasterVisitor };
		static constexpr auto VTABLE{ VTABLE::LoadGameMagicCasterVisitor };

		// members
		BGSLoadFormBuffer* buffer;  // 18
	};
	static_assert(sizeof(LoadGameMagicCasterVisitor) == 0x20);

	/**
	 * A SaveLoadMagicCasterVisitor of the engine's, 0x28 with the same offsets and size on all four runtimes.
	 */
	class __declspec(novtable) SaveGameMagicCasterVisitor :
		public SaveLoadMagicCasterVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SaveGameMagicCasterVisitor };
		static constexpr auto VTABLE{ VTABLE::SaveGameMagicCasterVisitor };

		// members
		BGSSaveFormBuffer* buffer;     // 18
		bool               fillsMask;  // 20 - true while casterMask is made, false while the casters are saved
	};
	static_assert(sizeof(SaveGameMagicCasterVisitor) == 0x28);

	/**
	 * A SaveLoadMagicCasterVisitor of the engine's.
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
	};
	static_assert(sizeof(RevertSelectedSpellFunctor) == 0x18);
}
