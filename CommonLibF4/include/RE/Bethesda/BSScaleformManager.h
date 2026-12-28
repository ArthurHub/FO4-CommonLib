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
#include "RE/Scaleform/Kernel/SF_Threads.h"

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

		/**
		 * Starts the renderer's frame: the HAL's BeginFrame. The UI's render pass calls it once a frame, before its scenes.
		 */
		void BeginFrame()
		{
			using func_t = decltype(&BSScaleformRenderer::BeginFrame);
			static REL::Relocation<func_t> func{ REL::RelocationID(671681, 2284939) };  // VR: checked
			return func(this);
		}

		/**
		 * Captures a movie's latest snapshot through its display handle and, when one was captured and a_draw is set,
		 * draws it with the Renderer2D; whether a snapshot was captured.
		 */
		bool DisplayMovie(Scaleform::Render::DisplayHandle<Scaleform::Render::TreeRoot>& a_handle, bool a_draw)
		{
			using func_t = decltype(&BSScaleformRenderer::DisplayMovie);
			static REL::Relocation<func_t> func{ REL::RelocationID(1096456, 2284943) };  // VR: checked
			return func(this, a_handle, a_draw);
		}

		/**
		 * Ends the renderer's frame: clears the contexts' per-frame capture flags (RenderNotify::EndFrameContextNotify)
		 * and calls the HAL's EndFrame.
		 */
		void EndFrame()
		{
			using func_t = decltype(&BSScaleformRenderer::EndFrame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1282872, 2284940) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether Initialize has run and the device wasn't lost since. Reads the flag where each runtime has it:
		 * initialized below is 1.10.163's place.
		 */
		[[nodiscard]] bool IsInitialized() const noexcept
		{
			return REL::RelocateMember<const bool>(this, REL::Module::IsVR() ? 0x4F0 : (REL::Module::IsNG() ? 0x398 : 0x390));
		}

		/**
		 * Tells the HAL its device is lost and marks the renderer uninitialized, so Initialize runs again.
		 */
		void LostDevice()
		{
			using func_t = decltype(&BSScaleformRenderer::LostDevice);
			static REL::Relocation<func_t> func{ REL::VariantID(975466, 2284946, 0x20D7AD0, 4494017) };  // VR: tested
			return func(this);
		}

		/**
		 * Points the HAL at the render target BSGraphics renders to now, making the Scaleform target for it on first use.
		 * Nothing before Initialize.
		 */
		void SetCurrentRenderTarget()
		{
			using func_t = decltype(&BSScaleformRenderer::SetCurrentRenderTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1175949, 2284944) };  // VR: checked
			return func(this);
		}

		// members
		Scaleform::Ptr<Scaleform::Render::Renderer2D>     renderer;        // 058
		Scaleform::Ptr<Scaleform::Render::HAL>            renderConfig;    // 060
		Scaleform::Ptr<Scaleform::Render::TextureManager> textureManager;  // 068
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		Scaleform::Render::RenderTarget* renderTargets[144];  // 070
		bool                             initialized;         // 4F0
#else
		Scaleform::Render::RenderTarget* renderTargets[100];  // 070
		bool                             initialized;         // 390 - 1.10.163's: 1.10.984 and later have it at 398, see IsInitialized()
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSScaleformRenderer) == 0x4F8);
#else
	static_assert(sizeof(BSScaleformRenderer) == 0x398);
#endif

	struct BSTranslator
	{
	public:
		/**
		 * Adds one line to the translations: a key with its $, and its text.
		 */
		void AddTranslation(const BSFixedStringWCS& a_key, const BSFixedStringWCS& a_text)
		{
			using func_t = decltype(&BSTranslator::AddTranslation);
			static REL::Relocation<func_t> func{ REL::RelocationID(266342, 2299490) };  // VR: tested
			return func(this, a_key, a_text);
		}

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

		// The ID of the constructor: the game makes the manager once, at startup. F4SE hooks it.
		static constexpr REL::RelocationID ConstructorID{ 903830, 2287420 };  // VR: tested

		// The translator of the game's movies; null before the loader has one.
		[[nodiscard]] Scaleform::Ptr<BSScaleformTranslator> GetTranslator() const;

		// Whether a name has only characters the game can show (validNameChars).
		[[nodiscard]] bool IsNameValid(const char* a_name)
		{
			using func_t = decltype(&BSScaleformManager::IsNameValid);
			static REL::Relocation<func_t> func{ REL::VariantID(593721, 2287425, 0x219AE00) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * Loads the movie of a menu by its name and gives it the menu's scale mode, background and viewport.
		 * a_wideScreenBars: on a screen wider than 16:9 the movie keeps to a centered 16:9 viewport, as nearly all of the
		 * game's menus ask for; false fills the screen. Only 1.11.240 reads it.
		 */
		bool LoadMovie(
			IMenu&                                 a_menu,
			Scaleform::Ptr<Scaleform::GFx::Movie>& a_movie,
			const char*                            a_menuName,
			const char*                            a_menuObjPath = nullptr,
			ScaleModeType                          a_scaleMode = ScaleModeType::kShowAll,
			float                                  a_backgroundAlpha = 0.0F,
			bool                                   a_wideScreenBars = true)
		{
			using func_t = decltype(&BSScaleformManager::LoadMovie);
			static REL::Relocation<func_t> func{ REL::RelocationID(1526234, 2287422) };  // VR: checked
			return func(this, a_menu, a_movie, a_menuName, a_menuObjPath, a_scaleMode, a_backgroundAlpha, a_wideScreenBars);
		}

		bool LoadMovieEx(
			IMenu&        a_menu,
			stl::zstring  a_filePath,
			stl::zstring  a_menuObjPath = ""sv,
			ScaleModeType a_scaleMode = ScaleModeType::kShowAll,
			float         a_backgroundAlpha = 0.0F);

		/**
		 * Whether every character of a_name is one of validNameChars, byte by byte; false for an empty name.
		 */
		[[nodiscard]] bool IsNameValidANSI(const char* a_name)
		{
			using func_t = decltype(&BSScaleformManager::IsNameValidANSI);
			static REL::Relocation<func_t> func{ REL::RelocationID(1333255, 2287433) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * Whether every character of a_name is one of validNameChars, both read as UTF-8; false for an empty name.
		 */
		[[nodiscard]] bool IsNameValidUTF8(const char* a_name)
		{
			using func_t = decltype(&BSScaleformManager::IsNameValidUTF8);
			static REL::Relocation<func_t> func{ REL::RelocationID(708697, 2287434) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * Reads the game's font configuration and loads the font libraries and font maps it names. It runs once while
		 * the game starts, from BSScaleformManager's constructor: hook ParseFontConfigID to add fonts; called again, it
		 * loads them again.
		 */
		void ParseFontConfig()
		{
			using func_t = decltype(&BSScaleformManager::ParseFontConfig);
			static REL::Relocation<func_t> func{ REL::RelocationID(272576, 2287431) };  // VR: checked
			return func(this);
		}

		static constexpr REL::RelocationID ParseFontConfigID{ 272576, 2287431 };  // VR: checked

		/**
		 * Makes textManager, the text drawn outside movies, from a_movieDef's fonts with the default text format, unless
		 * there is one already. ParseFontConfig calls it with the font library's movie.
		 */
		void SetupTextManager(Scaleform::GFx::MovieDef* a_movieDef)
		{
			using func_t = decltype(&BSScaleformManager::SetupTextManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(908515, 2287432) };  // VR: checked
			return func(this, a_movieDef);
		}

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

		/**
		 * Gives a movie the screen's viewport and safe rectangle. a_wideScreenBars: on a screen wider than 16:9 the movie
		 * keeps to a centered 16:9 viewport. Only 1.11.240 reads it; VR reads neither ratio.
		 */
		void InitMovieViewport(Scaleform::GFx::Movie& a_movie, const float a_dynamicWidthRatio, const float a_dynamicHeightRatio, bool a_wideScreenBars = true)
		{
			using func_t = decltype(&BSScaleformManager::InitMovieViewport);
			static REL::Relocation<func_t> func{ REL::RelocationID(206895, 2287430, 206895, 4494254) };
			return func(this, a_movie, a_dynamicWidthRatio, a_dynamicHeightRatio, a_wideScreenBars);
		}
	};
	static_assert(sizeof(BSScaleformManager) == 0x40);

	namespace Scaleform
	{
		/**
		 * An AcquireInterface of the engine's. It adds no fields. Only 1.11 has it.
		 */
		class __declspec(novtable) DefaultAcquireInterface :
			public Scaleform::AcquireInterface  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__DefaultAcquireInterface };
			static constexpr auto VTABLE{ VTABLE::Scaleform__DefaultAcquireInterface };

			// override (Scaleform::AcquireInterface)
			~DefaultAcquireInterface() override;  // 00
		};
		static_assert(sizeof(DefaultAcquireInterface) == 0x8);
	}

	namespace Scaleform::GFx
	{
		/**
		 * A FileOpenerBase of the engine's. It adds no fields.
		 */
		class __declspec(novtable) FileOpener :
			public Scaleform::GFx::FileOpenerBase  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__GFx__FileOpener };
			static constexpr auto VTABLE{ VTABLE::Scaleform__GFx__FileOpener };

			// override (Scaleform::GFx::FileOpenerBase)
			void*        OpenFile() override;                            // 01 - PDB: BSScaleformFileOpener::OpenFile(char*,int,int)
			std::int64_t GetFileModifyTime(const char* a_url) override;  // 02
			void*        OpenFileEx() override;                          // 03 - PDB: BSScaleformFileOpener::OpenFileEx(char const *,Scaleform::Log *,int,int)
		};
		static_assert(sizeof(FileOpener) == 0x18);
	}

	/**
	 * A FileOpener of the engine's. It adds no fields.
	 */
	class __declspec(novtable) BSScaleformFileOpener :
		public Scaleform::GFx::FileOpener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSScaleformFileOpener };
		static constexpr auto VTABLE{ VTABLE::BSScaleformFileOpener };
	};
	static_assert(sizeof(BSScaleformFileOpener) == 0x18);
}
