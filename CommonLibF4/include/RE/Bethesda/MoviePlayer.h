#pragma once

#include "RE/Bethesda/BSAudioUtil.h"
#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	namespace BSGraphics
	{
		class PixelShader;
		class VertexShader;
	}

	/**
	 * The engine's Bink video player: the main menu's background loop, the Pip-Boy's S.P.E.C.I.A.L. videos and
	 * Papyrus' Game.PlayBink. The engine makes and owns every Movie. It is 0x38 bytes on 1.10.163 and VR and 0x58 from 1.10.984 on,
	 * where the members have the same places and what follows them isn't mapped.
	 */
	class __declspec(novtable) Movie :
		public BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Movie };
		static constexpr auto VTABLE{ VTABLE::Movie };

		/**
		 * What Play, PlayBackground, OpenBink and LoadBink are given: the file and how to play it.
		 */
		struct PlaybackSettings
		{
		public:
			enum class Flag : std::uint8_t
			{
				kLoop = 1 << 1,
				kPreload = 1 << 2,        // reads the whole file first, when it is not over GetPreloadSizeLimit
				kFitWidth = 1 << 3,       // fills the screen's width; without it the movie fills the height, centered
				kPauseAudio = 1 << 4,     // Play pauses the game's sounds
				kPauseMusic = 1 << 5,     // Play pauses the game's music
				kPreloadAlways = 1 << 6,  // kPreload whatever the file's size
			};

			// members
			std::uint32_t                    language{ 0 };      // 00 - the sound track
			const char*                      name{ nullptr };    // 08 - the file, in Data\Video
			const char*                      suffix{ nullptr };  // 10 - optional, the file name's variant that is tried first
			REX::EnumSet<Flag, std::uint8_t> flags{};            // 18
		};
		static_assert(sizeof(PlaybackSettings) == 0x20);

		enum class State : std::uint32_t
		{
			kStopped = 0,
			kPlaying = 1,
			kPlayingInBackground = 2
		};

		Movie() = delete;
		Movie(const Movie&) = delete;
		Movie& operator=(const Movie&) = delete;

		// override (BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>)
		BSEventNotifyControl ProcessEvent(const BSAudioUtil::MasterVolumeChangedEvent& a_event, BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>* a_source) override;  // 01

		[[nodiscard]] State GetState() const
		{
			return REL::RelocateMember<State>(this, 0x30, 0x30);
		}

		/**
		 * How many of the movie's frames went by since it was opened, the skipped ones too.
		 */
		[[nodiscard]] std::uint32_t GetFrame() const
		{
			return REL::RelocateMember<std::uint32_t>(this, 0x18, 0x18);
		}

		/**
		 * Plays the movie to its end on the calling thread (OpenBink, then Update until it stops), then Stop; whether it
		 * reached the last frame.
		 */
		bool Play(PlaybackSettings& a_settings)
		{
			using func_t = decltype(&Movie::Play);
			static REL::Relocation<func_t> func{ REL::RelocationID(940123, 2300546) };  // VR: tested
			return func(this, a_settings);
		}

		/**
		 * Opens the movie to play in the background (the main menu's loop): LoadBink, then the playing state; whether it
		 * opened.
		 */
		bool PlayBackground(PlaybackSettings& a_settings)
		{
			using func_t = decltype(&Movie::PlayBackground);
			static REL::Relocation<func_t> func{ REL::VariantID(753981, 2300547, 0x250D9C0) };  // VR: tested
			return func(this, a_settings);
		}

		/**
		 * Closes the Bink handle, frees the frame buffer and resets the player to its stopped state.
		 */
		void Stop()
		{
			using func_t = decltype(&Movie::Stop);
			static REL::Relocation<func_t> func{ REL::RelocationID(221791, 2300548) };  // VR: tested
			return func(this);
		}

		/**
		 * Opens the Bink file a_settings names; whether a handle came back.
		 */
		bool OpenBink(PlaybackSettings& a_settings)
		{
			using func_t = decltype(&Movie::OpenBink);
			static REL::Relocation<func_t> func{ REL::RelocationID(1435418, 2300583) };  // VR: checked
			return func(this, a_settings);
		}

		/**
		 * Opens the movie if it isn't open yet (OpenBink with a_settings) and makes its frame buffer; whether it is
		 * ready.
		 */
		bool LoadBink(PlaybackSettings& a_settings)
		{
			using func_t = decltype(&Movie::LoadBink);
			static REL::Relocation<func_t> func{ REL::RelocationID(1235476, 2300584) };  // VR: checked
			return func(this, a_settings);
		}

		/**
		 * Advances and draws the movie by one frame; whether it is still playing.
		 */
		bool Update(bool a_forceContinue, bool a_skipClear)
		{
			using func_t = decltype(&Movie::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(783050, 2300585) };  // VR: checked
			return func(this, a_forceContinue, a_skipClear);
		}

		/**
		 * Chooses the movie's sound track a_track, registers it for the master volume and sets the track's volume from
		 * it.
		 */
		void SetupAudioHandler(std::uint32_t a_track)
		{
			using func_t = decltype(&Movie::SetupAudioHandler);
			static REL::Relocation<func_t> func{ REL::RelocationID(633128, 2300553) };  // VR: checked
			return func(this, a_track);
		}

		/**
		 * Sets the volume of the movie's sound track, a_volume scaled as the master volume is.
		 */
		void SetSoundVolume(float a_volume)
		{
			using func_t = decltype(&Movie::SetSoundVolume);
			static REL::Relocation<func_t> func{ REL::VariantID(100939, 2300554, 0x250DCD0) };  // VR: tested
			return func(this, a_volume);
		}

		/**
		 * The bytes Bink preloads of a movie: INI iPreloadSizeLimit:General, or iPreloadSizeLimitDefault:General while
		 * the defaults are in use.
		 */
		[[nodiscard]] static std::uint32_t GetPreloadSizeLimit()
		{
			using func_t = decltype(&Movie::GetPreloadSizeLimit);
			static REL::Relocation<func_t> func{ REL::RelocationID(726541, 2300551) };  // VR: tested
			return func();
		}

		/**
		 * Asks Bink to open sound track a_track of the next movie (the track flag set in a_flags).
		 */
		static void SelectSoundTrack(std::uint32_t a_track, std::uint32_t& a_flags)
		{
			using func_t = decltype(&Movie::SelectSoundTrack);
			static REL::Relocation<func_t> func{ REL::RelocationID(991905, 2300550) };  // VR: verified
			return func(a_track, a_flags);
		}

		/**
		 * Puts a_suffix before the extension of the file name in a_name (a buffer of a_size bytes).
		 */
		static void AppendSuffixToFilename(char* a_name, std::uint64_t a_size, const char* a_suffix)
		{
			using func_t = decltype(&Movie::AppendSuffixToFilename);
			static REL::Relocation<func_t> func{ REL::RelocationID(34914, 2300549) };  // VR: tested
			return func(a_name, a_size, a_suffix);
		}

		// members
		void*         bink;           // 08 - the Bink handle, null while no movie is open
		void*         textures;       // 10 - the frame's, made by LoadBink
		std::uint32_t frame;          // 18
		std::uint32_t skippedFrames;  // 1C
		std::uint32_t soundTrack;     // 20
		float         scale;          // 24 - of the picture; 1 on VR, which doesn't fit it to the screen
		float         offsetX;        // 28 - half of the width the scaled picture leaves free
		float         offsetY;        // 2C
		State         state;          // 30
		bool          opening;        // 34 - only while Play opens the movie
		bool          unk35;          // 35
	};
	static_assert(sizeof(Movie) == 0x38);

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MoviePlayer
	{
	public:
		static constexpr auto RTTI{ RTTI::MoviePlayer };
		static constexpr auto VTABLE{ VTABLE::MoviePlayer };

		// add
		virtual ~MoviePlayer();                // 00
		virtual void Unk_01();                 // 01
		virtual void Unk_02();                 // 02
		virtual void PauseMusic();             // 03 - PDB: BGSMoviePlayer::PauseMusic(void)
		virtual void UnPauseMusic();           // 04 - PDB: BGSMoviePlayer::UnPauseMusic(void)
		virtual void Unk_05();                 // 05
		virtual void Unk_06();                 // 06
		virtual void Unk_07();                 // 07
		virtual void Unk_08();                 // 08
		virtual void Unk_09();                 // 09
		virtual void Unk_0A();                 // 0A
		virtual void Unk_0B();                 // 0B
		virtual void QueueResourceDeletion();  // 0C - PDB: BGSMoviePlayer::QueueResourceDeletion(BINKTEXTURESET*)
		virtual void Unk_0D();                 // 0D

		/**
		 * The game's player, a BGSMoviePlayer.
		 */
		[[nodiscard]] static MoviePlayer* GetSingleton()
		{
			static REL::Relocation<MoviePlayer**> singleton{ REL::RelocationID(1429717, 2710691) };  // VR: tested
			return *singleton;
		}

		/**
		 * The movie that plays now, or nullptr.
		 */
		[[nodiscard]] Movie* GetCurrentMovie() const
		{
			return REL::RelocateMember<Movie*>(this, 0x18, 0x20);
		}

		/**
		 * The background movie that waits for the current one to end, or nullptr.
		 */
		[[nodiscard]] Movie* GetPausedMovie() const
		{
			return REL::RelocateMember<Movie*>(this, 0x20, 0x28);
		}

		/**
		 * Whether a thread plays a sequence of movies (PlaySequence), as the intro does.
		 */
		[[nodiscard]] bool IsPlayingSequence() const
		{
			return REL::RelocateMember<void*>(this, 0x10, 0x18) != nullptr;
		}

		/**
		 * Whether RequestStop was called or the background movie has ended; the next movie to play in the background clears it.
		 */
		[[nodiscard]] bool IsStopRequested() const
		{
			return REL::RelocateMember<bool>(this, 0x41, 0x49);
		}

		/**
		 * Plays a movie to its end on the calling thread, the one that plays in the background paused meanwhile. a_reuseCurrent plays
		 * it with the current Movie, which must exist. Whether it reached its last frame.
		 */
		bool Play(Movie::PlaybackSettings& a_settings, bool a_reuseCurrent)
		{
			using func_t = decltype(&MoviePlayer::Play);
			static REL::Relocation<func_t> func{ REL::RelocationID(1044086, 2300558) };  // VR: checked
			return func(this, a_settings, a_reuseCurrent);
		}

		/**
		 * Starts a movie that plays while the game runs on, as the main menu's does; Update draws its frames.
		 */
		bool PlayBackground(Movie::PlaybackSettings& a_settings)
		{
			using func_t = decltype(&MoviePlayer::PlayBackground);
			static REL::Relocation<func_t> func{ REL::RelocationID(59594, 2300559) };  // VR: tested
			return func(this, a_settings);
		}

		/**
		 * Draws the background movie's next frame, and stops it when it has ended or RequestStop was called.
		 */
		bool Update()
		{
			using func_t = decltype(&MoviePlayer::Update);
			static REL::Relocation<func_t> func{ REL::VariantID(830178, 2300560, 0x250E1F0) };  // VR: checked
			return func(this);
		}

		/**
		 * Closes the movie that plays now and goes on with the paused one, if any.
		 */
		void Stop()
		{
			using func_t = decltype(&MoviePlayer::Stop);
			static REL::Relocation<func_t> func{ REL::RelocationID(1082359, 2300561) };  // VR: tested
			return func(this);
		}

		/**
		 * Asks for the movie to stop at its next frame; safe from another thread, it only sets a flag.
		 */
		void RequestStop()
		{
			using func_t = decltype(&MoviePlayer::RequestStop);
			static REL::Relocation<func_t> func{ REL::VariantID(1480257, 2300565, 0x250E650) };  // VR: checked
			return func(this);
		}

		/**
		 * The vertex shader every movie is drawn with, made with the first one.
		 */
		[[nodiscard]] static BSGraphics::VertexShader*& GetVertexShader()
		{
			static REL::Relocation<BSGraphics::VertexShader**> data{ REL::VariantID(67091, 2710692, 0x65F4DD8) };  // VR: checked
			return *data;
		}

		/**
		 * The pixel shader every movie is drawn with, made with the first one.
		 */
		[[nodiscard]] static BSGraphics::PixelShader*& GetPixelShader()
		{
			static REL::Relocation<BSGraphics::PixelShader**> data{ REL::VariantID(286285, 2710693, 0x65F4DE0) };  // VR: checked
			return *data;
		}

		/**
		 * The compiled vertex shader inside the exe.
		 */
		[[nodiscard]] static const std::uint8_t* GetVertexShaderData()
		{
			static REL::Relocation<const std::uint8_t*> data{ REL::VariantID(571231, 2384579, 0x3073960) };  // VR: tested
			return data.get();
		}

		/**
		 * The compiled pixel shader inside the exe.
		 */
		[[nodiscard]] static const std::uint8_t* GetPixelShaderData()
		{
			static REL::Relocation<const std::uint8_t*> data{ REL::VariantID(716718, 2384580, 0x3073BE0) };  // VR: tested
			return data.get();
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint64_t unkVR08;                  // VR 08
		std::uint64_t unk08;                    // VR 10
		void*         sequenceThread;           // VR 18 - a Windows handle
		void*         currentMovie;             // VR 20
		void*         pausedMovie;              // VR 28
		void*         threadLoadedMovie;        // VR 30
		bool          useThreadLoadedMovie;     // VR 38
		void*         threadLoadCallback;       // VR 40
		bool          waitingForSequenceToEnd;  // VR 48
		bool          stopSequence;             // VR 49
		bool          letterBoxed;              // VR 4A
		bool          loop;                     // VR 4B
		std::int32_t  threadPriority;           // VR 4C - 0 to 5
		void*         openSemaphore;            // VR 50 - a Windows handle
		bool          openSignaled;             // VR 58
#else
		std::uint64_t unk08;                    // 08
		void*         sequenceThread;           // 10 - a Windows handle
		void*         currentMovie;             // 18
		void*         pausedMovie;              // 20
		void*         threadLoadedMovie;        // 28
		bool          useThreadLoadedMovie;     // 30
		void*         threadLoadCallback;       // 38
		bool          waitingForSequenceToEnd;  // 40
		bool          stopSequence;             // 41
		bool          letterBoxed;              // 42
		bool          loop;                     // 43
		std::int32_t  threadPriority;           // 44 - 0 to 5
		void*         openSemaphore;            // 48 - a Windows handle
		bool          openSignaled;             // 50
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(MoviePlayer) == 0x60);
#else
	static_assert(sizeof(MoviePlayer) == 0x58);
#endif

	/**
	 * A MoviePlayer of the engine's. It adds no fields to MoviePlayer.
	 */
	class __declspec(novtable) BGSMoviePlayer :
		public MoviePlayer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMoviePlayer };
		static constexpr auto VTABLE{ VTABLE::BGSMoviePlayer };
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BGSMoviePlayer) == 0x60);
#else
	static_assert(sizeof(BGSMoviePlayer) == 0x58);
#endif
}
