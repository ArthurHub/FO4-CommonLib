#pragma once

namespace RE
{
	class hkClass;
	class NiStream;

	/**
	 * How the Havok objects in a NIF are read and written: as packfiles, one block of bytes for each. The engine's functions, no object.
	 */
	struct bhkStream
	{
	public:
		/**
		 * The platform a packfile is laid out for. The names are ours.
		 */
		enum class SaveBinaryLayout : std::uint32_t
		{
			k64Bit = 0,         // this game's own
			k32Bit = 1,         // pointers of 4 bytes
			k64BitReusePad = 2  // pointers of 8 bytes, members of a derived class in its base's padding
		};

		/**
		 * Reads one block into a new object of a_class, the platform's layout and Havok's version brought up to the game's. Returns how
		 * many bytes it took from the stream.
		 */
		static std::uint32_t LoadBinary(NiStream& a_stream, void*& a_object, const hkClass& a_class)
		{
			using func_t = decltype(&bhkStream::LoadBinary);
			static REL::Relocation<func_t> func{ REL::VariantID(928590, 2278474, 0x1E42F10) };  // VR: checked
			return func(a_stream, a_object, a_class);
		}

		/**
		 * Writes an object and all it points to as one block in the layout SetSaveTargetLayout has set: its size in 4 bytes, then the
		 * packfile. A null object is a size of 0. Returns how many bytes that were.
		 */
		static std::uint32_t SaveBinary(NiStream& a_stream, const void* a_object, const hkClass& a_class)
		{
			using func_t = decltype(&bhkStream::SaveBinary);
			static REL::Relocation<func_t> func{ REL::VariantID(1567933, 2278473, 0x1E42D20) };  // VR: checked
			return func(a_stream, a_object, a_class);
		}

		/**
		 * The layout SaveBinary writes, for the whole game.
		 */
		[[nodiscard]] static SaveBinaryLayout GetSaveTargetLayout()
		{
			using func_t = decltype(&bhkStream::GetSaveTargetLayout);
			static REL::Relocation<func_t> func{ REL::RelocationID(1518924, 2278463) };  // VR: checked
			return func();
		}

		/**
		 * Sets the layout. Put the old one back after the save.
		 */
		static void SetSaveTargetLayout(SaveBinaryLayout a_layout)
		{
			using func_t = decltype(&bhkStream::SetSaveTargetLayout);
			static REL::Relocation<func_t> func{ REL::RelocationID(1079894, 2278462) };  // VR: checked
			return func(a_layout);
		}
	};
}
