#include "RE/Bethesda/BSScaleformManager.h"

#include "RE/Bethesda/BSSystemFileStreamer.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/Bethesda/Settings.h"
#include "RE/Scaleform/GFx/GFx_Loader.h"
#include "RE/Scaleform/GFx/GFx_Player.h"

namespace RE
{
	/**
	 * Interface\\Translations\\<name>_<language>.txt, by sLanguage:General.
	 */
	void BSScaleformTranslator::AddTranslationsMod(const std::string_view a_name)
	{
		const auto setting = GetINISetting("sLanguage:General");
		const auto language = setting ? setting->GetString() : "en"sv;
		AddTranslationsFile(std::format("Interface\\Translations\\{}_{}.txt", a_name, language).c_str());
	}

	/**
	 * GetStateAddRef adds a reference of its own, so the pointer takes it over and adds none.
	 */
	Scaleform::Ptr<BSScaleformTranslator> BSScaleformManager::GetTranslator() const
	{
		const auto                                  state = loader ? loader->GetStateAddRef(Scaleform::GFx::State::StateType::kTranslator) : nullptr;
		const Scaleform::Ptr<BSScaleformTranslator> translator{ static_cast<BSScaleformTranslator*>(state) };
		if (state) {
			state->Release();
		}
		return translator;
	}

	bool BSScaleformManager::LoadMovieEx(
		IMenu&        a_menu,
		stl::zstring  a_filePath,
		stl::zstring  a_menuObjPath,
		ScaleModeType a_scaleMode,
		float         a_backgroundAlpha)
	{
		if (REL::Relocation<SettingT<INISettingCollection>*> fileUncacheOnMenuOpen{ REL::VariantID(454316, 2667999, 0x38C3548) };  // VR: checked
			fileUncacheOnMenuOpen->GetBinary()) {
			BSSystemFileStreamer::UncacheAll(true);
		}

		using LoadConstants = Scaleform::GFx::Loader::LoadConstants;
		stl::enumeration     loadConstants{ LoadConstants::kWaitFrame1, LoadConstants::kKeepBindData };
		const Scaleform::Ptr def{ loader->CreateMovie(a_filePath.data(), loadConstants.get()) };
		if (!def) {
			return false;
		}
		def->Release();  // dumb scaleform thing

		auto& movie = a_menu.uiMovie;
		movie.reset(def->CreateInstance(true));
		if (!movie) {
			return false;
		}
		movie->Release();  // dumb scaleform thing

		movie->SetViewScaleMode(a_scaleMode);
		movie->SetBackgroundAlpha(a_backgroundAlpha);
		a_menu.DoAdvanceMovie(0.0);
		if (!a_menuObjPath.empty()) {
			a_menu.SetMenuCodeObject(*movie, a_menuObjPath);
		}
		a_menu.RefreshPlatform();
		InitMovieViewport(*movie, 1.0F, 1.0F);
		a_menu.OnSetSafeRect();

		return true;
	}
}
