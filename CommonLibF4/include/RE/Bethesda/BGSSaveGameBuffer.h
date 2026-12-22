#pragma once

namespace RE
{
	class Actor;
	class BGSSaveLoadFile;
	class TESForm;
	class TESObjectREFR;

	// The buffer BGSSaveGameBuffer writes into.
	class BGSSaveLoadBuffer
	{
	public:
		// members
		char* buffer;  // 00
	};
	static_assert(sizeof(BGSSaveLoadBuffer) == 0x08);

	class __declspec(novtable) BGSSaveGameBuffer
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSaveGameBuffer };
		static constexpr auto VTABLE{ VTABLE::BGSSaveGameBuffer };

		virtual ~BGSSaveGameBuffer();

		// add
		virtual TESForm*       GetForm();       // 01 - { return nullptr; }
		virtual TESObjectREFR* GetReference();  // 02 - { return nullptr; }
		virtual Actor*         GetActor();      // 03 - { return nullptr; }

		// The constructor and destructor's IDs: FalloutVRESL builds its own buffers with them.
		static constexpr REL::RelocationID ConstructorID{ 1194911, 2718152 };  // VR: tested
		static constexpr REL::RelocationID DestructorID{ 489977, 2228310 };    // VR: tested

		void SaveDataEndian(const void* a_data, std::uint32_t a_size)
		{
			using func_t = decltype(&BGSSaveGameBuffer::SaveDataEndian);
			static REL::Relocation<func_t> func{ REL::RelocationID(594281, 2228319) };  // VR: tested
			return func(this, a_data, a_size);
		}

		/**
		 * Makes room for a_size bytes in all: the buffer grows (on the save's scrap heap) when it is smaller.
		 */
		void ExpandBuffer(std::uint32_t a_size)
		{
			using func_t = decltype(&BGSSaveGameBuffer::ExpandBuffer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1443998, 2228323) };  // VR: tested
			return func(this, a_size);
		}

		/**
		 * Writes the buffer to a save file: its size (4 bytes), then its bytes. Writes nothing while the save
		 * manager only measures (BGSSaveLoadManager::simulatedMode).
		 */
		void Save(BGSSaveLoadFile* a_file)
		{
			using func_t = decltype(&BGSSaveGameBuffer::Save);
			static REL::Relocation<func_t> func{ REL::RelocationID(1274385, 2228312) };  // VR: checked
			return func(this, a_file);
		}

		/**
		 * Writes a form's ID as the save writes them: 3 bytes, a BGSNumericIDIndex the save's form ID map turns
		 * back into the ID. Writes nothing in simulated mode, but moves on.
		 */
		void SaveFormID(TESForm* a_form)
		{
			using func_t = void (BGSSaveGameBuffer::*)(TESForm*);
			static REL::Relocation<func_t> func{ REL::RelocationID(556001, 2228314) };  // VR: tested
			return func(this, a_form);
		}

		/**
		 * SaveFormID for a form ID.
		 */
		void SaveFormID(std::uint32_t a_formID)
		{
			using func_t = void (BGSSaveGameBuffer::*)(std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(210458, 2228313) };  // VR: tested
			return func(this, a_formID);
		}

		/**
		 * Writes a string: its length (2 bytes), then its characters, without the terminator.
		 */
		void SaveString(const char* a_string)
		{
			using func_t = decltype(&BGSSaveGameBuffer::SaveString);
			static REL::Relocation<func_t> func{ REL::RelocationID(1339841, 2228315) };  // VR: tested
			return func(this, a_string);
		}

		/**
		 * Writes a_value in the save's variable size (1, 2 or 4 bytes, the low 2 bits say which).
		 */
		void SaveVariableSizedValue(std::uint32_t a_value)
		{
			using func_t = decltype(&BGSSaveGameBuffer::SaveVariableSizedValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(621671, 2228317) };  // VR: tested
			return func(this, a_value);
		}

		// members
		void*         buffer;          // 08
		std::uint32_t size;            // 10
		std::uint32_t bufferPosition;  // 14
	};
	static_assert(sizeof(BGSSaveGameBuffer) == 0x18);
}
