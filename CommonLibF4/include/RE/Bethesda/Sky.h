#pragma once

#include "RE/Bethesda/BSModelDB.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/ReferenceEffectController.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSLoadGameBuffer;
	class Atmosphere;
	class BGSLightingTemplate;
	class BSMultiBoundNode;
	class Clouds;
	class ImageSpaceModifierInstanceForm;
	class Moon;
	class NiNode;
	class NiTexture;
	class Precipitation;
	class ReferenceEffect;
	class SkySound;
	class Stars;
	class Sun;
	class TESClimate;
	class TESImageSpace;
	class TESRegion;
	class TESWeather;

	class __declspec(novtable) Sky
	{
	public:
		static constexpr auto RTTI{ RTTI::Sky };
		static constexpr auto VTABLE{ VTABLE::Sky };

		enum class Mode
		{
			kNone = 0,
			kInterior,
			kSkyDomeOnly,
			kFull,

			kTotal
		};

		enum class Flags
		{
			kNone = 0,
			kFastTravel = 1 << 4,
			kHideSky = 1 << 7,
			kUpdateSunriseBegin = 1 << 9,
			kUpdateSunriseEnd = 1 << 10,
			kUpdateSunsetBegin = 1 << 11,
			kUpdateSunsetEnd = 1 << 12,
			kUpdateColorsSunriseBegin = 1 << 13,
			kUpdateColorsSunsetEnd = 1 << 14,
			kUpdateWind = 1 << 20,
			kReleaseWeatherOverride = 1 << 21
		};

		enum class WeatherStateOperation
		{
			kSave = 0x0,
			kRestore = 0x1,
			kClear = 0x2
		};

		// The places in fogDistances
		enum class FogDistance
		{
			kNear = 0x0,
			kFar = 0x1,
			kWaterNear = 0x2,
			kWaterFar = 0x3,
			kHeightMid = 0x4,
			kHeightRange = 0x5,
			kFarHeightMid = 0x6,
			kFarHeightRange = 0x7
		};

		struct SkyStaticRefData
		{
		public:
			// members
			BSTTuple<ObjectRefHandle, std::uint8_t> data;  // 00
		};
		static_assert(sizeof(SkyStaticRefData) == 0x8);

		virtual ~Sky();  // 00

		// The four colours (bytes r, g, b, a at 00, 04, 08, 0C) and their four weights (floats at 10 .. 1C) SetColor
		// blends. Its size isn't proven, so it is not laid out here.
		struct COLOR_BLEND;

		[[nodiscard]] static Sky* GetSingleton()
		{
			using func_t = decltype(&Sky::GetSingleton);
			static REL::Relocation<func_t> func{ REL::RelocationID(484694, 2192448) };  // VR: tested
			return func();
		}

		void ForceWeather(TESWeather* a_weather, bool a_override)
		{
			using func_t = decltype(&Sky::ForceWeather);
			static REL::Relocation<func_t> func{ REL::RelocationID(698558, 2208861) };  // VR: tested
			return func(this, a_weather, a_override);
		}

		// On VR the game's own (Sky::ReleaseWeatherOverride, which sets kReleaseWeatherOverride at VR 0x384), as a
		// build that includes the flat game lays flags out 0x10 higher.
		void ReleaseWeatherOverride()
		{
			if (REL::Module::IsVR()) {
				using func_t = decltype(&Sky::ReleaseWeatherOverride);
				static REL::Relocation<func_t> func{ REL::RelocationID(338757, 2208862) };  // VR: checked
				return func(this);
			}
			if (overrideWeather) {
				flags.set(Flags::kReleaseWeatherOverride);
				overrideWeather = nullptr;
			}
		}

		// Shows as much of the sky as a_mode says: an interior hides its nodes, and only another mode shows them again.
		void SetMode(Mode a_mode)
		{
			using func_t = decltype(&Sky::SetMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1060086, 2208843) };  // VR: tested
			return func(this, a_mode);
		}

		void ResetWeather()
		{
			using func_t = decltype(&Sky::ResetWeather);
			static REL::Relocation<func_t> func{ REL::RelocationID(6511, 2208860) };
			return func(this);
		}

		// Sky::SetWeatherExternal, as Papyrus Weather.SetActive: the weather blends in from the current one, faster with
		// a_accelerate; a_override holds it as the override weather. Forces it where no weather is current yet.
		void SetWeather(TESWeather* a_weather, bool a_override, bool a_accelerate)
		{
			using func_t = decltype(&Sky::SetWeather);
			static REL::Relocation<func_t> func{ REL::RelocationID(1244028, 2208859) };  // VR: tested
			return func(this, a_weather, a_override, a_accelerate);
		}

		/**
		 * Stops the sky's reference effects.
		 */
		void ClearReferenceEffects()
		{
			using func_t = decltype(&Sky::ClearReferenceEffects);
			static REL::Relocation<func_t> func{ REL::RelocationID(1392092, 2208889) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes into a_color the weighted blend of a_blend's four colours (each made 0..1, blended in another colour
		 * space and brought back), clamped to 0..1. A positive a_add is added to each channel, at most the sky's bound.
		 */
		void SetColor(NiColor& a_color, COLOR_BLEND* a_blend, float a_add)
		{
			using func_t = decltype(&Sky::SetColor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1447162, 2208855) };  // VR: tested
			return func(this, a_color, a_blend, a_add);
		}

		/**
		 * Releases the sky's sounds and frees their list.
		 */
		void ClearSounds(bool a_unk)
		{
			using func_t = decltype(&Sky::ClearSounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(618919, 2208894) };  // VR: tested
			return func(this, a_unk);
		}

		/**
		 * Makes a_climate the current climate and resets the weather; the climate there is already does so only with a_force.
		 * Null is the default climate (form 0x15F), taken only when there is no climate yet or with a_force.
		 */
		void SetCurrentClimate(TESClimate* a_climate, bool a_force)
		{
			using func_t = decltype(&Sky::SetCurrentClimate);
			static REL::Relocation<func_t> func{ REL::RelocationID(434824, 2208856) };  // VR: verified
			return func(this, a_climate, a_force);
		}

		/**
		 * Recomputes the HDR and image space values of the current weathers and time of day.
		 */
		void UpdateHDRValues()
		{
			using func_t = decltype(&Sky::UpdateHDRValues);
			static REL::Relocation<func_t> func{ REL::RelocationID(684671, 2208864) };  // VR: tested
			return func(this);
		}

		/**
		 * The sky's update of a frame.
		 */
		void Update(float a_delta)
		{
			using func_t = decltype(&Sky::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(1322941, 2208846) };  // VR: checked
			return func(this, a_delta);
		}

		/**
		 * Blends the weathers' colours for the time of day into the sky's.
		 */
		void UpdateColors()
		{
			using func_t = decltype(&Sky::UpdateColors);
			static REL::Relocation<func_t> func{ REL::RelocationID(1037177, 2208849) };  // VR: checked
			return func(this);
		}

		void PerformWeatherStateOp(WeatherStateOperation a_operation)
		{
			using func_t = decltype(&Sky::PerformWeatherStateOp);
			static REL::Relocation<func_t> func{ REL::RelocationID(1027820, 2208834) };  // VR: tested
			return func(this, a_operation);
		}

		/**
		 * Sets the environment map wet surfaces reflect, a texture path.
		 */
		void SetWetnessEnvMap(const BSFixedString& a_path)
		{
			using func_t = decltype(&Sky::SetWetnessEnvMap);
			static REL::Relocation<func_t> func{ REL::VariantID(1529608, 2208837, 0x6399C0) };  // VR: checked
			return func(this, a_path);
		}

		/**
		 * A weather of the current climate or region that has a type's flag (TESWeather's data flags), null for none.
		 */
		[[nodiscard]] TESWeather* FindWeatherOfType(std::uint32_t a_type)
		{
			using func_t = decltype(&Sky::FindWeatherOfType);
			static REL::Relocation<func_t> func{ REL::RelocationID(713933, 2208872) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * How long the current weather lasts, in game hours.
		 */
		[[nodiscard]] float GetCurrentWeatherDuration()
		{
			using func_t = decltype(&Sky::GetCurrentWeatherDuration);
			static REL::Relocation<func_t> func{ REL::RelocationID(802470, 2208899) };  // VR: checked
			return func(this);
		}

		/**
		 * How much of it is over, in game hours.
		 */
		[[nodiscard]] float GetCurrentWeatherTimeElapsed()
		{
			using func_t = decltype(&Sky::GetCurrentWeatherTimeElapsed);
			static REL::Relocation<func_t> func{ REL::RelocationID(3658, 2208900) };  // VR: checked
			return func(this);
		}

		/**
		 * Works the fog out from the two weathers; Update calls it.
		 */
		void UpdateFog()
		{
			using func_t = decltype(&Sky::UpdateFog);
			static REL::Relocation<func_t> func{ REL::RelocationID(153929, 2208850) };  // VR: checked
			return func(this);
		}

		/**
		 * Reads the sky's state from a save that is being loaded.
		 */
		void LoadGame(BGSLoadGameBuffer* a_buffer)
		{
			using func_t = decltype(&Sky::LoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(531797, 2208883) };  // VR: checked
			return func(this, a_buffer);
		}

		/**
		 * Works out the sun's god rays from the two weathers.
		 */
		void GetGodraysSettings(void* a_medium, void* a_postprocess)
		{
			using func_t = decltype(&Sky::GetGodraysSettings);
			static REL::Relocation<func_t> func{ REL::VariantID(1156439, 2208841, 0) };  // VR: broken (VR has none)
			return func(this, a_medium, a_postprocess);
		}

		// members
		NiPointer<BSMultiBoundNode> root;                     // 008
		NiPointer<NiNode>           moonsRoot;                // 010
		NiPointer<NiNode>           auroraRoot;               // 018
		ModelDBHandle               aurora3d;                 // 020
		BGSLightingTemplate*        extLightingOverride;      // 028
		ObjectRefHandle             currentRoom;              // 030
		ObjectRefHandle             previousRoom;             // 034
		float                       lightingTransition;       // 038
		float                       lightingTransitionTimer;  // 03C
		TESClimate*                 currentClimate;           // 040
		TESWeather*                 currentWeather;           // 048
		TESWeather*                 lastWeather;              // 050
		TESWeather*                 defaultWeather;           // 058
		TESWeather*                 overrideWeather;          // 060
		TESRegion*                  currentRegion;            // 068
		Atmosphere*                 atmosphere;               // 070
		Stars*                      stars;                    // 078
		Sun*                        sun;                      // 080
		Clouds*                     clouds;                   // 088
		Moon*                       masser;                   // 090
		Moon*                       secunda;                  // 098
		Precipitation*              precip;                   // 0A0
		NiColor                     skyColor[19];             // 0A8
		NiColor                     prevSkyColorA[19];        // 18C
		NiColor                     prevDirAmbColorsA[3][2];  // 270
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		// FO4VR has neither this nor ambientSpecularTint and ambientSpecularFresnel, so every field after it sits 0x10
		// lower than its comment there, and 0x20 lower past directionalAmbientColorsA: prevImageSpace 2B8, flags 384,
		// effectController 410. Read from Fallout4VR.exe: Sky::Sky 0x6393A0 (the member writes in order) and
		// Sky::ReleaseWeatherOverride 0x63E320 (flags); currentGameHour and currentWeatherPct read in game.
		NiColorA prevSpecTintFres;  // 2B8
#endif
		TESImageSpace*                     prevImageSpace;                   // 2C8
		float                              prevFogDistancesA[8];             // 2D0
		float                              prevFogHeight;                    // 2F0
		float                              prevFogPower;                     // 2F4
		float                              prevFogClamp;                     // 2F8
		float                              prevFogHighDensityScale;          // 2FC
		float                              lastExtWetness;                   // 300
		NiColor                            waterFogColor;                    // 304
		NiColor                            sunSpecularColor;                 // 310
		float                              windSpeed;                        // 31C
		float                              windAngle;                        // 320
		float                              windTurbulence;                   // 324
		float                              fogDistances[8];                  // 328
		float                              fogHeight;                        // 348
		float                              fogPower;                         // 34C
		float                              fogClamp;                         // 350
		float                              fogHighDensityScale;              // 354
		float                              currentGameHour;                  // 358
		float                              lastWeatherUpdate;                // 35C
		float                              currentWeatherPct;                // 360
		float                              lastWindDirection;                // 364
		float                              lastWindDirectionRange;           // 368
		REX::EnumSet<Mode, std::uint32_t>  mode;                             // 36C
		BSSimpleList<SkySound*>*           skySoundList;                     // 370
		float                              flash;                            // 378
		std::uint64_t                      flashTime;                        // 380
		std::uint32_t                      lastMoonPhaseUpdate;              // 388
		float                              windowReflectionTimer;            // 38C
		float                              accelBeginPct;                    // 390
		REX::EnumSet<Flags, std::uint32_t> flags;                            // 394
		ImageSpaceModifierInstanceForm*    currentWeatherImageSpaceMod;      // 398
		ImageSpaceModifierInstanceForm*    currentWeatherImageSpaceMod2;     // 3A0
		ImageSpaceModifierInstanceForm*    lastWeatherImageSpaceMod;         // 3A8
		ImageSpaceModifierInstanceForm*    lastWeatherImageSpaceMod2;        // 3B0
		NiColor                            directionalAmbientColorsA[3][2];  // 3B8
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		NiColor ambientSpecularTint;     // 400
		float   ambientSpecularFresnel;  // 40C
#endif
		float                           auroraInStart;                // 410
		float                           auroraIn;                     // 414
		float                           auroraOutStart;               // 418
		float                           auroraOut;                    // 41C
		NiPointer<ReferenceEffect>      currentReferenceEffect;       // 420
		NiPointer<ReferenceEffect>      lastReferenceEffect;          // 428
		SkyEffectController             effectController;             // 430
		BSTArray<NiPointer<NiTexture>>  storedCloudTextures;          // 438
		BSTArray<NiPointer<NiTexture>>  storedWorldMapCloudTextures;  // 450
		BSTArray<Sky::SkyStaticRefData> skyStaticRefData;             // 468
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(Sky) == 0x460);
#else
	static_assert(sizeof(Sky) == 0x480);
#endif
}
