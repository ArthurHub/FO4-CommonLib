#pragma once

#include "RE/Bethesda/BSScript/Internal/IFuncCallQuery.h"

namespace RE
{
	class BSBitReader;

	namespace BSScript
	{
		class ErrorLogger;
		class Stack;
		class StackFrame;

		namespace Internal
		{
			class VirtualMachine;

			class __declspec(novtable) CodeTasklet :
				public IFuncCallQuery  // 00
			{
			public:
				static constexpr auto RTTI{ RTTI::BSScript__Internal__CodeTasklet };
				static constexpr auto VTABLE{ VTABLE::BSScript__Internal__CodeTasklet };

				enum class OpCode : std::uint32_t
				{
					kNOP,
					kIADD,
					kFADD,
					kISUB,
					kFSUB,
					kIMUL,
					kFMUL,
					kIDIV,
					kFDIV,
					kIMOD,
					kNOT,
					kINEG,
					kFNEG,
					kASSIGN,
					kCAST,
					kCMP_EQ,
					kCMP_LT,
					kCMP_LTE,
					kCMP_GT,
					kCMP_GTE,
					kJMP,
					kJMPT,
					kJMPF,
					kCALLMETHOD,
					kCALLPARENT,
					kCALLSTATIC,
					kRETURN,
					kSTRCAT,
					kPROPGET,
					kPROPSET,
					kARRAY_CREATE,
					kARRAY_LENGTH,
					kARRAY_GETELEMENT,
					kARRAY_SETELEMENT,
					kARRAY_FINDELEMENT,
					kARRAY_RFINDELEMENT,
					kIS,
					kSTRUCT_CREATE,
					kSTRUCT_GET,
					kSTRUCT_SET,
					kARRAY_FINDSTRUCT,
					kARRAY_RFINDSTRUCT,
					kARRAY_ADD,
					kARRAY_INSERT,
					kARRAY_REMOVELAST,
					kARRAY_REMOVE,
					kARRAY_CLEAR
				};

				enum class ResumeReason
				{
					kNotResuming = 0,
					kNotResumingNoIncrement = 1,
					kInitialStart = 2,
					kFunctionReturn = 3,
					kRetryInstruction = 4,
					kFunctionCall = 5
				};

				virtual ~CodeTasklet();  // 00

				// override (IFuncCallQuery)
				virtual bool GetFunctionCallInfo(
					CallType&                        a_callType,
					BSTSmartPointer<ObjectTypeInfo>& a_objectTypeInfo,
					BSFixedString&                   a_name,
					Variable&                        a_self,
					BSScrapArray<Variable>&          a_args) const override;  // 01

				/**
				 * Runs the instruction that makes a struct.
				 */
				void HandleStructCreate(BSBitReader& a_reader)
				{
					using func_t = decltype(&CodeTasklet::HandleStructCreate);
					static REL::Relocation<func_t> func{ REL::RelocationID(587593, 2315700) };  // VR: checked
					return func(this, a_reader);
				}

				/**
				 * Runs the stack's instructions until the function ends, waits or has used up its share, then says so to the VM.
				 */
				void Process()
				{
					using func_t = decltype(&CodeTasklet::Process);
					static REL::Relocation<func_t> func{ REL::RelocationID(614585, 2315660) };  // VR: checked
					return func(this);
				}

				/**
				 * Ends the function the tasklet runs, with a_result. True when the caller goes on in this tasklet, with a_reader at its next
				 * instruction. 1.10.984 and later have it inlined in Process: a hook on it sees nothing there.
				 */
				bool ReturnFromFunction(const Variable& a_result, BSBitReader& a_reader)
				{
					using func_t = decltype(&CodeTasklet::ReturnFromFunction);
					static REL::Relocation<func_t> func{ REL::RelocationID(891214, 2315661) };  // VR: checked
					return func(this, a_result, a_reader);
				}

				/**
				 * Runs the instruction that makes an array; more than 128 elements are an error.
				 */
				void HandleArrayCreate(BSBitReader& a_reader)
				{
					using func_t = decltype(&CodeTasklet::HandleArrayCreate);
					static REL::Relocation<func_t> func{ REL::RelocationID(1337567, 2315689) };  // VR: checked
					return func(this, a_reader);
				}

				/**
				 * Runs the instruction that adds a value once or more at an array's end; more than 128 elements are an error.
				 */
				void HandleArrayAddElements(BSBitReader& a_reader)
				{
					using func_t = decltype(&CodeTasklet::HandleArrayAddElements);
					static REL::Relocation<func_t> func{ REL::RelocationID(1553607, 2315695) };  // VR: checked
					return func(this, a_reader);
				}

				/**
				 * Runs the instruction that puts an element into an array at an index; more than 128 elements are an error.
				 */
				void HandleArrayInsertElement(BSBitReader& a_reader)
				{
					using func_t = decltype(&CodeTasklet::HandleArrayInsertElement);
					static REL::Relocation<func_t> func{ REL::RelocationID(1311834, 2315696) };  // VR: checked
					return func(this, a_reader);
				}

				// members
				Stack*                                    stack;                    // 10
				VirtualMachine*                           vm;                       // 18
				ErrorLogger*                              errorLogger;              // 20
				REX::EnumSet<ResumeReason, std::uint32_t> resumeReason;             // 28
				std::uint32_t                             pad2C;                    // 2C
				StackFrame*                               topFrame;                 // 30
				std::uint32_t                             frameMemoryPage;          // 38
				std::int8_t                               jumpBitCount;             // 3C
				std::int8_t                               localVarBitCount;         // 3D
				std::int8_t                               memberVarBitCount;        // 3E
				std::uint8_t                              pad3F;                    // 3F
				std::uint32_t                             instructionDataBitCount;  // 40
				std::uint32_t                             pad44;                    // 44
				const void*                               instructionDataStart;     // 48
			};
			static_assert(sizeof(CodeTasklet) == 0x50);
		}
	}

	/**
	 * Reads a function's packed instructions bit by bit. Its fields are not mapped.
	 */
	class BSBitReader
	{
	public:
	};
}
