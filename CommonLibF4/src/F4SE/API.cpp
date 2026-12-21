#include "F4SE/API.h"

#include "F4SE/Interfaces.h"
#include "F4SE/Logger.h"
#include "F4SE/Trampoline.h"

namespace F4SE
{
	namespace detail
	{
		struct APIStorage
		{
		public:
			APIStorage(const APIStorage&) = delete;
			APIStorage(APIStorage&&) = delete;

			APIStorage& operator=(const APIStorage&) = delete;
			APIStorage& operator=(APIStorage&&) = delete;

			[[nodiscard]] static APIStorage& get() noexcept
			{
				static APIStorage singleton;
				return singleton;
			}

			std::string_view pluginName{};
			std::string_view pluginAuthor{};
			REL::Version     pluginVersion{};

			REL::Version                                     f4seVersion{};
			PluginHandle                                     pluginHandle{ static_cast<PluginHandle>(-1) };
			std::uint32_t                                    releaseIndex{ 0 };
			std::function<const void*(F4SEAPI)(const char*)> pluginInfoAccessor;
			std::string_view                                 saveFolderName{};

			std::once_flag logOnce;
			std::once_flag trampolineOnce;

			MessagingInterface*     messagingInterface{ nullptr };
			ScaleformInterface*     scaleformInterface{ nullptr };
			PapyrusInterface*       papyrusInterface{ nullptr };
			SerializationInterface* serializationInterface{ nullptr };
			TaskInterface*          taskInterface{ nullptr };
			ObjectInterface*        objectInterface{ nullptr };
			TrampolineInterface*    trampolineInterface{ nullptr };

		private:
			APIStorage() noexcept = default;
			~APIStorage() noexcept = default;
		};

		template <class T, class Interface>
		T* QueryInterface(const Interface* a_intfc, std::uint32_t a_id) noexcept
		{
			auto result = static_cast<T*>(a_intfc->QueryInterface(a_id));
			if (result && result->Version() > T::kVersion) {
				log::warn("interface definition is out of date");
			}
			return result;
		}
	}

	namespace detail
	{
		/**
		 * What both Init overloads read off F4SE's interface, then the log and the trampoline once per session.
		 * GetPluginInfo is F4SE 0.6.22's (flat): F4SEVR 0.6.21's interface ends before it.
		 */
		void InitCommon(const F4SE::QueryInterface& a_intfc, const InitInfo& a_info)
		{
			(void)REL::Module::get();
			(void)REL::IDDB::get();

			auto& storage = APIStorage::get();
			if (const auto pluginVersionData = PluginVersionData::GetSingleton()) {
				storage.pluginName = pluginVersionData->GetPluginName();
				storage.pluginAuthor = pluginVersionData->GetAuthorName();
				storage.pluginVersion = pluginVersionData->GetPluginVersion();
			}

			storage.f4seVersion = a_intfc.F4SEVersion();
			storage.pluginHandle = a_intfc.GetPluginHandle();
			storage.releaseIndex = a_intfc.GetReleaseIndex();
			if (!REL::Module::IsVR() && storage.f4seVersion >= REL::Version(0, 6, 22, 0)) {
				storage.pluginInfoAccessor = reinterpret_cast<const F4SEInterface&>(a_intfc).GetPluginInfo;
			}
			storage.saveFolderName = a_intfc.GetSaveFolderName();

			if (a_info.log) {
				std::call_once(storage.logOnce, [&]() {
					log::init(a_info);
					log::info("{} v{}", GetPluginName(), GetPluginVersion());
				});
			}
		}

		void InitTrampoline(const InitInfo& a_info)
		{
			if (a_info.trampoline && a_info.trampolineSize > 0) {
				std::call_once(APIStorage::get().trampolineOnce, [&]() { AllocTrampoline(a_info.trampolineSize); });
			}
		}
	}

	void Init(const LoadInterface* a_intfc, const bool a_log) noexcept
	{
		InitInfo info;
		info.log = a_log;
		Init(a_intfc, info);
	}

	/**
	 * Called in F4SEPlugin_Preload (flat F4SE 0.7.0+ only): reads F4SE's interface, starts the log and gets the trampoline
	 * interface. F4SEPlugin_Load's Init then gets the rest.
	 */
	void Init(const PreLoadInterface* a_intfc, const InitInfo& a_info) noexcept
	{
		if (!a_intfc) {
			stl::report_and_fail("interface is null"sv);
		}

		detail::InitCommon(*a_intfc, a_info);
		detail::APIStorage::get().trampolineInterface = detail::QueryInterface<TrampolineInterface>(a_intfc, PreLoadInterface::kTrampoline);
		detail::InitTrampoline(a_info);
	}

	/**
	 * Called in F4SEPlugin_Load: reads F4SE's interface and its interfaces, starts the log (once, also after a preload
	 * Init) and allocates the trampoline a_info asks for.
	 */
	void Init(const LoadInterface* a_intfc, const InitInfo& a_info) noexcept
	{
		if (!a_intfc) {
			stl::report_and_fail("interface is null"sv);
		}

		auto& storage = detail::APIStorage::get();
		detail::InitCommon(*a_intfc, a_info);

		storage.messagingInterface = detail::QueryInterface<MessagingInterface>(a_intfc, LoadInterface::kMessaging);
		storage.scaleformInterface = detail::QueryInterface<ScaleformInterface>(a_intfc, LoadInterface::kScaleform);
		storage.papyrusInterface = detail::QueryInterface<PapyrusInterface>(a_intfc, LoadInterface::kPapyrus);
		storage.serializationInterface = detail::QueryInterface<SerializationInterface>(a_intfc, LoadInterface::kSerialization);
		storage.taskInterface = detail::QueryInterface<TaskInterface>(a_intfc, LoadInterface::kTask);
		storage.objectInterface = detail::QueryInterface<ObjectInterface>(a_intfc, LoadInterface::kObject);
		storage.trampolineInterface = detail::QueryInterface<TrampolineInterface>(a_intfc, LoadInterface::kTrampoline);
		detail::InitTrampoline(a_info);
	}

	std::string_view GetPluginName() noexcept
	{
		return detail::APIStorage::get().pluginName;
	}

	std::string_view GetPluginAuthor() noexcept
	{
		return detail::APIStorage::get().pluginAuthor;
	}

	REL::Version GetPluginVersion() noexcept
	{
		return detail::APIStorage::get().pluginVersion;
	}

	REL::Version GetF4SEVersion() noexcept
	{
		return detail::APIStorage::get().f4seVersion;
	}

	PluginHandle GetPluginHandle() noexcept
	{
		return detail::APIStorage::get().pluginHandle;
	}

	std::uint32_t GetReleaseIndex() noexcept
	{
		return detail::APIStorage::get().releaseIndex;
	}

	std::optional<PluginInfo> GetPluginInfo(stl::zstring a_plugin) noexcept
	{
		const auto& accessor = detail::APIStorage::get().pluginInfoAccessor;
		if (accessor) {
			const auto result = accessor(a_plugin.data());
			if (result) {
				return *static_cast<const PluginInfo*>(result);
			}
		}

		log::warn("failed to get plugin info for {}", a_plugin);
		return std::nullopt;
	}

	std::string_view GetSaveFolderName() noexcept
	{
		return detail::APIStorage::get().saveFolderName;
	}

	const MessagingInterface* GetMessagingInterface() noexcept
	{
		return detail::APIStorage::get().messagingInterface;
	}

	const ScaleformInterface* GetScaleformInterface() noexcept
	{
		return detail::APIStorage::get().scaleformInterface;
	}

	const PapyrusInterface* GetPapyrusInterface() noexcept
	{
		return detail::APIStorage::get().papyrusInterface;
	}

	const SerializationInterface* GetSerializationInterface() noexcept
	{
		return detail::APIStorage::get().serializationInterface;
	}

	const TaskInterface* GetTaskInterface() noexcept
	{
		return detail::APIStorage::get().taskInterface;
	}

	const ObjectInterface* GetObjectInterface() noexcept
	{
		return detail::APIStorage::get().objectInterface;
	}

	const TrampolineInterface* GetTrampolineInterface() noexcept
	{
		return detail::APIStorage::get().trampolineInterface;
	}

	void AllocTrampoline(std::size_t a_size) noexcept
	{
		auto&      trampoline = GetTrampoline();
		const auto interface = GetTrampolineInterface();
		const auto mem = interface ? interface->AllocateFromBranchPool(a_size) : nullptr;
		if (mem) {
			trampoline.set_trampoline(mem, a_size);
		} else {
			trampoline.create(a_size);
		}
	}
}
