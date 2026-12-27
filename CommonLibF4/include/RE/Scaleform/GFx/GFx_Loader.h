#pragma once

#include "RE/Scaleform/GFx/GFx_Resource.h"
#include "RE/Scaleform/Kernel/SF_RefCount.h"
#include "RE/Scaleform/Kernel/SF_System.h"
#include "RE/Scaleform/Kernel/SF_Types.h"

namespace RE::Scaleform::Render
{
	class Image;
	class ImageSource;
	class TextureManager;
}

namespace RE::Scaleform::GFx
{
	class LoaderImpl;
	class MovieDef;
	class ResourceLib;
	class System;

	class __declspec(novtable) State :
		public RefCountBase<State, 2>  // 00
	{
	public:
		// CHANGED: numbered as the game has them from kFileOpener on (12, not 9): the game's Scaleform has three more
		// states before it, one before kZlibSupport and one before kAS2Support, whose names aren't known.
		enum class StateType : std::int32_t
		{
			kNone,

			kTranslator,
			kLog,
			kActionControl,
			kUserEventHandler,
			kFSCommandHandler,
			kExternalInterface,
			kMultitouchInterface,
			kVirtualKeyboardInterface,

			kFileOpener = 12,
			kURLBuilder,
			kImageCreator,
			kImageFileHandlerRegistry,
			kParseControl,
			kProgressHandler,
			kImportVisitor,
			kFontPackParams,
			kFontLib,
			kFontProvider,
			kFontMap,
			kTaskManager,
			kTextClipboard,
			kTextKeyMap,
			kIMEManager,
			kXMLSupport,
			kZlibSupport = 29,
			kFontCompactorParams,
			kImagePackerParams,
			kAudio,
			kVideo,
			kTestStream,
			kSharedObject,
			kLocSupport,

			kAS2Support = 38,
			kAS3Support
		};

		State(StateType a_type = StateType::kNone) :
			sType(a_type)
		{}

		[[nodiscard]] constexpr StateType GetStateType() const noexcept { return sType; }

	protected:
		// members
		StateType sType;  // 10
	};
	static_assert(sizeof(State) == 0x18);

	class __declspec(novtable) Translator :
		public State
	{
	public:
		class TranslateInfo;
		struct LineFormatDesc;

		enum class WordWrappingType : std::uint32_t
		{
			kDefault = 0,
			kAsian = 1 << 0,
			kProhibition = 1 << 1,
			kNoHangulWrap = 1 << 2,
			kHyphenation = 1 << 3,
			kCustom = 0x80
		};

		Translator() :
			State(StateType::kTranslator)
		{}

		explicit Translator(Flags<WordWrappingType> a_wwMode) :
			State(StateType::kTranslator), wwMode(a_wwMode)
		{}

		// The game's Translator adds four virtual functions (slots 01-04, the same on VR). They are not declared as
		// virtual here: these call the object's own, through its vtable.

		/**
		 * The translator's capability bits (Scaleform's name); the game's Translator and BSScaleformTranslator answer 0.
		 */
		[[nodiscard]] std::uint32_t GetCaps() const
		{
			return REL::RelocateVirtual<decltype(&Translator::GetCaps)>(0x01, 0x01, this);
		}

		/**
		 * Translates the text a_info holds (slot 02). The game's Translator does nothing; BSScaleformTranslator looks
		 * the key up in its translation map.
		 */
		void Translate(TranslateInfo* a_info)
		{
			REL::RelocateVirtual<decltype(&Translator::Translate)>(0x02, 0x02, this, a_info);
		}

		/**
		 * Scaleform's default word wrapping (slot 03), for the line a_desc describes, by wwMode. True when it chose
		 * where to wrap.
		 */
		bool OnWordWrapping(LineFormatDesc* a_desc)
		{
			return REL::RelocateVirtual<decltype(&Translator::OnWordWrapping)>(0x03, 0x03, this, a_desc);
		}

		/**
		 * Slot 04, unnamed in the 1.11.221 PDB: reads a_length characters of a_text and writes a_length characters to
		 * a_out (on some paths brackets ( ) [ ] < > { } swapped), each one's index in a_text to a_sourceIndex and a byte
		 * to a_flags. Returns a flag the body sets on its way.
		 */
		bool Unk_04(const wchar_t* a_text, std::size_t a_length, wchar_t* a_out, std::uint32_t* a_sourceIndex, std::uint8_t* a_flags)
		{
			return REL::RelocateVirtual<decltype(&Translator::Unk_04)>(0x04, 0x04, this, a_text, a_length, a_out, a_sourceIndex, a_flags);
		}

		// members
		Flags<WordWrappingType> wwMode;  // 18
	};
	static_assert(sizeof(Translator) == 0x20);

	class __declspec(novtable) ActionControl :
		public State  // 00
	{
	public:
		enum class ActionControlFlags : std::uint32_t
		{
			kVerbose = 0x01,
			kErrorSuppress = 0x02,
			kLogRootFilenames = 0x04,
			kLogChildFilenames = 0x08,
			kLogAllFilenames = 0x04 | 0x08,
			kLongFilenames = 0x10
		};

		ActionControl(Flags<ActionControlFlags> a_actionFlags = ActionControlFlags::kLogChildFilenames) :
			State(StateType::kActionControl), actionFlags(a_actionFlags)
		{}

		// members
		Flags<ActionControlFlags> actionFlags;  // 18
	};
	static_assert(sizeof(ActionControl) == 0x20);

	class __declspec(novtable) UserEventHandler :
		public State  // 00
	{
	public:
		UserEventHandler() :
			State(StateType::kUserEventHandler)
		{}

		virtual void HandleEvent(class Movie* pmovie, const class Event& event) = 0;
	};
	static_assert(sizeof(UserEventHandler) == 0x18);

	class __declspec(novtable) FSCommandHandler :
		public State  // 00
	{
	public:
		FSCommandHandler() :
			State(StateType::kFSCommandHandler)
		{}

		virtual void HandleEvent(class Movie* pmovie, const class Event& event) = 0;
	};
	static_assert(sizeof(FSCommandHandler) == 0x18);

	struct ImageCreateInfo;

	/**
	 * Makes the images movies load. The game's instances carry state type 14, which isn't StateType's kImageCreator.
	 */
	class __declspec(novtable) ImageCreator :
		public State  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Scaleform__GFx__ImageCreator };

		// add
		virtual void*          LoadProtocolImage();                                                        // 01 - PDB: BSScaleformImageLoader::LoadProtocolImage(Scaleform::GFx::ImageCreateInfo const &,Scaleform::String const &)
		virtual void*          LoadImageFile();                                                            // 02 - PDB: Scaleform::GFx::ImageCreator::LoadImageFile(Scaleform::GFx::ImageCreateInfo const &,Scaleform::String const &)
		virtual void*          LoadExportedImage();                                                        // 03 - PDB: Scaleform::GFx::ImageCreator::LoadExportedImage(Scaleform::GFx::ImageCreateExportInfo const &,Scaleform::String const &)
		virtual Render::Image* CreateImage(const ImageCreateInfo& a_info, Render::ImageSource* a_source);  // 04
		virtual void           Unk_05();                                                                   // 05

		// members
		Ptr<Render::TextureManager> textureManager;  // 18
	};
	static_assert(sizeof(ImageCreator) == 0x20);

	class __declspec(novtable) StateBag :
		public FileTypeConstants  // 00
	{
	protected:
		// add
		virtual StateBag* GetStateBagImpl() const { return nullptr; }  // 00

	public:
		virtual ~StateBag() = default;  // 01

		// NOLINTNEXTLINE(misc-no-recursion)
		virtual void SetState(State::StateType a_stateType, State* a_state)  // 02
		{
			assert(a_state ? true : a_state->GetStateType() == a_stateType);
			const auto bag = GetStateBagImpl();
			if (bag) {
				bag->SetState(a_stateType, a_state);
			}
		}

		// NOLINTNEXTLINE(misc-no-recursion)
		virtual State* GetStateAddRef(State::StateType a_stateType) const  // 03
		{
			const auto bag = GetStateBagImpl();
			return bag ? bag->GetStateAddRef(a_stateType) : nullptr;
		}

		virtual void GetStatesAddRef(State** a_states, const State::StateType* a_stateTypes, std::uint32_t a_count) const  // 04
		{
			const auto bag = GetStateBagImpl();
			if (bag) {
				bag->GetStatesAddRef(a_states, a_stateTypes, a_count);
			}
		}
	};
	static_assert(sizeof(StateBag) == 0x8);

	struct ExporterInfo
	{
	public:
		enum class ExportFlagConstants : std::uint32_t
		{
			kGlyphTexturesExported = 1 << 0,
			kGradientTexturesExported = 1 << 1,
			kGlyphsStripped = 1 << 4
		};

		// members
		Flags<FileTypeConstants::FileFormatType> format;       // 00
		const char*                              prefix;       // 08
		const char*                              swfName;      // 10
		std::uint16_t                            version;      // 18
		Flags<ExportFlagConstants>               exportFlags;  // 1C
	};
	static_assert(sizeof(ExporterInfo) == 0x20);

	class __declspec(novtable) Loader :
		public StateBag  // 00
	{
	public:
		enum class LoadConstants : std::uint32_t
		{
			kAll = 0,
			kWaitCompletion = 1 << 0,
			kWaitFrame1 = 1 << 1,
			kOrdered = 1 << 4,
			kOnThread = 1 << 6,
			kKeepBindData = 1 << 7,
			kImageFiles = 1 << 16,
			kDisableSWF = 1 << 19,
			kDisableImports = 1 << 20,
			kQuietOpen = 1 << 21,

			kDebugHeap = 1 << 28
		};

		// NOLINTNEXTLINE(modernize-use-override)
		virtual ~Loader();  // 00

		// add
		virtual bool CheckTagLoader(std::int32_t a_tagType) const;  // 04

		[[nodiscard]] MovieDef* CreateMovie(const char* a_filename, Flags<LoadConstants> a_loadConstants = LoadConstants::kAll, std::size_t a_memoryArena = 0)
		{
			using func_t = decltype(&Loader::CreateMovie);
			static REL::Relocation<func_t> func{ REL::RelocationID(912291, 2284723) };
			return func(this, a_filename, a_loadConstants, a_memoryArena);
		}

		// members
		LoaderImpl*          impl;               // 08
		ResourceLib*         strongResourceLib;  // 10
		Flags<LoadConstants> defLoadFlags;       // 18
	};
	static_assert(sizeof(Loader) == 0x20);

	class System :
		public Scaleform::System  // 0
	{
	public:
		/**
		 * Scaleform's teardown at exit (a jump to Scaleform::System::Destroy): it destroys the global heap, so it is
		 * never called while the game runs.
		 */
		static void Destroy()
		{
			using func_t = decltype(&System::Destroy);
			static REL::Relocation<func_t> func{ REL::VariantID(20550, 2722366, 0x20C9BF0) };  // VR: tested
			return func();
		}
	};
	static_assert(std::is_empty_v<System>);

	/**
	 * A Scaleform::GFx::State of the engine's. It adds no fields to Scaleform::GFx::State.
	 */
	class __declspec(novtable) FileOpenerBase :
		public Scaleform::GFx::State  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Scaleform__GFx__FileOpenerBase };
		static constexpr auto VTABLE{ VTABLE::Scaleform__GFx__FileOpenerBase };

		// add
		virtual void*        OpenFile();                            // 01 - PDB: BSScaleformFileOpener::OpenFile(char*,int,int)
		virtual std::int64_t GetFileModifyTime(const char* a_url);  // 02
		virtual void*        OpenFileEx();                          // 03 - PDB: BSScaleformFileOpener::OpenFileEx(char const *,Scaleform::Log *,int,int)
	};
	static_assert(sizeof(FileOpenerBase) == 0x18);

	/**
	 * A Scaleform::GFx::State of the engine's. It adds no fields to Scaleform::GFx::State.
	 */
	class __declspec(novtable) ZlibSupportBase :
		public Scaleform::GFx::State  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Scaleform__GFx__ZlibSupportBase };
		static constexpr auto VTABLE{ VTABLE::Scaleform__GFx__ZlibSupportBase };

		// add
		virtual void* CreateZlibFile();  // 01 - PDB: Scaleform::GFx::ZlibSupport::CreateZlibFile(Scaleform::File*)
		virtual void  InflateWrapper();  // 02 - PDB: Scaleform::GFx::ZlibSupport::InflateWrapper(Scaleform::GFx::Stream *,void *,int)
	};
	static_assert(sizeof(ZlibSupportBase) == 0x18);

	/**
	 * A Scaleform::GFx::ZlibSupportBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ZlibSupport :
		public Scaleform::GFx::ZlibSupportBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Scaleform__GFx__ZlibSupport };
		static constexpr auto VTABLE{ VTABLE::Scaleform__GFx__ZlibSupport };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(ZlibSupport) == 0x20);
}
