#pragma once

#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Scaleform/GFx/GFx_Loader.h"

namespace RE
{
	class BSScaleformExternalTexture;

	/**
	 * BSScaleformManager's image creator (its imageLoader): it keeps the game textures that menus can show by name.
	 * MountImage puts a texture in, keyed by the CRC32 of its name; UnmountImage takes it out again.
	 */
	class __declspec(novtable) BSScaleformImageLoader :
		public Scaleform::GFx::ImageCreator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSScaleformImageLoader };
		static constexpr auto VTABLE{ VTABLE::BSScaleformImageLoader };

		// A mounted texture; its fields aren't mapped beyond the first holding a reference.
		struct MountedImage
		{
		public:
			// members
			void*         unk00;  // 00 - a Scaleform object the loader holds a reference to
			std::uint64_t unk08;  // 08
			std::uint64_t unk10;  // 10
		};
		static_assert(sizeof(MountedImage) == 0x18);

		/**
		 * Mounts the external texture's texture under its name (the texture's own, else the external texture's path);
		 * false when it has no name.
		 */
		bool MountImage(BSScaleformExternalTexture& a_texture)
		{
			using func_t = decltype(&BSScaleformImageLoader::MountImage);
			static REL::Relocation<func_t> func{ REL::VariantID(142311, 2295283, 0x236FBE0) };  // VR: tested
			return func(this, a_texture);
		}

		/**
		 * Unmounts the texture MountImage mounted for the external texture (BSScaleformExternalTexture::ReleaseTexture
		 * calls it before letting the texture go).
		 */
		void UnmountImage(BSScaleformExternalTexture& a_texture)
		{
			using func_t = decltype(&BSScaleformImageLoader::UnmountImage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1071763, 2295284) };  // VR: tested
			return func(this, a_texture);
		}

		// members
		BSTHashMap<std::uint32_t, MountedImage> mountedImages;  // 20 - by the CRC32 of the texture's name
	};
	static_assert(sizeof(BSScaleformImageLoader) == 0x50);
}
