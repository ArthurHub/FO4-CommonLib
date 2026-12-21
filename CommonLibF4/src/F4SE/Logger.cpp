#include "F4SE/Logger.h"
#include "F4SE/API.h"
#include "F4SE/Interfaces.h"

#include "REX/W32/OLE32.h"
#include "REX/W32/SHELL32.h"

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/msvc_sink.h>

namespace F4SE::log
{
	std::optional<std::filesystem::path> log_directory()
	{
		wchar_t*                                                       buffer{ nullptr };
		const auto                                                     result = REX::W32::SHGetKnownFolderPath(REX::W32::FOLDERID_Documents, REX::W32::KF_FLAG_DEFAULT, nullptr, std::addressof(buffer));
		std::unique_ptr<wchar_t[], decltype(&REX::W32::CoTaskMemFree)> knownPath(buffer, REX::W32::CoTaskMemFree);
		if (!knownPath || result != 0) {
			error("failed to get known folder path"sv);
			return std::nullopt;
		}

		std::filesystem::path path = knownPath.get();
		path /= std::format("My Games/{}/F4SE", F4SE::GetSaveFolderName());
		return path;
	}

	void init()
	{
		init(InitInfo{});
	}

	/**
	 * The plugin's log, in F4SE's folder of the game's documents, with a_info's name, level and pattern; the
	 * debugger's output too.
	 */
	void init(const InitInfo& a_info)
	{
		auto path = log_directory();
		if (!path)
			return;

		*path /= std::format("{}.log", a_info.logName ? std::string_view{ a_info.logName } : F4SE::GetPluginName());

		std::vector<spdlog::sink_ptr> sinks{
			std::make_shared<spdlog::sinks::basic_file_sink_mt>(path->string(), true),
			std::make_shared<spdlog::sinks::msvc_sink_mt>()
		};

		auto logger = std::make_shared<spdlog::logger>("global", sinks.begin(), sinks.end());
		logger->set_level(a_info.logLevel);
		logger->flush_on(a_info.logLevel);
		spdlog::set_default_logger(std::move(logger));
		spdlog::set_pattern(a_info.logPattern ? a_info.logPattern : "[%T.%e] [%=5t] [%L] %v");
	}
}
