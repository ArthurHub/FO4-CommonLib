#pragma once

namespace RE
{
	class Actor;
	class BGSSaveLoadFile;
	class NiPoint3A;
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
		static constexpr REL::RelocationID ConstructorID{ 1194911, 2718152 };  // VR: checked
		static constexpr REL::RelocationID DestructorID{ 489977, 2228310 };    // VR: checked

		void SaveDataEndian(const void* a_data, std::uint32_t a_size)
		{
			using func_t = decltype(&BGSSaveGameBuffer::SaveDataEndian);
			static REL::Relocation<func_t> func{ REL::RelocationID(594281, 2228319) };  // VR: verified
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1274385, 2228312) };  // VR: tested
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
			using func_t = void (BGSSaveGameBuffer::*)(std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(621671, 2228317) };  // VR: tested
			return func(this, a_value);
		}

		/**
		 * Reserves one byte at the write position for a variable-size value written later with
		 * SaveVariableSizedValue(value, offset), and gives its offset.
		 */
		std::uint32_t StartVariableSizedValue()
		{
			using func_t = decltype(&BGSSaveGameBuffer::StartVariableSizedValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1153501, 2228316) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes a_value in the save's variable size at a_offset, the byte StartVariableSizedValue reserved: what
		 * follows it moves up when the value needs 2 or 4 bytes.
		 */
		void SaveVariableSizedValue(std::uint32_t a_value, std::uint32_t a_offset)
		{
			using func_t = void (BGSSaveGameBuffer::*)(std::uint32_t, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(169271, 2228318) };  // VR: tested
			return func(this, a_value, a_offset);
		}

		/**
		 * Writes a_size bytes of points (a_size / 16 of them) as 12 bytes each, the fourth float left out.
		 * a_valueSize isn't read.
		 */
		void SaveData(const NiPoint3A* a_points, std::uint32_t a_size, std::uint32_t a_valueSize)
		{
			using func_t = void (BGSSaveGameBuffer::*)(const NiPoint3A*, std::uint32_t, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(580436, 2228321) };  // VR: tested
			return func(this, a_points, a_size, a_valueSize);
		}

		/**
		 * Copies a_size bytes to a_offset in the buffer, not at the write position, which moves up to its end when it
		 * is past it. a_unk4 isn't read.
		 */
		void SaveDataToBuffer(const void* a_data, std::uint32_t a_size, std::uint32_t a_offset, bool a_unk4)
		{
			using func_t = decltype(&BGSSaveGameBuffer::SaveDataToBuffer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1098639, 2228322) };  // VR: tested
			return func(this, a_data, a_size, a_offset, a_unk4);
		}

		/**
		 * Moves the bytes from a_offset to the write position a_shift bytes up (the buffer grows to fit) and the write
		 * position with them; in simulated mode only the position moves. SaveVariableSizedValue(value, offset) uses it.
		 */
		void ShiftBuffer(std::uint32_t a_offset, std::int32_t a_shift)
		{
			using func_t = decltype(&BGSSaveGameBuffer::ShiftBuffer);
			static REL::Relocation<func_t> func{ REL::RelocationID(991251, 2228324) };  // VR: tested
			return func(this, a_offset, a_shift);
		}

		// members
		void*         buffer;          // 08
		std::uint32_t size;            // 10 - how many bytes the buffer has room for
		std::uint32_t bufferPosition;  // 14 - how many of them are written
	};
	static_assert(sizeof(BGSSaveGameBuffer) == 0x18);

	/**
	 * A BGSSaveGameBuffer of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSSaveFormBuffer :
		public BGSSaveGameBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSaveFormBuffer };
		static constexpr auto VTABLE{ VTABLE::BGSSaveFormBuffer };

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(BGSSaveFormBuffer) == 0x30);
}
