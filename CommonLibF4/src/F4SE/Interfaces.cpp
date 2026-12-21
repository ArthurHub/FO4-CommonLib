#include "F4SE/Interfaces.h"

#include "F4SE/API.h"
#include "F4SE/Logger.h"

#include "REX/W32/KERNEL32.h"

namespace F4SE
{
	/**
	 * The save folder F4SE names (0.7.1+, flat: "Fallout4", "Fallout4 GOG", ...), else the game's default one. Older F4SE
	 * and F4SEVR have no such member: their interface ends before it.
	 */
	std::string_view QueryInterface::GetSaveFolderName() const
	{
		const auto& proxy = GetProxy();
		const char* name = !REL::Module::IsVR() && F4SEVersion() >= REL::Version(0, 7, 1, 0) && proxy.GetSaveFolderName ? proxy.GetSaveFolderName() : nullptr;
		return name && name[0] ? std::string_view{ name } : (REL::Module::IsVR() ? "Fallout4VR"sv : "Fallout4"sv);
	}

	/**
	 * Whether the running F4SE has AddTaskPermanent: flat F4SE 0.7.0 and later. Its interface version didn't change
	 * with it, so the F4SE version is what tells; F4SE for 1.10.163 (0.6.23) and F4SEVR (0.6.21) lack it.
	 */
	bool TaskInterface::HasTaskPermanent() noexcept
	{
		return !REL::Module::IsVR() && GetF4SEVersion() >= REL::Version(0, 7, 0, 0);
	}

	/**
	 * Runs a_task on the game thread each time F4SE pumps the game's task queue, under F4SE's task lock, for the rest of
	 * the session: F4SE never deletes it. On 1.11.240 that is more than once a frame (three functions call ProcessTask,
	 * 2229181, Main::OnIdle among them), so a task that counts frames counts pumps. False, keeping a_task the caller's, when F4SE lacks it (see HasTaskPermanent). The task must not add
	 * another permanent task: F4SE is walking the list it would grow.
	 */
	bool TaskInterface::AddTaskPermanent(ITaskDelegate* a_task) const
	{
		if (!HasTaskPermanent()) {
			log::warn("F4SE {} has no permanent tasks"sv, GetF4SEVersion().string());
			return false;
		}
		GetProxy().AddTaskPermanent(a_task);
		return true;
	}

	bool TaskInterface::AddTaskPermanent(std::function<void()> a_task) const
	{
		const auto task = new TaskDelegate(std::move(a_task));
		if (!AddTaskPermanent(task)) {
			delete task;
			return false;
		}
		return true;
	}

	bool MessagingInterface::RegisterListener(EventCallback* a_handler, stl::zstring a_sender) const
	{
		const auto success =
			GetProxy().RegisterListener(
				GetPluginHandle(),
				a_sender.data(),
				a_handler);
		if (!success) {
			log::warn("failed to register listener for {}"sv, a_sender);
		}
		return success;
	}

	bool MessagingInterface::Dispatch(std::uint32_t a_messageType, void* a_data, std::uint32_t a_dataLen, const char* a_receiver) const
	{
		const auto success =
			GetProxy().Dispatch(
				GetPluginHandle(),
				a_messageType,
				a_data,
				a_dataLen,
				a_receiver);
		if (!success) {
			log::warn("failed to dispatch to {}"sv, (a_receiver ? a_receiver : "all listeners"));
		}
		return success;
	}

	bool ScaleformInterface::Register(stl::zstring a_name, RegisterCallback* a_callback) const
	{
		const auto success =
			GetProxy().Register(
				a_name.data(),
				a_callback);
		if (!success) {
			log::warn("failed to register {}"sv, a_name);
		}
		return success;
	}

	void SerializationInterface::SetUniqueID(std::uint32_t a_uid) const
	{
		GetProxy().SetUniqueID(
			GetPluginHandle(),
			a_uid);
	}

	void SerializationInterface::SetRevertCallback(EventCallback* a_callback) const
	{
		GetProxy().SetRevertCallback(
			GetPluginHandle(),
			a_callback);
	}

	void SerializationInterface::SetSaveCallback(EventCallback* a_callback) const
	{
		GetProxy().SetSaveCallback(
			GetPluginHandle(),
			a_callback);
	}

	void SerializationInterface::SetLoadCallback(EventCallback* a_callback) const
	{
		GetProxy().SetLoadCallback(
			GetPluginHandle(),
			a_callback);
	}

	void SerializationInterface::SetFormDeleteCallback(FormDeleteCallback* a_callback) const
	{
		GetProxy().SetFormDeleteCallback(
			GetPluginHandle(),
			a_callback);
	}

	bool SerializationInterface::WriteRecord(std::uint32_t a_type, std::uint32_t a_version, const void* a_buf, std::uint32_t a_length) const
	{
		const auto success =
			GetProxy().WriteRecord(
				a_type,
				a_version,
				a_buf,
				a_length);
		if (!success) {
			log::warn("failed to write record"sv);
		}
		return success;
	}

	bool SerializationInterface::OpenRecord(std::uint32_t a_type, std::uint32_t a_version) const
	{
		const auto success =
			GetProxy().OpenRecord(
				a_type,
				a_version);
		if (!success) {
			log::warn("failed to open record"sv);
		}
		return success;
	}

	bool SerializationInterface::WriteRecordData(const void* a_buf, std::uint32_t a_length) const
	{
		const auto success =
			GetProxy().WriteRecordData(
				a_buf,
				a_length);
		if (!success) {
			log::warn("failed to write record data"sv);
		}
		return success;
	}

	bool SerializationInterface::GetNextRecordInfo(std::uint32_t& a_type, std::uint32_t& a_version, std::uint32_t& a_length) const
	{
		return GetProxy().GetNextRecordInfo(
			std::addressof(a_type),
			std::addressof(a_version),
			std::addressof(a_length));
	}

	std::uint32_t SerializationInterface::ReadRecordData(void* a_buf, std::uint32_t a_length) const
	{
		const auto read =
			GetProxy().ReadRecordData(
				a_buf,
				a_length);
		if (read != a_length) {
			log::warn("failed to read full record data {}B of {}B"sv, read, a_length);
		}
		return read;
	}

	bool PapyrusInterface::Register(RegisterFunctions* a_callback) const
	{
		const auto success = GetProxy().Register(a_callback);
		if (!success) {
			log::warn("failed to register callback"sv);
		}
		return success;
	}

	void* TrampolineInterface::AllocateFromBranchPool(std::size_t a_size) const
	{
		const auto mem =
			GetProxy().AllocateFromBranchPool(
				GetPluginHandle(),
				a_size);
		if (!mem) {
			log::warn("failed to allocate from branch pool"sv);
		}
		return mem;
	}

	void* TrampolineInterface::AllocateFromLocalPool(std::size_t a_size) const
	{
		const auto mem =
			GetProxy().AllocateFromLocalPool(
				GetPluginHandle(),
				a_size);
		if (!mem) {
			log::warn("failed to allocate from local pool"sv);
		}
		return mem;
	}

	const PluginVersionData* PluginVersionData::GetSingleton() noexcept
	{
		return reinterpret_cast<const PluginVersionData*>(REX::W32::GetProcAddress(REX::W32::GetCurrentModule(), "F4SEPlugin_Version"));
	}
}
