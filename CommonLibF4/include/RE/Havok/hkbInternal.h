#pragma once

namespace RE::hkbInternal
{
	namespace LuaPlus
	{
		/**
		 * A file Havok Script's LuaPlus writes to. 0x18: the 1.10.984 / 1.11.240 sized delete; its own code reaches 0x11 on all four.
		 */
		class __declspec(novtable) LuaStateOutFile
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__LuaPlus__LuaStateOutFile };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__LuaPlus__LuaStateOutFile };

			// add
			virtual ~LuaStateOutFile();  // 00
			virtual void Unk_01();       // 01
			virtual void Unk_02();       // 02
			virtual void Unk_03();       // 03

			// members
			std::uint8_t unk08[0x10];  // 08
		};
		static_assert(sizeof(LuaStateOutFile) == 0x18);
	}

	namespace hks
	{
		/**
		 * An empty class: CodeGenerator's base at +8 by RTTI, with UnOperatorEnum at +9, so it is one byte.
		 */
		class BinOperatorEnum
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__BinOperatorEnum };
		};
		static_assert(sizeof(BinOperatorEnum) == 0x1);

		/**
		 * An empty class: CodeGenerator's base at +9 by RTTI, the byte after BinOperatorEnum.
		 */
		class UnOperatorEnum
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__UnOperatorEnum };
		};
		static_assert(sizeof(UnOperatorEnum) == 0x1);

		/**
		 * What Havok Script's parser hands each construct it reads to. Only a vtable: 8 by the sized delete; its own code reaches 8 on all four.
		 */
		class __declspec(novtable) CompilerParseAcceptor
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__CompilerParseAcceptor };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__CompilerParseAcceptor };

			// add
			virtual ~CompilerParseAcceptor();  // 00
			virtual void Unk_01();             // 01
			virtual void Unk_02();             // 02
			virtual void Unk_03();             // 03
			virtual void Unk_04();             // 04
			virtual void Unk_05();             // 05
			virtual void Unk_06();             // 06
			virtual void Unk_07();             // 07
			virtual void Unk_08();             // 08
			virtual void Unk_09();             // 09
			virtual void Unk_0A();             // 0A
			virtual void Unk_0B();             // 0B
			virtual void Unk_0C();             // 0C
			virtual void Unk_0D();             // 0D
			virtual void Unk_0E();             // 0E
			virtual void Unk_0F();             // 0F
			virtual void Unk_10();             // 10
			virtual void Unk_11();             // 11
			virtual void Unk_12();             // 12
			virtual void Unk_13();             // 13
			virtual void Unk_14();             // 14
			virtual void Unk_15();             // 15
			virtual void Unk_16();             // 16
			virtual void Unk_17();             // 17
			virtual void Unk_18();             // 18
			virtual void Unk_19();             // 19
			virtual void Unk_1A();             // 1A
			virtual void Unk_1B();             // 1B
			virtual void Unk_1C();             // 1C
			virtual void Unk_1D();             // 1D
			virtual void Unk_1E();             // 1E
			virtual void Unk_1F();             // 1F
			virtual void Unk_20();             // 20
			virtual void Unk_21();             // 21
			virtual void Unk_22();             // 22
			virtual void Unk_23();             // 23
			virtual void Unk_24();             // 24
			virtual void Unk_25();             // 25
			virtual void Unk_26();             // 26
			virtual void Unk_27();             // 27
			virtual void Unk_28();             // 28
			virtual void Unk_29();             // 29
			virtual void Unk_2A();             // 2A
			virtual void Unk_2B();             // 2B
			virtual void Unk_2C();             // 2C
			virtual void Unk_2D();             // 2D
			virtual void Unk_2E();             // 2E
			virtual void Unk_2F();             // 2F
			virtual void Unk_30();             // 30
			virtual void Unk_31();             // 31
			virtual void Unk_32();             // 32
			virtual void Unk_33();             // 33
			virtual void Unk_34();             // 34
			virtual void Unk_35();             // 35
			virtual void Unk_36();             // 36
			virtual void Unk_37();             // 37
			virtual void Unk_38();             // 38
			virtual void Unk_39();             // 39
			virtual void Unk_3A();             // 3A
			virtual void Unk_3B();             // 3B
			virtual void Unk_3C();             // 3C
			virtual void Unk_3D();             // 3D
			virtual void Unk_3E();             // 3E
			virtual void Unk_3F();             // 3F
			virtual void Unk_40();             // 40
			virtual void Unk_41();             // 41
			virtual void Unk_42();             // 42
			virtual void Unk_43();             // 43
			virtual void Unk_44();             // 44
			virtual void Unk_45();             // 45
			virtual void Unk_46();             // 46
			virtual void Unk_47();             // 47
			virtual void Unk_48();             // 48
			virtual void Unk_49();             // 49
			virtual void Unk_4A();             // 4A
			virtual void Unk_4B();             // 4B
			virtual void Unk_4C();             // 4C
			virtual void Unk_4D();             // 4D
			virtual void Unk_4E();             // 4E
			virtual void Unk_4F();             // 4F
			virtual void Unk_50();             // 50
			virtual void Unk_51();             // 51
			virtual void Unk_52();             // 52
			virtual void Unk_53();             // 53
			virtual void Unk_54();             // 54
			virtual void Unk_55();             // 55
			virtual void Unk_56();             // 56
			virtual void Unk_57();             // 57
			virtual void Unk_58();             // 58
			virtual void Unk_59();             // 59
			virtual void Unk_5A();             // 5A
			virtual void Unk_5B();             // 5B
			virtual void Unk_5C();             // 5C
			virtual void Unk_5D();             // 5D
			virtual void Unk_5E();             // 5E
			virtual void Unk_5F();             // 5F
			virtual void Unk_60();             // 60
			virtual void Unk_61();             // 61
			virtual void Unk_62();             // 62
			virtual void Unk_63();             // 63
			virtual void Unk_64();             // 64
			virtual void Unk_65();             // 65
			virtual void Unk_66();             // 66
			virtual void Unk_67();             // 67
			virtual void Unk_68();             // 68
			virtual void Unk_69();             // 69
			virtual void Unk_6A();             // 6A
			virtual void Unk_6B();             // 6B
			virtual void Unk_6C();             // 6C
			virtual void Unk_6D();             // 6D
			virtual void Unk_6E();             // 6E
			virtual void Unk_6F();             // 6F
			virtual void Unk_70();             // 70
			virtual void Unk_71();             // 71
			virtual void Unk_72();             // 72
			virtual void Unk_73();             // 73
			virtual void Unk_74();             // 74
			virtual void Unk_75();             // 75
			virtual void Unk_76();             // 76
			virtual void Unk_77();             // 77
			virtual void Unk_78();             // 78
			virtual void Unk_79();             // 79
			virtual void Unk_7A();             // 7A
			virtual void Unk_7B();             // 7B
			virtual void Unk_7C();             // 7C
			virtual void Unk_7D();             // 7D
			virtual void Unk_7E();             // 7E
			virtual void Unk_7F();             // 7F
			virtual void Unk_80();             // 80
			virtual void Unk_81();             // 81
			virtual void Unk_82();             // 82
			virtual void Unk_83();             // 83
			virtual void Unk_84();             // 84
			virtual void Unk_85();             // 85
			virtual void Unk_86();             // 86
			virtual void Unk_87();             // 87
			virtual void Unk_88();             // 88
			virtual void Unk_89();             // 89
			virtual void Unk_8A();             // 8A
			virtual void Unk_8B();             // 8B
			virtual void Unk_8C();             // 8C
			virtual void Unk_8D();             // 8D
			virtual void Unk_8E();             // 8E
			virtual void Unk_8F();             // 8F
			virtual void Unk_90();             // 90
			virtual void Unk_91();             // 91
			virtual void Unk_92();             // 92
			virtual void Unk_93();             // 93
		};
		static_assert(sizeof(CompilerParseAcceptor) == 0x8);

		/**
		 * Havok Script's code generator. 0x9320 by the sized delete; its constructor stores up to 0x9320 on all four.
		 */
		class __declspec(novtable) CodeGenerator :
			public CompilerParseAcceptor,  // 00
			public BinOperatorEnum,        // 08
			public UnOperatorEnum          // 09
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__CodeGenerator };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__CodeGenerator };

			// override, add
			~CodeGenerator() override;  // 00

			// members
			std::uint8_t pad0A[0x6];     // 0A
			std::uint8_t unk10[0x9310];  // 10
		};
		static_assert(sizeof(CodeGenerator) == 0x9320);

		/**
		 * The interface of a Havok Script compiler's state. Only a vtable: 8 by the sized delete.
		 */
		class __declspec(novtable) CompilerStateInterface
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__CompilerStateInterface };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__CompilerStateInterface };

			// add
			virtual ~CompilerStateInterface();  // 00
			virtual void Unk_01();              // 01
			virtual void Unk_02();              // 02
			virtual void Unk_03();              // 03
			virtual void Unk_04();              // 04
			virtual void Unk_05();              // 05
			virtual void Unk_06();              // 06
			virtual void Unk_07();              // 07
			virtual void Unk_08();              // 08
		};
		static_assert(sizeof(CompilerStateInterface) == 0x8);

		/**
		 * A CompilerStateInterface of Havok Script's. 0x20 by the sized delete; its own code reaches 0x20 on all four.
		 */
		class __declspec(novtable) SimpleCompilerState :
			public CompilerStateInterface  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__SimpleCompilerState };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__SimpleCompilerState };

			// override, add
			~SimpleCompilerState() override;  // 00
			virtual void Unk_09();            // 09

			// members
			std::uint8_t unk08[0x18];  // 08
		};
		static_assert(sizeof(SimpleCompilerState) == 0x20);

		/**
		 * Havok Script's preprocessor. 0x1A08 by the sized delete; its constructor stores up to 0x1A08 on all four.
		 */
		class __declspec(novtable) Preprocessor :
			public CompilerParseAcceptor  // 00
		{
		public:
			class PreprocessorStateProxy;

			static constexpr auto RTTI{ RTTI::hkbInternal__hks__Preprocessor };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__Preprocessor };

			// override, add
			~Preprocessor() override;  // 00

			// members
			std::uint8_t unk08[0x1A00];  // 08
		};
		static_assert(sizeof(Preprocessor) == 0x1A08);

		/**
		 * The compiler state the preprocessor works in. 0x28 by the sized delete; its own code reaches 0x28 on all four.
		 */
		class __declspec(novtable) Preprocessor::PreprocessorStateProxy :
			public SimpleCompilerState  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__Preprocessor__PreprocessorStateProxy };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__Preprocessor__PreprocessorStateProxy };

			// override, add
			~PreprocessorStateProxy() override;  // 00

			// members
			std::uint8_t unk20[0x8];  // 20
		};
		static_assert(sizeof(Preprocessor::PreprocessorStateProxy) == 0x28);

		/**
		 * The interface of a Havok Script profiler. 0x10 by the sized delete; its own code reaches 0x8 on all four.
		 */
		class __declspec(novtable) IProfiler
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__IProfiler };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__IProfiler };

			// add
			virtual ~IProfiler();   // 00
			virtual void Unk_01();  // 01
			virtual void Unk_02();  // 02
			virtual void Unk_03();  // 03
			virtual void Unk_04();  // 04

			// members
			std::uint8_t unk08[0x8];  // 08
		};
		static_assert(sizeof(IProfiler) == 0x10);

		/**
		 * A Havok Script profiler. 0x18 by the sized delete; its own code reaches 0x18 on all four.
		 */
		class __declspec(novtable) FrequencyProfiler :
			public IProfiler  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__FrequencyProfiler };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__FrequencyProfiler };

			// override, add
			~FrequencyProfiler() override;  // 00

			// members
			std::uint8_t unk10[0x8];  // 10
		};
		static_assert(sizeof(FrequencyProfiler) == 0x18);

		/**
		 * A Havok Script profiler. 0xF0 by the sized delete; its own code reaches 0x10 on all four.
		 */
		class __declspec(novtable) GettableProfiler :
			public IProfiler  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__GettableProfiler };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__GettableProfiler };

			// override, add
			~GettableProfiler() override;  // 00

			// members
			std::uint8_t unk10[0xE0];  // 10
		};
		static_assert(sizeof(GettableProfiler) == 0xF0);

		/**
		 * What walks Havok Script's heap, one function per kind of object. 0x18 by the sized delete (slot 1); its own code reaches 0x18 on all four.
		 */
		class __declspec(novtable) Visitor
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__Visitor };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__Visitor };

			// add
			virtual void Unk_00();  // 00
			virtual ~Visitor();     // 01
			virtual void Unk_02();  // 02
			virtual void Unk_03();  // 03
			virtual void Unk_04();  // 04
			virtual void Unk_05();  // 05
			virtual void Unk_06();  // 06
			virtual void Unk_07();  // 07
			virtual void Unk_08();  // 08
			virtual void Unk_09();  // 09
			virtual void Unk_0A();  // 0A
			virtual void Unk_0B();  // 0B
			virtual void Unk_0C();  // 0C
			virtual void Unk_0D();  // 0D
			virtual void Unk_0E();  // 0E
			virtual void Unk_0F();  // 0F
			virtual void Unk_10();  // 10
			virtual void Unk_11();  // 11
			virtual void Unk_12();  // 12
			virtual void Unk_13();  // 13
			virtual void Unk_14();  // 14
			virtual void Unk_15();  // 15
			virtual void Unk_16();  // 16
			virtual void Unk_17();  // 17
			virtual void Unk_18();  // 18
			virtual void Unk_19();  // 19
			virtual void Unk_1A();  // 1A
			virtual void Unk_1B();  // 1B
			virtual void Unk_1C();  // 1C
			virtual void Unk_1D();  // 1D
			virtual void Unk_1E();  // 1E
			virtual void Unk_1F();  // 1F
			virtual void Unk_20();  // 20
			virtual void Unk_21();  // 21
			virtual void Unk_22();  // 22
			virtual void Unk_23();  // 23
			virtual void Unk_24();  // 24
			virtual void Unk_25();  // 25
			virtual void Unk_26();  // 26
			virtual void Unk_27();  // 27
			virtual void Unk_28();  // 28
			virtual void Unk_29();  // 29
			virtual void Unk_2A();  // 2A
			virtual void Unk_2B();  // 2B
			virtual void Unk_2C();  // 2C
			virtual void Unk_2D();  // 2D
			virtual void Unk_2E();  // 2E
			virtual void Unk_2F();  // 2F
			virtual void Unk_30();  // 30
			virtual void Unk_31();  // 31
			virtual void Unk_32();  // 32
			virtual void Unk_33();  // 33
			virtual void Unk_34();  // 34
			virtual void Unk_35();  // 35
			virtual void Unk_36();  // 36
			virtual void Unk_37();  // 37
			virtual void Unk_38();  // 38
			virtual void Unk_39();  // 39
			virtual void Unk_3A();  // 3A
			virtual void Unk_3B();  // 3B
			virtual void Unk_3C();  // 3C
			virtual void Unk_3D();  // 3D
			virtual void Unk_3E();  // 3E
			virtual void Unk_3F();  // 3F
			virtual void Unk_40();  // 40
			virtual void Unk_41();  // 41
			virtual void Unk_42();  // 42
			virtual void Unk_43();  // 43
			virtual void Unk_44();  // 44
			virtual void Unk_45();  // 45
			virtual void Unk_46();  // 46
			virtual void Unk_47();  // 47
			virtual void Unk_48();  // 48
			virtual void Unk_49();  // 49
			virtual void Unk_4A();  // 4A
			virtual void Unk_4B();  // 4B
			virtual void Unk_4C();  // 4C
			virtual void Unk_4D();  // 4D
			virtual void Unk_4E();  // 4E
			virtual void Unk_4F();  // 4F
			virtual void Unk_50();  // 50
			virtual void Unk_51();  // 51
			virtual void Unk_52();  // 52
			virtual void Unk_53();  // 53
			virtual void Unk_54();  // 54
			virtual void Unk_55();  // 55
			virtual void Unk_56();  // 56
			virtual void Unk_57();  // 57
			virtual void Unk_58();  // 58
			virtual void Unk_59();  // 59
			virtual void Unk_5A();  // 5A
			virtual void Unk_5B();  // 5B
			virtual void Unk_5C();  // 5C
			virtual void Unk_5D();  // 5D
			virtual void Unk_5E();  // 5E
			virtual void Unk_5F();  // 5F
			virtual void Unk_60();  // 60
			virtual void Unk_61();  // 61
			virtual void Unk_62();  // 62
			virtual void Unk_63();  // 63
			virtual void Unk_64();  // 64
			virtual void Unk_65();  // 65
			virtual void Unk_66();  // 66
			virtual void Unk_67();  // 67
			virtual void Unk_68();  // 68
			virtual void Unk_69();  // 69
			virtual void Unk_6A();  // 6A
			virtual void Unk_6B();  // 6B
			virtual void Unk_6C();  // 6C
			virtual void Unk_6D();  // 6D
			virtual void Unk_6E();  // 6E
			virtual void Unk_6F();  // 6F
			virtual void Unk_70();  // 70
			virtual void Unk_71();  // 71
			virtual void Unk_72();  // 72
			virtual void Unk_73();  // 73
			virtual void Unk_74();  // 74
			virtual void Unk_75();  // 75
			virtual void Unk_76();  // 76
			virtual void Unk_77();  // 77
			virtual void Unk_78();  // 78
			virtual void Unk_79();  // 79
			virtual void Unk_7A();  // 7A
			virtual void Unk_7B();  // 7B
			virtual void Unk_7C();  // 7C
			virtual void Unk_7D();  // 7D
			virtual void Unk_7E();  // 7E
			virtual void Unk_7F();  // 7F
			virtual void Unk_80();  // 80
			virtual void Unk_81();  // 81
			virtual void Unk_82();  // 82
			virtual void Unk_83();  // 83
			virtual void Unk_84();  // 84
			virtual void Unk_85();  // 85
			virtual void Unk_86();  // 86
			virtual void Unk_87();  // 87
			virtual void Unk_88();  // 88
			virtual void Unk_89();  // 89
			virtual void Unk_8A();  // 8A
			virtual void Unk_8B();  // 8B
			virtual void Unk_8C();  // 8C
			virtual void Unk_8D();  // 8D
			virtual void Unk_8E();  // 8E
			virtual void Unk_8F();  // 8F
			virtual void Unk_90();  // 90
			virtual void Unk_91();  // 91
			virtual void Unk_92();  // 92
			virtual void Unk_93();  // 93
			virtual void Unk_94();  // 94
			virtual void Unk_95();  // 95
			virtual void Unk_96();  // 96
			virtual void Unk_97();  // 97
			virtual void Unk_98();  // 98
			virtual void Unk_99();  // 99
			virtual void Unk_9A();  // 9A
			virtual void Unk_9B();  // 9B
			virtual void Unk_9C();  // 9C
			virtual void Unk_9D();  // 9D

			// members
			std::uint8_t unk08[0x10];  // 08
		};
		static_assert(sizeof(Visitor) == 0x18);

		/**
		 * A Visitor of Havok Script's heap chunks. 0x18 by the sized delete; it adds no field to Visitor.
		 */
		class __declspec(novtable) ChunkVisitor :
			public Visitor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__ChunkVisitor };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__ChunkVisitor };

			// override, add
			~ChunkVisitor() override;  // 01
			virtual void Unk_9E();     // 9E
		};
		static_assert(sizeof(ChunkVisitor) == 0x18);

		/**
		 * A ChunkVisitor that checks the reachable chunks. 0x18 by the sized delete; it adds no field to ChunkVisitor.
		 */
		class __declspec(novtable) ReachableChunksAreValid :
			public ChunkVisitor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__ReachableChunksAreValid };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__ReachableChunksAreValid };

			// override, add
			~ReachableChunksAreValid() override;  // 01
			virtual void Unk_9F();                // 9F
		};
		static_assert(sizeof(ReachableChunksAreValid) == 0x18);

		/**
		 * A Visitor of Havok Script's heap. 0x28 by the sized delete; its constructor stores up to 0x28 on all four.
		 */
		class __declspec(novtable) HeapVisualizer :
			public Visitor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__HeapVisualizer };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__HeapVisualizer };

			// override, add
			~HeapVisualizer() override;  // 01

			// members
			std::uint8_t unk18[0x10];  // 18
		};
		static_assert(sizeof(HeapVisualizer) == 0x28);

		/**
		 * A Visitor that counts Havok Script's allocations by type. 0x188 by the sized delete; its own code reaches 0x188 on all four.
		 */
		class __declspec(novtable) MemoryAllocationsByType :
			public Visitor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__MemoryAllocationsByType };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__MemoryAllocationsByType };

			// override, add
			~MemoryAllocationsByType() override;  // 01

			// members
			std::uint8_t unk18[0x170];  // 18
		};
		static_assert(sizeof(MemoryAllocationsByType) == 0x188);

		/**
		 * Havok Script's debugger transport. 0x30 by the sized delete; its own code reaches 0x28 on all four.
		 */
		class __declspec(novtable) netTransport
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__netTransport };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__netTransport };

			// add
			virtual ~netTransport();  // 00
			virtual void Unk_01();    // 01
			virtual void Unk_02();    // 02
			virtual void Unk_03();    // 03
			virtual void Unk_04();    // 04
			virtual void Unk_05();    // 05
			virtual void Unk_06();    // 06
			virtual void Unk_07();    // 07

			// members
			std::uint8_t unk08[0x28];  // 08
		};
		static_assert(sizeof(netTransport) == 0x30);

		/**
		 * A netTransport over TCP/IP. 0x40 by the sized delete; its constructor stores up to 0x40 on all four.
		 */
		class __declspec(novtable) netTransportTCPIP :
			public netTransport  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkbInternal__hks__netTransportTCPIP };
			static constexpr auto VTABLE{ VTABLE::hkbInternal__hks__netTransportTCPIP };

			// override, add
			~netTransportTCPIP() override;  // 00

			// members
			std::uint8_t unk30[0x10];  // 30
		};
		static_assert(sizeof(netTransportTCPIP) == 0x40);
	}
}
