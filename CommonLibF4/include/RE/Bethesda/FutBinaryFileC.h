#pragma once

namespace RE
{
	/**
	 * The FaceGen SDK's binary file: 0x50 with the same offsets on all four runtimes (sized delete on 1.10.984 and later,
	 * the same furthest byte in its own code on 1.10.163 and VR). Its fields are not mapped.
	 */
	class __declspec(novtable) FutBinaryFileC
	{
	public:
		static constexpr auto RTTI{ RTTI::FutBinaryFileC };
		static constexpr auto VTABLE{ VTABLE::FutBinaryFileC };

		// add
		virtual ~FutBinaryFileC();                                                                   // 00
		virtual void OpenForRead();                                                                  // 01 - PDB: FutBinaryFileC::openForRead(std::string&)
		virtual bool OpenForOverwrite(std::string& a_string);                                        // 02
		virtual void OpenForUpdate();                                                                // 03 - PDB: FutBinaryFileC::openForUpdate(std::string&)
		virtual void OpenForAppend();                                                                // 04 - PDB: FutBinaryFileC::openForAppend(std::string&)
		virtual bool WriteHeader(void* a_object, std::uint32_t a_number1, std::uint32_t a_number2);  // 05
		virtual bool ReadHeader(void* a_object, std::uint32_t a_number1, std::uint32_t a_number2);   // 06
		virtual void Write();                                                                        // 07 - PDB: FutBinaryFileC::write(void*,uint,uint)
		virtual bool Read(void* a_object, std::uint32_t a_number1, std::uint32_t a_number2);         // 08
		virtual bool Seek(std::int32_t a_number);                                                    // 09
		virtual void Close();                                                                        // 0A
		virtual void Unk_0B();                                                                       // 0B

		// members
		std::uint8_t unk08[0x48];  // 08
	};
	static_assert(sizeof(FutBinaryFileC) == 0x50);

	/**
	 * A FutBinaryFileC over a BSResource stream: 0x58 with the same offsets on all four runtimes (its constructor, sized
	 * delete on 1.10.984 and later). Its fields are not mapped.
	 */
	class __declspec(novtable) BSResourceFaceGenBinaryFile :
		public FutBinaryFileC  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResourceFaceGenBinaryFile };
		static constexpr auto VTABLE{ VTABLE::BSResourceFaceGenBinaryFile };

		// members
		std::uint8_t unk50[0x8];  // 50
	};
	static_assert(sizeof(BSResourceFaceGenBinaryFile) == 0x58);
}
