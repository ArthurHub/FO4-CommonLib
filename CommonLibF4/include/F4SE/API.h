#pragma once

namespace F4SE
{
	using PluginHandle = std::uint32_t;

	class PreLoadInterface;
	class LoadInterface;

	struct PluginInfo;

	class MessagingInterface;
	class ScaleformInterface;
	class PapyrusInterface;
	class SerializationInterface;
	class TaskInterface;
	class ObjectInterface;
	class TrampolineInterface;

	/**
	 * What F4SE::Init sets up beside the interfaces. libxse's logRotate and hook have no counterpart here.
	 * Init(a_intfc, {}) calls the bool overload with false, which turns the log off: pass InitInfo{} to get the defaults.
	 */
	struct InitInfo
	{
		bool log{ true };
#ifndef NDEBUG
		spdlog::level::level_enum logLevel{ spdlog::level::debug };
#else
		spdlog::level::level_enum logLevel{ spdlog::level::info };
#endif
		const char* logName{ nullptr };     // the log file's name without ".log"; the plugin's name when null
		const char* logPattern{ nullptr };  // spdlog's pattern; "[%T.%e] [%=5t] [%L] %v" when null
		bool        trampoline{ false };    // allocate the trampoline (AllocTrampoline) of trampolineSize bytes
		std::size_t trampolineSize{ 0 };
	};

	void Init(const LoadInterface* a_intfc, bool a_log = true) noexcept;
	void Init(const LoadInterface* a_intfc, const InitInfo& a_info) noexcept;
	void Init(const PreLoadInterface* a_intfc, const InitInfo& a_info = {}) noexcept;

	[[nodiscard]] std::string_view GetPluginName() noexcept;
	[[nodiscard]] std::string_view GetPluginAuthor() noexcept;
	[[nodiscard]] REL::Version     GetPluginVersion() noexcept;

	[[nodiscard]] REL::Version              GetF4SEVersion() noexcept;
	[[nodiscard]] PluginHandle              GetPluginHandle() noexcept;
	[[nodiscard]] std::uint32_t             GetReleaseIndex() noexcept;
	[[nodiscard]] std::optional<PluginInfo> GetPluginInfo(std::string_view a_plugin) noexcept;
	[[nodiscard]] std::string_view          GetSaveFolderName() noexcept;

	[[nodiscard]] const MessagingInterface*     GetMessagingInterface() noexcept;
	[[nodiscard]] const ScaleformInterface*     GetScaleformInterface() noexcept;
	[[nodiscard]] const PapyrusInterface*       GetPapyrusInterface() noexcept;
	[[nodiscard]] const SerializationInterface* GetSerializationInterface() noexcept;
	[[nodiscard]] const TaskInterface*          GetTaskInterface() noexcept;
	[[nodiscard]] const ObjectInterface*        GetObjectInterface() noexcept;
	[[nodiscard]] const TrampolineInterface*    GetTrampolineInterface() noexcept;

	void AllocTrampoline(std::size_t a_size) noexcept;
}
