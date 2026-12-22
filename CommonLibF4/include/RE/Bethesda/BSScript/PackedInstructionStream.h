#pragma once

namespace RE
{
	namespace BSScript
	{
		namespace ByteCode
		{
			struct PackedInstructionStream
			{
			public:
				class InstructionFunctor;
				PackedInstructionStream();
				PackedInstructionStream(
					void*         a_instructions,
					std::uint32_t a_numInstrBits,
					std::uint16_t a_jumpTargetBitCount,
					std::int8_t   a_localVariableBitCount,
					std::int8_t   a_memberVariableBitCount);

				// members
				std::uint32_t numInstructionBits;      // 00
				std::uint16_t jumpTargetBitCount;      // 04
				std::int8_t   localVariableBitCount;   // 06
				std::int8_t   memberVariableBitCount;  // 07
				void*         instructions;            // 08
			};
			static_assert(sizeof(PackedInstructionStream) == 0x10);
		}
	}

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSScript::ByteCode::PackedInstructionStream::InstructionFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSScript__ByteCode__PackedInstructionStream__InstructionFunctor };
		static constexpr auto VTABLE{ VTABLE::BSScript__ByteCode__PackedInstructionStream__InstructionFunctor };

		// add
		virtual ~InstructionFunctor();  // 00
		virtual void Unk_01();          // 01
		virtual void Unk_02();          // 02
	};
	static_assert(sizeof(BSScript::ByteCode::PackedInstructionStream::InstructionFunctor) == 0x8);
}
