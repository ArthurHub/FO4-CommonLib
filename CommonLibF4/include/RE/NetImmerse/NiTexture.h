#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSResourceNiBinaryStream.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	namespace BSResource
	{
		class Stream;
	}

	namespace BSGraphics
	{
		class Texture;
	}

	struct BSTextureArray
	{
		class MasterTexture;
		class StaticTexture;
		class StaticTextureIndexed;
		class Texture;
	};
	static_assert(std::is_empty_v<BSTextureArray>);

	class __declspec(novtable) NiTexture :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTexture };
		static constexpr auto VTABLE{ VTABLE::NiTexture };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiTexture };

		// The game's own function makes a texture with no stream and hands it to the shader resource manager, whose loader
		// reads that stream: it crashes for any path on every runtime (no caller in the game). Load through a stream overload instead.
		static NiTexture* Create(RE::BSFixedString& texturePath, bool isSRGB, bool allowDegrade)
		{
			using func_t = NiTexture* (*)(RE::BSFixedString& texturePath, bool isSRGB, bool allowDegrade);
			static REL::Relocation<func_t> func{ REL::RelocationID(1071950, 2270134) };  // VR: checked
			return func(texturePath, isSRGB, allowDegrade);
		}

		static NiTexture* Create(RE::BSResourceNiBinaryStream* stream, const char* texturePath, bool isDDX, bool isSRGB, bool allowDegrade)
		{
			using func_t = NiTexture* (*)(RE::BSResourceNiBinaryStream* stream, const char* texturePath, bool isDDX, bool isSRGB, bool allowDegrade);
			static REL::Relocation<func_t> func{ REL::VariantID(964969, 2270135, 0x1C243B0) };  // VR: checked
			return func(stream, texturePath, isDDX, isSRGB, allowDegrade);
		}

		static NiTexture* Create(BSTSmartPointer<RE::BSResource::Stream>& stream, const char* texturePath, bool isDDX, bool isSRGB, bool allowDegrade)
		{
			using func_t = NiTexture* (*)(BSTSmartPointer<RE::BSResource::Stream>& stream, const char* texturePath, bool isDDX, bool isSRGB, bool allowDegrade);
			static REL::Relocation<func_t> func{ REL::RelocationID(685580, 2270136) };  // VR: checked
			return func(stream, texturePath, isDDX, isSRGB, allowDegrade);
		}

		// add
		BSTextureArray::Texture* IsBSTextureArray()  // 28
		{
			return REL::RelocateVirtual<decltype(&NiTexture::IsBSTextureArray)>(0x28, 0x2A, this);
		}

		/**
		 * The lowest mip level the renderer's texture loads (byte 0x3C of rendererTexture); 0 without one.
		 */
		[[nodiscard]] std::uint32_t GetMinLOD() const
		{
			using func_t = decltype(&NiTexture::GetMinLOD);
			static REL::Relocation<func_t> func{ REL::RelocationID(602808, 2270145) };  // VR: tested
			return func(this);
		}

		/**
		 * The bytes the renderer's texture takes, from the renderer's texture manager; 0 without one.
		 */
		[[nodiscard]] std::uint32_t GetMemorySize() const
		{
			using func_t = decltype(&NiTexture::GetMemorySize);
			static REL::Relocation<func_t> func{ REL::RelocationID(1508017, 2270140) };  // VR: tested
			return func(this);
		}

		/**
		 * The texture's total size from the renderer's texture manager (on VR the same function as GetMemorySize's);
		 * 0 without a renderer texture.
		 */
		[[nodiscard]] std::uint32_t GetTotalSize() const
		{
			using func_t = decltype(&NiTexture::GetTotalSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(803181, 2270141) };  // VR: tested
			return func(this);
		}

		/**
		 * The name of the texture's pixel format, from a table of the game's. The format is the one of the renderer texture's shader resource
		 * view, which it has to have.
		 */
		[[nodiscard]] const char* GetFormatString() const
		{
			using func_t = decltype(&NiTexture::GetFormatString);
			static REL::Relocation<func_t> func{ REL::RelocationID(98191, 2270142) };  // VR: tested
			return func(this);
		}

		static void SetAllowDegrade(bool a_allow)
		{
			using func_t = decltype(&NiTexture::SetAllowDegrade);
			static REL::Relocation<func_t> func{ REL::RelocationID(948181, 2270148) };
			return func(a_allow);
		}

		/**
		 * A texture named a_name with no renderer texture, its sRGB bit from a_isSRGB; no version reads the third
		 * argument. Its reference count is 0: keep it in a NiPointer.
		 */
		[[nodiscard]] static NiTexture* CreateEmpty(const BSFixedString& a_name, bool a_isSRGB, bool a_unused)
		{
			using func_t = decltype(&NiTexture::CreateEmpty);
			static REL::Relocation<func_t> func{ REL::RelocationID(1255534, 2270138) };  // VR: verified
			return func(a_name, a_isSRGB, a_unused);
		}

		/**
		 * The renderer texture's width, height, mip levels and array size (6 for a cube map), from its
		 * D3D11_TEXTURE2D_DESC; all 0 without a renderer texture.
		 */
		void GetDimensions(std::uint32_t& a_width, std::uint32_t& a_height, std::uint32_t& a_mipLevels, std::uint32_t& a_arraySize) const
		{
			using func_t = decltype(&NiTexture::GetDimensions);
			static REL::Relocation<func_t> func{ REL::RelocationID(1573679, 2270144) };  // VR: tested
			return func(this, a_width, a_height, a_mipLevels, a_arraySize);
		}

		/**
		 * The calling thread's texture load level, which the loaders read.
		 */
		[[nodiscard]] static std::uint32_t QLoadLevel()
		{
			using func_t = decltype(&NiTexture::QLoadLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1214492, 2270147) };  // VR: tested
			return func();
		}

		/**
		 * Sets the calling thread's texture load level.
		 */
		static void SetLoadLevel(std::uint32_t a_level)
		{
			using func_t = decltype(&NiTexture::SetLoadLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1480582, 2270146) };  // VR: tested
			return func(a_level);
		}

		[[nodiscard]] std::string_view GetName() const { return name; }

		/**
		 * Makes a texture whose mips are read as they are needed; the renderer gets the first two arguments. a_isSRGB
		 * says that its colors are gamma encoded, a_allowDegrade that it may lose mips, a_isDDXHint what the file is
		 * when there is no name.
		 */
		[[nodiscard]] static NiTexture* CreateStreaming(void* a_userDataIn, void* a_userDataOut, const char* a_name, bool a_isDDXHint, bool a_isSRGB, bool a_allowDegrade)
		{
			using func_t = decltype(&NiTexture::CreateStreaming);
			static REL::Relocation<func_t> func{ REL::RelocationID(1189766, 2270137) };  // VR: checked
			return func(a_userDataIn, a_userDataOut, a_name, a_isDDXHint, a_isSRGB, a_allowDegrade);
		}

		// members
		BSFixedString                       name;                 // 10
		std::uint32_t                       flags;                // 18
		NiTexture*                          prev;                 // 29
		NiTexture*                          next;                 // 28
		BSTSmartPointer<BSResource::Stream> stream;               // 30
		BSGraphics::Texture*                rendererTexture;      // 38
		std::int8_t                         desiredDegradeLevel;  // 40
		std::int8_t                         savedDegradeLevel;    // 41
		bool                                isDDX: 1;             // 42:0
		bool                                isSRGB: 1;            // 42:1
	};
	static_assert(sizeof(NiTexture) == 0x48);

	class __declspec(novtable) BSTextureArray::StaticTexture :
		public NiTexture  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTextureArray__StaticTexture };
		static constexpr auto VTABLE{ VTABLE::BSTextureArray__StaticTexture };

		// members
		std::uint32_t unk48;  // 48 - the constructor's first argument
		std::uint32_t unk4C;  // 4C - the constructor's second argument
		std::uint32_t unk50;  // 50
		std::uint32_t unk54;  // 54
		std::uint64_t unk58;  // 58
	};
	static_assert(sizeof(BSTextureArray::StaticTexture) == 0x60);

	class __declspec(novtable) BSTextureArray::StaticTextureIndexed :
		public BSTextureArray::StaticTexture  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTextureArray__StaticTextureIndexed };
		static constexpr auto VTABLE{ VTABLE::BSTextureArray__StaticTextureIndexed };

		/**
		 * A new texture array of a_count textures, as the face generator makes one (a_unk 1): keep it in a NiPointer.
		 */
		[[nodiscard]] static StaticTextureIndexed* Create(std::uint32_t a_count, std::uint32_t a_unk, bool a_isSRGB)
		{
			auto* texture = static_cast<StaticTextureIndexed*>(malloc(sizeof(StaticTextureIndexed)));
			return texture ? texture->ctor(a_count, a_unk, a_isSRGB) : nullptr;
		}

		// members
		std::byte unk60[0x18];  // 60 - a BSTArray of a_count 0xC-byte entries

	private:
		/**
		 * The engine's constructor. 1.10.984 and later take the array's size as an argument of its own, after the count
		 * (their callers pass the count twice); 1.10.163 and VR size the array by the count.
		 */
		StaticTextureIndexed* ctor(std::uint32_t a_count, std::uint32_t a_unk, bool a_isSRGB)
		{
			static REL::Relocation<std::uintptr_t> func{ REL::RelocationID(262675, 2276281) };  // VR: tested
			if (REL::Module::IsNG()) {
				using func_t = StaticTextureIndexed* (*)(StaticTextureIndexed*, std::uint32_t, std::uint32_t, std::uint32_t, bool);
				return reinterpret_cast<func_t>(func.address())(this, a_count, a_count, a_unk, a_isSRGB);
			}
			using func_t = StaticTextureIndexed* (*)(StaticTextureIndexed*, std::uint32_t, std::uint32_t, bool);
			return reinterpret_cast<func_t>(func.address())(this, a_count, a_unk, a_isSRGB);
		}
	};
	static_assert(sizeof(BSTextureArray::StaticTextureIndexed) == 0x78);

	/**
	 * A NiTexture of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTextureArray::Texture :
		public NiTexture  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTextureArray__Texture };
		static constexpr auto VTABLE{ VTABLE::BSTextureArray__Texture };

		// members
		std::uint8_t unk48[0x18];  // 48
	};
	static_assert(sizeof(BSTextureArray::Texture) == 0x60);

	/**
	 * A BSTextureArray::Texture of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTextureArray::MasterTexture :
		public BSTextureArray::Texture  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTextureArray__MasterTexture };
		static constexpr auto VTABLE{ VTABLE::BSTextureArray__MasterTexture };

		// members
		std::uint8_t    unk60[0x130];  // 060
		BSReadWriteLock unk190;        // 190
		std::uint8_t    unk198[0x10];  // 198
	};
	static_assert(sizeof(BSTextureArray::MasterTexture) == 0x1A8);
}
