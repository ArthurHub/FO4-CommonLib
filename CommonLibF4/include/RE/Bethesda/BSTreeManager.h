#pragma once

namespace RE
{
	/**
	 * The engine's trees: one object, made at start-up. Only the first two bytes are known, so the class can't be made or
	 * copied here, and has no size check.
	 */
	class BSTreeManager
	{
	public:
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

		BSTreeManager() = delete;
		BSTreeManager(const BSTreeManager&) = delete;
		BSTreeManager& operator=(const BSTreeManager&) = delete;

		/**
		 * Null until the start-up makes it.
		 */
		[[nodiscard]] static BSTreeManager* GetSingleton()
		{
			static REL::Relocation<BSTreeManager**> singleton{ REL::RelocationID(328972, 2689029, 328972, 4796315) };  // VR: checked
			return *singleton;
		}

		/**
		 * Sets treesEnabled, as the console's ToggleTrees does.
		 */
		void SetTreesEnabled(bool a_enabled)
		{
			using func_t = decltype(&BSTreeManager::SetTreesEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(957167, 2209609) };  // VR: checked
			return func(this, a_enabled);
		}

		// members (the same on every runtime)
		std::uint8_t unk00;         // 00
		bool         treesEnabled;  // 01 - false: every tree is culled; bEnableTrees:Trees at start
	};
	static_assert(offsetof(BSTreeManager, treesEnabled) == 0x1);
}
