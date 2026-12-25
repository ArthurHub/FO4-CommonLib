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
			static REL::Relocation<BSTreeManager**> singleton{ REL::RelocationID(328972, 2689029, 328972, 4796315) };  // VR: tested
			return *singleton;
		}

		/**
		 * Sets treesEnabled, as the console's ToggleTrees does. It hides no tree: see there.
		 */
		void SetTreesEnabled(bool a_enabled)
		{
			using func_t = decltype(&BSTreeManager::SetTreesEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(957167, 2209609) };  // VR: tested
			return func(this, a_enabled);
		}

		// members (the same on every runtime)
		std::uint8_t unk00;  // 00
		// Whether the manager works: takes in the trees that load (BSTreeNode, BSLeafAnimNode) and updates them each frame
		// (the near ones, the leaves in the wind). Off, the trees stay drawn as they are. bEnableTrees:Trees at start.
		bool treesEnabled;  // 01
	};
	static_assert(offsetof(BSTreeManager, treesEnabled) == 0x1);
}
