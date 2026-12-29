#pragma once

#include "RE/Bethesda/BSQueuedResourceCollectionBase.h"
#include "RE/Bethesda/BSResource.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTexture.h"

namespace RE
{
	struct BSTextureDB
	{
	public:
		class QueuedHandles;
		class QueuedHandlesWithCallback;
		struct DBTraits
		{
		public:
			using U_Type = NiPointer<NiTexture>;

			// how large the database is: the loads its streamer holds, and the queues of its releases
			static constexpr std::uint32_t kMaxRequests = 1024;
			static constexpr std::uint32_t kReleaseBuckets = 64;

			struct ArgsType
			{
			public:
				// members
				std::uint32_t loadLevel;         // 00
				bool          isCubeMap;         // 04
				bool          replicateCubeMap;  // 05
				bool          isDDX;             // 06
				bool          isSRGB;            // 07
				bool          allowDegrade;      // 08
			};
			static_assert(sizeof(ArgsType) == 0x0C);

			static BSResource::EntryDB<BSTextureDB::DBTraits>* GetSingleton()
			{
				static REL::Relocation<BSResource::EntryDB<BSTextureDB::DBTraits>**> singleton{ REL::RelocationID(1126862, 2689016, 1126862, 4796306) };  // VR: tested
				return *singleton;
			}
		};
		static_assert(std::is_empty_v<DBTraits>);

		// the lock of the streamer's order and the end of the database, as the four exes have them
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(offsetof(BSResource::EntryDB<DBTraits>, streamer.schedProtect) == 0x22400);
		static_assert(sizeof(BSResource::EntryDB<DBTraits>) == 0x22C00);
#else
		static_assert(offsetof(BSResource::EntryDB<DBTraits>, streamer.schedProtect) == 0x22600);
		static_assert(sizeof(BSResource::EntryDB<DBTraits>) == 0x22E00);
#endif

		/**
		 * Releases the texture database's textures no one holds; a_all runs every pass of it, else one.
		 */
		static void PurgeUnusedTextures(bool a_all)
		{
			using func_t = decltype(&BSTextureDB::PurgeUnusedTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(1483200, 2274888) };  // VR: tested
			return func(a_all);
		}

		/**
		 * Empties the texture database's release queue, as the memory manager does when memory runs short; a_unk is a
		 * thread-local flag the release steps see.
		 */
		static void CacheClear(bool a_unk)
		{
			using func_t = decltype(&BSTextureDB::CacheClear);
			static REL::Relocation<func_t> func{ REL::RelocationID(778317, 2274889) };  // VR: tested
			return func(a_unk);
		}

		using Handle = BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits>>::CArgs>, BSResource::EntryDB<DBTraits>>;

		/**
		 * Loads the texture at a path now, or takes it from the database. A path with "_e.dd" in it is always a cube map.
		 */
		[[nodiscard]] static BSResource::ErrorCode Demand(const char* a_path, NiPointer<NiTexture>& a_texture, bool a_demand, bool a_isCubeMap, std::uint32_t a_loadLevel, bool a_replicateCubeMap, bool a_isSRGB, bool a_allowDegrade)
		{
			using func_t = decltype(&BSTextureDB::Demand);
			static REL::Relocation<func_t> func{ REL::RelocationID(1118864, 2274877) };  // VR: tested
			return func(a_path, a_texture, a_demand, a_isCubeMap, a_loadLevel, a_replicateCubeMap, a_isSRGB, a_allowDegrade);
		}

		/**
		 * Asks for the texture at a path without waiting for it: a_handle keeps the request, GetTextureFromHandle takes
		 * the texture from it. The game's callers pass true for a_allowSearch.
		 */
		[[nodiscard]] static BSResource::ErrorCode Request(const char* a_path, Handle& a_handle, bool a_allowSearch, bool a_isCubeMap, std::uint32_t a_loadLevel, std::uint32_t a_priority, bool a_replicateCubeMap, bool a_isSRGB, bool a_allowDegrade)
		{
			using func_t = decltype(&BSTextureDB::Request);
			static REL::Relocation<func_t> func{ REL::RelocationID(721878, 2274874) };  // VR: tested
			return func(a_path, a_handle, a_allowSearch, a_isCubeMap, a_loadLevel, a_priority, a_replicateCubeMap, a_isSRGB, a_allowDegrade);
		}

		/**
		 * The texture of a handle that Request filled.
		 */
		static void GetTextureFromHandle(NiPointer<NiTexture>& a_texture, Handle& a_handle)
		{
			using func_t = decltype(&BSTextureDB::GetTextureFromHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(937036, 2274892) };  // VR: tested
			return func(a_texture, a_handle);
		}

		/**
		 * Whether the game has a texture: in its archives, its folders or the texture database. The path is from Data\Textures, with or
		 * without "textures\" before it.
		 */
		[[nodiscard]] static bool TextureExists(const char* a_path)
		{
			using func_t = decltype(&BSTextureDB::TextureExists);
			static REL::Relocation<func_t> func{ REL::VariantID(421736, 2274881, 0x1D17030) };  // VR: tested
			return func(a_path);
		}

		/**
		 * The ID of a texture path in the resource database. False when the path isn't a texture's.
		 */
		[[nodiscard]] static bool GetDBID(const char* a_path, BSResource::ID& a_id)
		{
			using func_t = decltype(&BSTextureDB::GetDBID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1500054, 2274880) };  // VR: tested
			return func(a_path, a_id);
		}
	};

	using TextureDBHandle = BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>;

	/**
	 * A BSQueuedResourceCollection of the engine's. It adds no fields to BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>.
	 */
	class __declspec(novtable) BSTextureDB::QueuedHandles :
		public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTextureDB__QueuedHandles };
		static constexpr auto VTABLE{ VTABLE::BSTextureDB__QueuedHandles };
	};
	static_assert(sizeof(BSTextureDB::QueuedHandles) == 0xD0);

	/**
	 * A BSTextureDB::QueuedHandles of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTextureDB::QueuedHandlesWithCallback :
		public BSTextureDB::QueuedHandles  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTextureDB__QueuedHandlesWithCallback };
		static constexpr auto VTABLE{ VTABLE::BSTextureDB__QueuedHandlesWithCallback };

		// members
		std::uint8_t unkD0[0x10];  // D0
	};
	static_assert(sizeof(BSTextureDB::QueuedHandlesWithCallback) == 0xE0);

	namespace nsInventory3DManager
	{
		/**
		 * A BSQueuedResourceCollection of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) NewInventoryMenuItemMaterialSwapTextureLoadTask :
			public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsInventory3DManager__NewInventoryMenuItemMaterialSwapTextureLoadTask };
			static constexpr auto VTABLE{ VTABLE::nsInventory3DManager__NewInventoryMenuItemMaterialSwapTextureLoadTask };

			// members
			std::uint8_t unkB8[0x20];  // B8
		};
		static_assert(sizeof(NewInventoryMenuItemMaterialSwapTextureLoadTask) == 0xD8);
	}
}
