#pragma once

#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	enum class COMPILER_NAME
	{
		kDefault,
		kSystemWindow,
		kDialogue
	};

	enum class SCRIPT_PARAM_TYPE
	{
		kChar,
		kInt,
		kFloat,
		kInventoryObject,
		kObjectRef,
		kActorValue,
		kActor,
		kSpellItem,
		kAxis,
		kCell,
		kAnimGroup,
		kMagicItem,
		kSound,
		kTopic,
		kQuest,
		kRace,
		kClass,
		kFaction,
		kSex,
		kGlobal,
		kFurnitureOrFormList,
		kObject,
		kScriptVar,
		kStage,
		kMapMarker,
		kActorBase,
		kContainerRef,
		kWorlOrList,
		kCrimeType,
		kPackage,
		kCombatStyle,
		kMagicEffect,
		kFormType,
		kWeather,
		kNPC,
		kOwner,
		kShaderEffect,
		kFormList,
		kMenuIcon,
		kPerk,
		kNote,
		kMiscStat,
		kImageSpaceMod,
		kImageSpace,
		kVATSValue,
		kVATSValueData,
		kEventFunction,
		kEventFunctionMember,
		kEventFunctionData,
		kVoiceType,
		kEncounterZone,
		kIdleForm,
		kMessage,
		kInvObjectOrFormList,
		kAlignment,
		kEquipType,
		kObjectOrFormList,
		kMusic,
		kCritStage,
		kKeyword,
		kRefType,
		kLocation,
		kForm,
		kAlias,
		kShout,
		kWordOfPower,
		kRelationshipRank,
		kBGSScene,
		kCastingSource,
		kAssociationType,
		kWardState,
		kPackageDataCanBeNull,
		kPackageDataNumeric,
		kPackageDataReference,
		kVMScriptVar,
		kReferenceEffect,
		kPackageDataLocation,
		kSoundCategory,
		kKnowableForm,
		kRegion,
		kAction,
		kMovementIdleFromState,
		kMovementIdleToState,
		kVMRefOrAliasScript,
		kDamageType,
		kSceneAction,
		kKeywordOrFormlist,
		kFurnEntryType
	};

	// What stopped the script compiler. W is a while loop's stack.
	enum class SCRIPT_ERROR
	{
		kNoError = 0,
		kScriptNameMissing = 1,
		kSyntax = 2,
		kBadVariableName = 3,
		kUnknownVariable = 4,
		kNoCommands = 5,
		kExpression = 6,
		kMissingSetVarAlias = 7,
		kWStackOverflow = 8,
		kWStackUnderflow = 9,
		kIfStackOverflow = 10,
		kIfStackUnderflow = 11,
		kOutOfMemory = 12,
		kUnhandledCommand = 13,
		kFileType = 14,
		kFileCorrupt = 15,
		kLineTooLong = 16,
		kUnknownObject = 17,
	};

	enum class SCRIPT_OUTPUT;

	class BGSPackageDataList;
	class BGSStoryEvent;

	struct SCRIPT_PARAMETER
	{
	public:
		// members
		const char*                                   paramName{ "" };    // 00
		REX::EnumSet<SCRIPT_PARAM_TYPE, std::int32_t> paramType;          // 08
		bool                                          optional{ false };  // 0C
	};
	static_assert(sizeof(SCRIPT_PARAMETER) == 0x10);

	struct ACTION_OBJECT
	{
	public:
		// members
		TESForm*      form;   // 00
		std::uint32_t flags;  // 08
	};
	static_assert(sizeof(ACTION_OBJECT) == 0x10);

	struct SCRIPT_LOCAL
	{
	public:
		// members
		std::uint32_t id;         // 0
		float         value;      // 4
		bool          isInteger;  // 8
	};
	static_assert(sizeof(SCRIPT_LOCAL) == 0xC);

	struct SCRIPT_EFFECT_DATA
	{
	public:
		// members
		bool  scriptEffectStart;   // 0
		bool  scriptEffectFinish;  // 1
		float secondsElapsed;      // 4
	};
	static_assert(sizeof(SCRIPT_EFFECT_DATA) == 0x8);

	class ScriptLocals
	{
	public:
		// members
		Script*                       masterScript;      // 00
		std::int8_t                   flags;             // 08
		BSSimpleList<ACTION_OBJECT*>* actionList;        // 10
		BSSimpleList<SCRIPT_LOCAL*>*  localList;         // 18
		SCRIPT_EFFECT_DATA*           scriptEffectData;  // 20
	};
	static_assert(sizeof(ScriptLocals) == 0x28);

	struct SCRIPT_LINE
	{
	public:
		// members
		std::uint32_t                            lineNumber;      // 000
		char                                     line[512];       // 004
		std::uint32_t                            size;            // 204
		std::uint32_t                            offset;          // 208
		char                                     output[512];     // 20C
		std::uint32_t                            outputSize;      // 40C
		SCRIPT_OUTPUT                            expression;      // 410
		std::uint32_t                            refObjectIndex;  // 414
		REX::EnumSet<SCRIPT_ERROR, std::int32_t> scriptError;     // 418
	};
	static_assert(sizeof(SCRIPT_LINE) == 0x41C);

	struct SCRIPT_HEADER
	{
	public:
		// members
		std::uint32_t variableCount;        // 00
		std::uint32_t refObjectCount;       // 04
		std::uint32_t dataSize;             // 08
		std::uint32_t lastID;               // 0C
		bool          isQuestScript;        // 10
		bool          isMagicEffectScript;  // 11
		bool          isCompiled;           // 12
	};
	static_assert(sizeof(SCRIPT_HEADER) == 0x14);

	struct ScriptVariable
	{
	public:
		// members
		SCRIPT_LOCAL    data;  // 00
		BSStringT<char> name;  // 10
	};
	static_assert(sizeof(ScriptVariable) == 0x20);

	struct SCRIPT_REFERENCED_OBJECT
	{
	public:
		// members
		BSStringT<char> editorID;    // 00
		TESForm*        form;        // 10
		std::uint32_t   variableID;  // 18
	};
	static_assert(sizeof(SCRIPT_REFERENCED_OBJECT) == 0x20);

	class ScriptCompileData
	{
	public:
		// members
		const char*                               input;             // 00
		std::uint32_t                             inputOffset;       // 08
		REX::EnumSet<COMPILER_NAME, std::int32_t> compilerIndex;     // 0C
		BSStringT<char>                           scriptName;        // 10
		SCRIPT_ERROR                              lastError;         // 20
		bool                                      isPartialScript;   // 24
		std::uint32_t                             uiLastLineNumber;  // 28
		char*                                     output;            // 30
		std::uint32_t                             outputOffset;      // 38
		SCRIPT_HEADER                             header;            // 3C
		BSSimpleList<ScriptVariable*>             listVariables;     // 50
		BSSimpleList<SCRIPT_REFERENCED_OBJECT*>   listRefObjects;    // 60
		Script*                                   currentScript;     // 70
		BSSimpleList<SCRIPT_LINE*>                listLines;         // 78
	};
	static_assert(sizeof(ScriptCompileData) == 0x88);

	struct ConditionCheckParams
	{
	public:
		/**
		 * Sets the scope a condition owned by the form runs in: scopeQuest (the quest itself, or the quest of a topic
		 * info, package or scene), runningPackageData for a package, and scopeEvent from that quest.
		 */
		void InitFromForm(const TESForm* a_form)
		{
			using func_t = decltype(&ConditionCheckParams::InitFromForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(135216, 2211975) };  // VR: tested
			return func(this, a_form);
		}

		// members
		TESObjectREFR*            actionRef{ nullptr };           // 00
		TESObjectREFR*            targetRef{ nullptr };           // 08
		const TESQuest*           scopeQuest{ nullptr };          // 10
		const BGSStoryEvent*      scopeEvent{ nullptr };          // 18
		Actor*                    scopeActor{ nullptr };          // 20
		const BGSPackageDataList* runningPackageData{ nullptr };  // 28
		BGSMod::Template::Item*   objectTemplateItem{ nullptr };  // 30
		const TESForm*            extraForms[5]{ nullptr };       // 38
		std::uint32_t             extraFormCount{ 0 };            // 60
		bool                      outDispFailure{ false };        // 64
	};
	static_assert(sizeof(ConditionCheckParams) == 0x68);

	struct SCRIPT_FUNCTION
	{
	public:
		using ConditionFunction_t = bool(ConditionCheckParams& a_data, void* a_param2, void* a_param1, float& a_returnValue);
		using CompileFunction_t = bool(const std::uint16_t a_paramCount, const SCRIPT_PARAMETER* a_parameters, SCRIPT_LINE* a_scriptLine, ScriptCompileData* a_compileData);
		using ExecuteFunction_t = bool(const SCRIPT_PARAMETER* a_parameters, const char* a_compiledParams, TESObjectREFR* a_refObject, TESObjectREFR* a_container, Script* a_script, ScriptLocals* a_scriptLocals, float& a_returnValue, std::uint32_t& a_offset);

		[[nodiscard]] static std::span<SCRIPT_FUNCTION> GetConsoleFunctions()
		{
			static REL::Relocation<SCRIPT_FUNCTION*> functions{ REL::ID(901511) };  // VR: tested
			const auto                               count = REL::Module::IsVR() ? 0x203 :
			                                                 REL::Module::IsNG() ? 0x20D :
			                                                                       0x209;
			return { functions.get(), static_cast<std::size_t>(count) };
		}

		[[nodiscard]] static std::span<SCRIPT_FUNCTION, 819> GetScriptFunctions()
		{
			static REL::Relocation<SCRIPT_FUNCTION(*)[819]> functions{ REL::ID(75173) };  // VR: tested
			return { *functions };
		}

		// The console command of that long name, ignoring case; nullptr when there is none.
		[[nodiscard]] static SCRIPT_FUNCTION* LocateConsoleCommand(std::string_view a_longName)
		{
			for (auto& command : GetConsoleFunctions()) {
				if (command.functionName && std::strlen(command.functionName) == a_longName.size() &&
					_strnicmp(command.functionName, a_longName.data(), a_longName.size()) == 0) {
					return std::addressof(command);
				}
			}
			return nullptr;
		}

		// The script command of that long name, ignoring case; nullptr when there is none.
		[[nodiscard]] static SCRIPT_FUNCTION* LocateScriptCommand(std::string_view a_longName)
		{
			for (auto& command : GetScriptFunctions()) {
				if (command.functionName && std::strlen(command.functionName) == a_longName.size() &&
					_strnicmp(command.functionName, a_longName.data(), a_longName.size()) == 0) {
					return std::addressof(command);
				}
			}
			return nullptr;
		}

		// Points the command at a parameter array that must outlive it.
		template <std::uint16_t SIZE>
		void SetParameters(SCRIPT_PARAMETER (&a_params)[SIZE]) noexcept
		{
			paramCount = SIZE;
			parameters = a_params;
		}

		void SetParameters() noexcept
		{
			paramCount = 0;
			parameters = nullptr;
		}

		// members
		const char*                               functionName{ "" };                                                                                  // 00
		const char*                               shortName{ "" };                                                                                     // 08
		REX::EnumSet<SCRIPT_OUTPUT, std::int32_t> output;                                                                                              // 10
		const char*                               helpString{ "" };                                                                                    // 18
		bool                                      referenceFunction{ false };                                                                          // 20
		std::uint16_t                             paramCount{ 0 };                                                                                     // 22
		SCRIPT_PARAMETER*                         parameters{ nullptr };                                                                               // 28
		ExecuteFunction_t*                        executeFunction{ nullptr };                                                                          // 30
		CompileFunction_t*                        compileFunction{ REL::Relocation<CompileFunction_t*>{ REL::RelocationID(638606, 2204343) }.get() };  // 38
		ConditionFunction_t*                      conditionFunction{ nullptr };                                                                        // 40
		bool                                      editorFilter{ false };                                                                               // 48
		bool                                      invalidatesCellList{ false };                                                                        // 49
	};
	static_assert(sizeof(SCRIPT_FUNCTION) == 0x50);

	class ScriptCompiler
	{
	public:
		/**
		 * The definition of a function by its opcode: 0x100 and up in the console commands, 0x1000 and up in the script
		 * functions (SCRIPT_FUNCTION::output); null for another. A condition's function ID + 0x1000 is its opcode.
		 */
		[[nodiscard]] static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT a_output)
		{
			using func_t = decltype(&ScriptCompiler::GetFunctionDef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1159982, 2204350) };  // VR: tested
			return func(a_output);
		}
	};
	static_assert(std::is_empty_v<ScriptCompiler>);

	class __declspec(novtable) Script :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Script };
		static constexpr auto VTABLE{ VTABLE::TESForm };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSCPT };

		template <class... Args>
		static bool ParseParameters(const SCRIPT_PARAMETER* a_parameters, const char* a_compiledParams, std::uint32_t& a_offset, TESObjectREFR* a_refObject, TESObjectREFR* a_container, Script* a_script, ScriptLocals* a_scriptLocals, Args... a_args)
		{
			static_assert((std::is_pointer_v<Args> && ...), "arguments must all be pointers");
			using func_t = bool(const SCRIPT_PARAMETER*, const char*, std::uint32_t&, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
			static REL::Relocation<func_t> func{ REL::RelocationID(1607, 2204298) };
			return func(a_parameters, a_compiledParams, a_offset, a_refObject, a_container, a_script, a_scriptLocals, a_args...);
		}

		void CompileAndRun(ScriptCompiler* a_compiler, COMPILER_NAME a_compilerIndex, TESObjectREFR* a_ownerObject)
		{
			using func_t = decltype(&Script::CompileAndRun);
			static REL::Relocation<func_t> func{ REL::RelocationID(526625, 2204287) };
			return func(this, a_compiler, a_compilerIndex, a_ownerObject);
		}

		/**
		 * The StartWorkshop console command's execute function: Workshop::StartNearbyWorkshop, then the console line
		 * for each status but success. It reads none of its arguments and returns true.
		 */
		static bool StartWorkshop(const SCRIPT_PARAMETER* a_parameters, const char* a_compiledParams, TESObjectREFR* a_refObject, TESObjectREFR* a_container, Script* a_script, ScriptLocals* a_scriptLocals, float& a_returnValue, std::uint32_t& a_offset)
		{
			using func_t = decltype(&Script::StartWorkshop);
			static REL::Relocation<func_t> func{ REL::VariantID(1189842, 2205727, 0x51A900) };  // VR: tested
			return func(a_parameters, a_compiledParams, a_refObject, a_container, a_script, a_scriptLocals, a_returnValue, a_offset);
		}

		/**
		 * What ObjectReference.MoveTo does, at once: moves a_ref to a_target, offset by the given game units along the
		 * world's axes (not a_target's). Game thread only.
		 */
		static void MoveToFunctionBase(TESObjectREFR* a_ref, TESObjectREFR* a_target, float a_offsetX, float a_offsetY, float a_offsetZ)
		{
			using func_t = decltype(&Script::MoveToFunctionBase);
			static REL::Relocation<func_t> func{ REL::RelocationID(561829, 2204669) };  // VR: tested
			return func(a_ref, a_target, a_offsetX, a_offsetY, a_offsetZ);
		}

		static bool GetProcessScripts()
		{
			using func_t = decltype(&Script::GetProcessScripts);
			static REL::Relocation<func_t> func{ REL::RelocationID(44950, 2204310) };
			return func();
		}

		static void SetProcessScripts(bool a_processScripts)
		{
			using func_t = decltype(&Script::SetProcessScripts);
			static REL::Relocation<func_t> func{ REL::RelocationID(1188642, 2204309) };
			return func(a_processScripts);
		}

		/**
		 * Drops a_ref from the delayed script actions' lists, under their lock; null does nothing.
		 * TESObjectREFR::Predestroy calls it as the reference is destroyed.
		 */
		static void RemoveDelayedScriptActionReference(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&Script::RemoveDelayedScriptActionReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(314166, 2204307) };  // VR: checked
			return func(a_ref);
		}

		void SetText(std::string_view a_text)
		{
			if (text) {
				free(text);
				text = nullptr;
			}

			text = calloc<char>(a_text.length() + 1);
			std::memset(text, '\0', a_text.length() + 1);
			std::memcpy(text, a_text.data(), a_text.length());
		}

		/**
		 * Queues a_ref to be disabled with the frame's delayed script actions, as the console's disable does; a_fade fades it
		 * out first. Thread safe; it takes back a queued enable.
		 */
		static void AddPendingDisabledReference(TESObjectREFR* a_ref, bool a_fade)
		{
			using func_t = decltype(&Script::AddPendingDisabledReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(994198, 2204302) };  // VR: tested
			return func(a_ref, a_fade);
		}

		/**
		 * Queues a_ref to be enabled as AddPendingDisabledReference disables; it takes back a queued disable.
		 */
		static void AddPendingEnabledReference(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&Script::AddPendingEnabledReference);
			static REL::Relocation<func_t> func{ REL::VariantID(1405483, 2204303, 0x4CD710) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * Forgets the function result condition checks keep to use again: the engine calls it after checks on another subject.
		 */
		static void ClearCachedValues()
		{
			using func_t = decltype(&Script::ClearCachedValues);
			static REL::Relocation<func_t> func{ REL::RelocationID(1524552, 2204189) };  // VR: tested
			return func();
		}

		// members
		SCRIPT_HEADER                           header;                       // 20
		char*                                   text;                         // 38
		std::byte*                              data;                         // 40
		float                                   profilerTimer;                // 48
		float                                   questScriptDelay;             // 4C
		float                                   questScriptGetSecondsBuffer;  // 50
		TESQuest*                               parentQuest;                  // 58
		BSSimpleList<SCRIPT_REFERENCED_OBJECT*> refObjects;                   // 60
		BSSimpleList<ScriptVariable*>           variables;                    // 70
	};
	static_assert(sizeof(Script) == 0x80);
}
