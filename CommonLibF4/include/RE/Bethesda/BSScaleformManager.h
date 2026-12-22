#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSStreamParser.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Scaleform/GFx/GFx_Loader.h"
#include "RE/Scaleform/GFx/GFx_Player.h"
#include "RE/Scaleform/Kernel/SF_RefCount.h"

namespace RE
{
	class BSScaleformImageLoader;
	class IMenu;

	namespace Scaleform
	{
		namespace GFx
		{
			class DrawTextManager;
			class Loader;
		}

		namespace Render
		{
			class HAL;
			class Renderer2D;
			class RenderTarget;
			class TextureManager;
		}
	}

	struct SFRendererInitializedEvent
	{
	public:
	};
	static_assert(std::is_empty_v<SFRendererInitializedEvent>);

	struct BSScaleformRenderer :
		public BSTEventSource<SFRendererInitializedEvent>  // 000
	{
	public:
		/**
		 * Starts a scene of the Scaleform renderer: resets its render state and begins the HAL's scene. Pair it with EndScene.
		 */
		void BeginScene()
		{
			using func_t = decltype(&BSScaleformRenderer::BeginScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(1016804, 2284941) };  // VR: checked
			return func(this);
		}

		void EndScene()
		{
			using func_t = decltype(&BSScaleformRenderer::EndScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(1362130, 2284942) };  // VR: checked
			return func(this);
		}

		void Initialize()
		{
			using func_t = decltype(&BSScaleformRenderer::Initialize);
			static REL::Relocation<func_t> func{ REL::VariantID(1403529, 2284938, 0x20D7480) };
			return func(this);
		}

		// members
		Scaleform::Ptr<Scaleform::Render::Renderer2D>     renderer;            // 058
		Scaleform::Ptr<Scaleform::Render::HAL>            renderConfig;        // 060
		Scaleform::Ptr<Scaleform::Render::TextureManager> textureManager;      // 068
		Scaleform::Render::RenderTarget*                  renderTargets[100];  // 070
		bool                                              initialized;         // 390
	};
	static_assert(sizeof(BSScaleformRenderer) == 0x398);

	struct BSTranslator
	{
	public:
		// members
		BSTHashMap<BSFixedStringWCS, BSFixedStringWCS> translationMap;  //00
	};
	static_assert(sizeof(BSTranslator) == 0x30);

	class __declspec(novtable) BSScaleformTranslator :
		public Scaleform::GFx::Translator
	{
	public:
		// Adds the lines of a translation file: a key with its $, a tab, and the text, in UTF-16.
		void AddTranslations(BSStreamParser<wchar_t>& a_parser)
		{
			using func_t = decltype(&BSScaleformTranslator::AddTranslations);
			static REL::Relocation<func_t> func{ REL::RelocationID(810671, 2295298) };  // VR: tested
			return func(this, a_parser);
		}

		// AddTranslations() of a file below Data, such as "Interface\\Translations\\MyMod_en.txt". A file that isn't there adds nothing.
		void AddTranslationsFile(const char* a_fileName)
		{
			BSResourceStreamParser  file(a_fileName);
			BSStreamParser<wchar_t> parser(&file);
			AddTranslations(parser);
		}

		// AddTranslations() of a mod's file for the game's language, as the game loads it for a plugin of that name.
		void AddTranslationsMod(std::string_view a_name);

		// members
		BSTranslator translator;  //20
	};
	static_assert(sizeof(BSScaleformTranslator) == 0x50);

	class __declspec(novtable) BSScaleformManager :
		public BSTEventSink<SFRendererInitializedEvent>,  // 00
		public BSTSingletonSDM<BSScaleformManager>        // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSScaleformManager };
		static constexpr auto VTABLE{ VTABLE::BSScaleformManager };

		using ScaleModeType = Scaleform::GFx::Movie::ScaleModeType;

		[[nodiscard]] static BSScaleformManager* GetSingleton()
		{
			static REL::Relocation<BSScaleformManager**> singleton{ REL::RelocationID(106578, 2689600, 106578, 4796889) };
			return *singleton;
		}

		// The translator of the game's movies; null before the loader has one.
		[[nodiscard]] Scaleform::Ptr<BSScaleformTranslator> GetTranslator() const;

		// Whether a name has only characters the game can show (validNameChars).
		[[nodiscard]] bool IsNameValid(const char* a_name)
		{
			using func_t = decltype(&BSScaleformManager::IsNameValid);
			static REL::Relocation<func_t> func{ REL::VariantID(593721, 2287425, 0x219AE00) };  // VR: tested
			return func(this, a_name);
		}

		bool LoadMovie(
			IMenu&                                 a_menu,
			Scaleform::Ptr<Scaleform::GFx::Movie>& a_movie,
			const char*                            a_menuName,
			const char*                            a_menuObjPath = nullptr,
			ScaleModeType                          a_scaleMode = ScaleModeType::kShowAll,
			float                                  a_backgroundAlpha = 0.0F)
		{
			using func_t = decltype(&BSScaleformManager::LoadMovie);
			static REL::Relocation<func_t> func{ REL::RelocationID(1526234, 2287422) };
			return func(this, a_menu, a_movie, a_menuName, a_menuObjPath, a_scaleMode, a_backgroundAlpha);
		}

		bool LoadMovieEx(
			IMenu&        a_menu,
			stl::zstring  a_filePath,
			stl::zstring  a_menuObjPath = ""sv,
			ScaleModeType a_scaleMode = ScaleModeType::kShowAll,
			float         a_backgroundAlpha = 0.0F);

		// members
		Scaleform::GFx::Loader*                         loader;          // 10
		BSScaleformRenderer*                            renderer;        // 18
		Scaleform::Ptr<Scaleform::GFx::DrawTextManager> textManager;     // 20
		Scaleform::Ptr<BSScaleformImageLoader>          imageLoader;     // 28
		BSStringT<char>                                 validNameChars;  // 30
																		 // 1.10.984 and later have one pointer more, at 40

	private:
		[[nodiscard]] bool GetMovieFilename(char const* a_menuName, BSStaticStringT<260>& a_filePath)
		{
			using func_t = decltype(&BSScaleformManager::GetMovieFilename);
			static REL::Relocation<func_t> func{ REL::RelocationID(1191277, 2287428) };
			return func(this, a_menuName, a_filePath);
		}

		void InitMovieViewport(Scaleform::GFx::Movie& a_movie, const float a_dynamicWidthRatio, const float a_dynamicHeightRatio)
		{
			using func_t = decltype(&BSScaleformManager::InitMovieViewport);
			static REL::Relocation<func_t> func{ REL::RelocationID(206895, 2287430, 206895, 4494254) };
			return func(this, a_movie, a_dynamicWidthRatio, a_dynamicHeightRatio);
		}
	};
	static_assert(sizeof(BSScaleformManager) == 0x40);
}
