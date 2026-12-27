#pragma once

#include "RE/Bethesda/BSTArray.h"

namespace RE
{
	class BGSPackageFlagOverrides;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IProcedure
	{
	public:
		static constexpr auto RTTI{ RTTI::IProcedure };
		static constexpr auto VTABLE{ VTABLE::IProcedure };

		// add
		virtual ~IProcedure();                                                              // 00
		virtual void Unk_01();                                                              // 01
		virtual void Unk_02();                                                              // 02
		virtual void Unk_03();                                                              // 03
		virtual void Load();                                                                // 04 - PDB: BGSProcedureBase::Load(TESFile*)
		virtual void Unk_05();                                                              // 05
		virtual void Validate();                                                            // 06 - PDB: BGSProcedureBase::Validate(BGSProcessContext&)
		virtual bool ValidateExecState(IProcedureTreeExecState& a_procedureTreeExecState);  // 07
		virtual void CreateExecState();                                                     // 08 - PDB: BGSProcedureBase::CreateExecState(void)
		virtual void InitExecState();                                                       // 09 - PDB: BGSProcedureRange::InitExecState(BGSProcessContext&)
		virtual void InitActorLocation();                                                   // 0A - PDB: BGSProcedureActivate::InitActorLocation(BGSProcessContext&,BGSVisitProceduresInitActorLocation&)
		virtual void InitActorAnimPose();                                                   // 0B - PDB: BGSProcedureEscort::InitActorAnimPose(BGSProcessContext&)
		virtual void Process();                                                             // 0C - PDB: BGSProcedurePlayIdle::Process(BGSProcessContext&)
		virtual void GetFollowTarget();                                                     // 0D - PDB: BGSProcedureFollow::GetFollowTarget(BGSProcessContext&)
		virtual void Unk_0E();                                                              // 0E
		virtual void CheckGuardWarnTargets();                                               // 0F - PDB: BGSProcedureGuard::CheckGuardWarnTargets(BGSProcessContext&,BGSListForm&)
		virtual void Unk_10();                                                              // 10
		virtual void Unk_11();                                                              // 11
		virtual void Unk_12();                                                              // 12
		virtual void Unk_13();                                                              // 13
		virtual void Unk_14();                                                              // 14
		virtual void Unk_15();                                                              // 15
		virtual void Unk_16();                                                              // 16
		virtual void Unk_17();                                                              // 17
		virtual void Unk_18();                                                              // 18
		virtual void Unk_19();                                                              // 19
		virtual void Unk_1A();                                                              // 1A
		virtual void Unk_1B();                                                              // 1B
		virtual void Unk_1C();                                                              // 1C
		virtual void SetFlagOverrides();                                                    // 1D - PDB: BGSProcedureBase::SetFlagOverrides(BGSPackageFlagOverrides*)
		virtual void Unk_1E();                                                              // 1E
		virtual void Unk_1F();                                                              // 1F
	};
	static_assert(sizeof(IProcedure) == 0x8);

	/**
	 * A IProcedure of the engine's.
	 */
	class __declspec(novtable) BGSProcedureBase :
		public IProcedure  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureBase };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureBase };

		// add
		virtual void Unk_20();  // 20
		virtual void Unk_21();  // 21
		virtual void Unk_22();  // 22

		/**
		 * The parameters of a package's procedure: where each comes from among the package's inputs.
		 */
		class ParameterArray
		{
		public:
			/**
			 * One parameter.
			 */
			struct Parameter
			{
			public:
				// members
				std::uint8_t uid;      // 0 - of the package's input
				std::uint8_t pad1[7];  // 1
			};

			/**
			 * Makes the parameter with an index take its value from the package's input a_uid; the array grows to hold it.
			 */
			void SetParamByUID(std::uint32_t a_index, std::uint8_t a_uid)
			{
				using func_t = decltype(&ParameterArray::SetParamByUID);
				static REL::Relocation<func_t> func{ REL::RelocationID(1037347, 2210484) };  // VR: checked
				return func(this, a_index, a_uid);
			}

			// members
			BSTArray<Parameter> parameters;  // 00
		};

		// members
		std::uint8_t             parameters[0x20];  // 08 - an array of the package data it reads: their IDs until the package is set up, then pointers
		std::uint32_t            flags;             // 28
		BGSPackageFlagOverrides* flagOverrides;     // 30
	};
	static_assert(sizeof(BGSProcedureBase) == 0x38);
}
