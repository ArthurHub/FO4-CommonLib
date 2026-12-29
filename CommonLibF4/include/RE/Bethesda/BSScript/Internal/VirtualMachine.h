#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSScript/IClientVM.h"
#include "RE/Bethesda/BSScript/IFunction.h"
#include "RE/Bethesda/BSScript/IVMDebugInterface.h"
#include "RE/Bethesda/BSScript/IVMObjectBindInterface.h"
#include "RE/Bethesda/BSScript/IVMSaveLoadInterface.h"
#include "RE/Bethesda/BSScript/IVirtualMachine.h"
#include "RE/Bethesda/BSScript/Internal/AttachedScript.h"
#include "RE/Bethesda/BSScript/Internal/EventRelay.h"
#include "RE/Bethesda/BSScript/Internal/FunctionMessage.h"
#include "RE/Bethesda/BSScript/Internal/IFuncCallQuery.h"
#include "RE/Bethesda/BSScript/Internal/ReadableStringTable.h"
#include "RE/Bethesda/BSScript/Internal/ReadableTypeTable.h"
#include "RE/Bethesda/BSScript/Internal/SuspendedStack.h"
#include "RE/Bethesda/BSScript/Internal/WritableStringTable.h"
#include "RE/Bethesda/BSScript/Internal/WritableTypeTable.h"
#include "RE/Bethesda/BSScript/LinkerProcessor.h"
#include "RE/Bethesda/BSScript/Object.h"
#include "RE/Bethesda/BSScript/ObjectTypeInfo.h"
#include "RE/Bethesda/BSScript/PropertyTypeInfo.h"
#include "RE/Bethesda/BSScript/Stack.h"
#include "RE/Bethesda/BSScript/Variable.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTFreeList.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTMessageQueue.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace
	{
		class __declspec(novtable) alignas(0x80) BSTCommonStaticMessageQueue_SuspendedStack_128 :
			public BSTMessageQueue<BSScript::Internal::SuspendedStack>  //00
		{
		public:
			virtual ~BSTCommonStaticMessageQueue_SuspendedStack_128();  // 00

			// override (BSTMessageQueue<T>)
			bool Push(const BSScript::Internal::SuspendedStack& a_message) override;     // 01
			bool TryPush(const BSScript::Internal::SuspendedStack& a_message) override;  // 02
			bool Pop(BSScript::Internal::SuspendedStack& a_message) override;            // 03
			bool TryPop(BSScript::Internal::SuspendedStack& a_message) override;         // 04

			// members
#ifdef ENABLE_FALLOUT_VR
			// VR's queue has 0x200 bytes less buffer: its VM constructor (0x1426FF240) puts the lockless queue at
			// +0x1A80 of each queue, and the two queues 0x1B00 apart, so every VirtualMachine member after them is
			// 0x400 below its flat offset
			alignas(0x80) char queueBuffer[6656];                                                           // 0080
			BSTLocklessQueue::ObjMultiProdCons<BSScript::Internal::SuspendedStack, 128, 0>* locklessQueue;  // 1A80
#else
			alignas(0x80) char queueBuffer[7168];                                                           // 0080
			BSTLocklessQueue::ObjMultiProdCons<BSScript::Internal::SuspendedStack, 128, 0>* locklessQueue;  // 1C80
#endif
		};
#ifdef ENABLE_FALLOUT_VR
		static_assert(sizeof(BSTCommonStaticMessageQueue_SuspendedStack_128) == 0x1B00);
		static_assert(offsetof(BSTCommonStaticMessageQueue_SuspendedStack_128, locklessQueue) == 0x1A80);
#else
		static_assert(sizeof(BSTCommonStaticMessageQueue_SuspendedStack_128) == 0x1D00);
		static_assert(offsetof(BSTCommonStaticMessageQueue_SuspendedStack_128, locklessQueue) == 0x1C80);
#endif
		static_assert(offsetof(BSTCommonStaticMessageQueue_SuspendedStack_128, queueBuffer) == 0x80);
	}

	namespace BSScript
	{
		class Array;
		class ErrorLogger;
		class IFreezeQuery;
		class IProfilePolicy;
		class ISavePatcherInterface;
		class IStackCallbackFunctor;
		class IStackCallbackSaveInterface;
		class ObjectBindPolicy;
		class Stack;

		struct IMemoryPagePolicy;
		struct IObjectHandlePolicy;
		struct StatsEvent;

		namespace Internal
		{
			class CodeTasklet;

			class VirtualMachine :
				public IVirtualMachine,  // 0000
				//IVM -> public BSIntrusiveRefCounted  // 0008
				public IVMObjectBindInterface,     // 0010
				public IVMSaveLoadInterface,       // 0018
				public IVMDebugInterface,          // 0020
				public BSTEventSource<StatsEvent>  // 0028
			{
			public:
				static constexpr auto RTTI{ RTTI::BSScript__Internal__VirtualMachine };
				static constexpr auto VTABLE{ VTABLE::BSScript__Internal__VirtualMachine };

				enum class FreezeState
				{
					kNotFrozen = 0,
					kFreezing,
					kFrozen
				};

				struct LoadedArrayEntry
				{
				public:
					// members
					BSTSmartPointer<Array> array;      // 00
					std::uint32_t          arraySize;  // 08
				};
				static_assert(sizeof(LoadedArrayEntry) == 0x10);

				struct PendingLatentReturn
				{
				public:
					F4_HEAP_REDEFINE_NEW(PendingLatentReturn);

					// members
					std::uint32_t stackID;      // 00
					Variable      returnValue;  // 08
				};
				static_assert(sizeof(PendingLatentReturn) == 0x18);

				struct QueuedUnbindRefs
				{
				public:
					// members
					BSTSmartPointer<Object> obj;       // 00
					std::uint32_t           refCount;  // 08
					std::uint32_t           pad0C;     // 0C
				};
				static_assert(sizeof(QueuedUnbindRefs) == 0x10);

				~VirtualMachine() override;  // 00

				using RE::BSScript::IVirtualMachine::SendEvent;
				//using RE::BSTEventSource<RE::BSScript::StatsEvent>::SendEvent;

			public:
				// override (IVirtualMachine)
				virtual void                                     SetLoader(ILoader* a_newLoader) override;                                                                                                                                                                                                                                                           // 01
				virtual void                                     SetLinkedCallback(ITypeLinkedCallback* a_typeLinkedCallback) override;                                                                                                                                                                                                                              // 02
				virtual void                                     Update(float a_updateBudget) override;                                                                                                                                                                                                                                                              // 03
				virtual void                                     UpdateTasklets(float a_updateBudget) override;                                                                                                                                                                                                                                                      // 04
				virtual void                                     SetOverstressed(bool a_overstressed) override;                                                                                                                                                                                                                                                      // 05
				virtual bool                                     IsCompletelyFrozen() const override;                                                                                                                                                                                                                                                                // 06
				virtual bool                                     RegisterObjectType(std::uint32_t a_typeID, const char* a_objectTypeName) override;                                                                                                                                                                                                                  // 07
				virtual bool                                     GetScriptObjectType(std::uint32_t a_typeID, BSTSmartPointer<ObjectTypeInfo>& a_objType) override;                                                                                                                                                                                                   // 09
				virtual bool                                     GetScriptObjectType(const BSFixedString& a_name, BSTSmartPointer<ObjectTypeInfo>& a_objType) override;                                                                                                                                                                                              // 08
				virtual bool                                     GetScriptObjectTypeNoLoad(std::uint32_t a_typeID, BSTSmartPointer<ObjectTypeInfo>& a_objType) const override;                                                                                                                                                                                       // 0B
				virtual bool                                     GetScriptObjectTypeNoLoad(const BSFixedString& a_objectTypeName, BSTSmartPointer<ObjectTypeInfo>& a_objType) const override;                                                                                                                                                                        // 0A
				virtual bool                                     GetTypeIDForScriptObject(const BSFixedString& a_objectTypeName, std::uint32_t& a_typeID) const override;                                                                                                                                                                                            // 0C
				virtual void                                     GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>& a_objectTypeList) const override;                                                                                                                                                                                                          // 0D
				virtual bool                                     GetParentNativeType(const BSFixedString& a_childTypeName, BSTSmartPointer<ObjectTypeInfo>& a_parentType) override;                                                                                                                                                                                  // 0E
				virtual bool                                     TypeIsValid(const BSFixedString& a_objectTypeName) override;                                                                                                                                                                                                                                        // 0F
				virtual bool                                     ReloadType(const char* a_objectTypeName) override;                                                                                                                                                                                                                                                  // 10
				virtual void                                     TasksToJobs(JobList& a_jobList) override;                                                                                                                                                                                                                                                           // 11
				virtual void                                     CalculateFullReloadList(const BSTSet<BSFixedString>& a_scriptSet, BSTObjectArena<BSFixedString>& a_scriptList) const override;                                                                                                                                                                      // 12
				virtual bool                                     GetScriptStructType(const BSFixedString& a_structTypeName, BSTSmartPointer<StructTypeInfo>& a_structType) override;                                                                                                                                                                                 // 13
				virtual bool                                     GetScriptStructTypeNoLoad(const BSFixedString& a_structTypeName, BSTSmartPointer<StructTypeInfo>& a_structType) const override;                                                                                                                                                                     // 14
				virtual bool                                     GetChildStructTypes(const BSFixedString& a_parentObjectName, BSTObjectArena<BSFixedString>& a_structTypes) const override;                                                                                                                                                                          // 15
				virtual bool                                     CreateObject(const BSFixedString& a_objectTypeName, BSTSmartPointer<Object>& a_newObj) override;                                                                                                                                                                                                    // 17
				virtual bool                                     CreateObject(const BSFixedString& a_objectTypeName, const BSTScrapHashMap<BSFixedString, Variable>& a_properties, BSTSmartPointer<Object>& a_newObj) override;                                                                                                                                      // 16
				virtual bool                                     CreateStruct(const BSFixedString& a_structTypeName, BSTSmartPointer<Struct>& a_newStruct) override;                                                                                                                                                                                                 // 18
				virtual bool                                     CreateArray(TypeInfo::RawType a_elementType, const BSFixedString& a_elementObjectTypeName, std::uint32_t a_elementCount, BSTSmartPointer<Array>& a_newArray) override;                                                                                                                              // 1A
				virtual bool                                     CreateArray(const TypeInfo& a_type, std::uint32_t a_elementCount, BSTSmartPointer<Array>& a_newArray) override;                                                                                                                                                                                     // 19
				virtual bool                                     BindNativeMethod(IFunction* a_function) override;                                                                                                                                                                                                                                                   // 1B
				virtual void                                     SetCallableFromTasklets(const char* a_objectName, const char* a_functionName, bool a_taskletCallable) override;                                                                                                                                                                                     // 1D
				virtual void                                     SetCallableFromTasklets(const char* a_objectName, const char* a_stateName, const char* a_functionName, bool a_taskletCallable) override;                                                                                                                                                            // 1C
				virtual void                                     ForEachBoundObject(std::uint64_t a_objHandle, const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& a_functor) override;                                                                                                                                                               // 1E
				virtual bool                                     FindBoundObject(std::uint64_t a_objHandle, const char* a_objectTypeName, bool a_allowConst, BSTSmartPointer<Object>& a_attachedObj, bool a_exactMatch) const override;                                                                                                                              // 1F
				virtual void                                     MoveBoundObjects(std::uint64_t a_sourceHandle, std::uint64_t a_destHandle) override;                                                                                                                                                                                                                // 20
				virtual void                                     ResetAllBoundObjects(std::uint64_t a_objHandle) override;                                                                                                                                                                                                                                           // 21
				virtual bool                                     CastObject(const BSTSmartPointer<Object>& a_sourceObj, const BSTSmartPointer<ObjectTypeInfo>& a_targetType, BSTSmartPointer<Object>& a_castedObj) override;                                                                                                                                         // 22
				virtual bool                                     SetPropertyValue(const BSTSmartPointer<Object>& a_self, const char* a_propName, const Variable& a_newValue, const BSTSmartPointer<IStackCallbackFunctor>& a_callback) override;                                                                                                                     // 23
				virtual bool                                     GetPropertyValue(const BSTSmartPointer<Object>& a_self, const char* a_propName, const BSTSmartPointer<IStackCallbackFunctor>& a_callback) override;                                                                                                                                                 // 24
				virtual bool                                     GetVariableValue(std::uint64_t a_objHandle, const BSFixedString& a_scriptName, std::uint32_t a_varIndex, Variable& a_var) const override;                                                                                                                                                           // 26
				virtual bool                                     GetVariableValue(const BSTSmartPointer<Object>& a_obj, std::uint32_t a_varIndex, Variable& a_var) const override;                                                                                                                                                                                   // 25
				virtual bool                                     HandleImplementsEvent(std::uint64_t a_object, const BSFixedString& a_eventName) const override;                                                                                                                                                                                                     // 27
				virtual bool                                     AddEventRelay(std::uint64_t a_sourceObject, const BSFixedString& a_eventName, const BSTSmartPointer<Object>& a_destObj) override;                                                                                                                                                                   // 28
				virtual void                                     RemoveEventRelay(std::uint64_t a_sourceObject, const BSFixedString& a_eventName, const BSTSmartPointer<Object>& a_destObj) override;                                                                                                                                                                // 29
				virtual void                                     RemoveAllEventRelays(const BSTSmartPointer<Object>& a_destObj) override;                                                                                                                                                                                                                            // 2A
				virtual void                                     SendEvent(std::uint64_t a_objHandle, const BSFixedString& a_eventName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& a_arguments, const BSTThreadScrapFunction<bool(const BSTSmartPointer<Object>&)>& a_filter, const BSTSmartPointer<IStackCallbackFunctor>& a_callback) override;  // 2B
				virtual bool                                     DispatchStaticCall(const BSFixedString& a_objName, const BSFixedString& a_funcName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& a_arguments, const BSTSmartPointer<IStackCallbackFunctor>& a_callback) override;                                                                   // 2C
				virtual bool                                     DispatchMethodCall(std::uint64_t a_objHandle, const BSFixedString& a_objName, const BSFixedString& a_funcName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& a_arguments, const BSTSmartPointer<IStackCallbackFunctor>& a_callback) override;                                        // 2E
				virtual bool                                     DispatchMethodCall(const BSTSmartPointer<Object>& a_self, const BSFixedString& a_funcName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& a_arguments, const BSTSmartPointer<IStackCallbackFunctor>& a_callback) override;                                                            // 2D
				virtual bool                                     DispatchUnboundMethodCall(std::uint64_t a_objHandle, const BSTSmartPointer<BoundScript>& a_script, const BSFixedString& a_funcName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& a_arguments, const BSTSmartPointer<IStackCallbackFunctor>& a_callback) override;                   // 2F
				virtual bool                                     IsWaitingOnLatent(std::uint32_t a_stackID) const override;                                                                                                                                                                                                                                          // 30
				virtual void                                     ReturnFromLatent(std::uint32_t a_stackID, const Variable& a_retValue) override;                                                                                                                                                                                                                     // 31
				[[nodiscard]] virtual ErrorLogger&               GetErrorLogger() const override;                                                                                                                                                                                                                                                                    // 32
				[[nodiscard]] virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const override;                                                                                                                                                                                                                                                             // 34
				[[nodiscard]] virtual IObjectHandlePolicy&       GetObjectHandlePolicy() override;                                                                                                                                                                                                                                                                   // 33
				[[nodiscard]] virtual const ObjectBindPolicy&    GetObjectBindPolicy() const override;                                                                                                                                                                                                                                                               // 36
				[[nodiscard]] virtual ObjectBindPolicy&          GetObjectBindPolicy() override;                                                                                                                                                                                                                                                                     // 35
				[[nodiscard]] virtual ISavePatcherInterface&     GetSavePatcherInterface() override;                                                                                                                                                                                                                                                                 // 37
				virtual void                                     RegisterForLogEvent(BSTEventSink<LogEvent>* a_sink) override;                                                                                                                                                                                                                                       // 38
				virtual void                                     UnregisterForLogEvent(BSTEventSink<LogEvent>* a_sink) override;                                                                                                                                                                                                                                     // 39
				virtual void                                     RegisterForStatsEvent(BSTEventSink<StatsEvent>* a_sink) override;                                                                                                                                                                                                                                   // 3A
				virtual void                                     UnregisterForStatsEvent(BSTEventSink<StatsEvent>* a_sink) override;                                                                                                                                                                                                                                 // 3B
				virtual void                                     PostCachedErrorToLogger(const ICachedErrorMessage& a_errorFunctor, ErrorLogger::Severity a_severity) const override;                                                                                                                                                                                // 3D
				virtual void                                     PostCachedErrorToLogger(const ICachedErrorMessage& a_errorFunctor, std::uint32_t a_stackID, ErrorLogger::Severity a_severity) const override;                                                                                                                                                       // 3C
				// TODO: figure out if align 10h here fucks things up???

				// override (IVMObjectBindInterface) 14307D8D8
				virtual std::uint64_t GetBoundHandle(const BSTSmartPointer<Object>& a_objPtr) const override;                                                                   // 01
				virtual void          TypeCanBeBound(const BSFixedString& a_className, std::uint64_t a_handle) override;                                                        // 02
				virtual void          BindObject(BSTSmartPointer<Object>& a_objPtr, std::uint64_t a_handle, bool a_conditional) override;                                       // 03
				virtual void          HandleLoadedBinding(BSTSmartPointer<Object>& a_objPtr, std::uint64_t a_handle, bool a_conditional) override;                              // 04
				virtual void          RemoveAllBoundObjects(std::uint64_t a_handle) override;                                                                                   // 05
				virtual void          RemoveAllDiskLoadedBoundObjects(std::uint64_t a_handle) override;                                                                         // 06
				virtual void          HandleCObjectDeletion(std::uint64_t a_handle) override;                                                                                   // 07
				virtual void          UnbindObject(const BSTSmartPointer<Object>& a_objPtr) override;                                                                           // 08
				virtual bool          CreateObjectWithProperties(const BSFixedString& a_className, std::uint32_t a_numProperties, BSTSmartPointer<Object>& a_objPtr) override;  // 09
				virtual bool          InitObjectProperties(BSTSmartPointer<Object>& a_objPtr, void* a_property, bool a_arg3) override;                                          // 0A

				// TODO: CommonLibSSE doesn't have these, figure out why
				// override (IVMSaveLoadInterface) 14307D938
				virtual bool           SaveGame(BSStorage& a_storage, BSScript::IHandleReaderWriter const& a_HandleReaderWriter, bool a_flag) override;                       //14307D940 	// 01
				virtual bool           LoadGame(BSStorage const& a_storage, BSScript::IHandleReaderWriter const& a_HandleReaderWriter, bool& a_flag, bool& b_flag) override;  //14307D948 	// 02
				virtual void           MarkSaveInvalid(BSStorage& a_storage) override;                                                                                        //14307D950 	// 03
				virtual unsigned short GetSaveGameVersion() const override;                                                                                                   //14307D958 	// 04
				virtual void           CleanupSave() override;                                                                                                                //14307D960 	// 05
				virtual void           CleanupLoad() override;                                                                                                                //14307D968 	// 06
				virtual void           DropAllRunningData() override;                                                                                                         //14307D970 	// 07
				virtual std::uint64_t  GetSaveHandleForObject(const BSScript::Object* a_Object) const override;                                                               //14307D978 	// 08
				virtual void           SetSaveHandleForObject(const BSScript::Object* a_Object, std::uint64_t) override;                                                      //14307D980 	// 09
				// MSVC lays overloads out in the reverse of their order here, which is the game's
				virtual bool                                           GetObjectBySaveHandle(std::uint64_t, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& a_object_pointer) const override;                                        //14307D990 	// 0B
				virtual bool                                           GetObjectBySaveHandle(std::uint64_t, const BSScript::TypeInfo& a_TypeInfo, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& a_object_pointer) const override;  //14307D988 	// 0A
				virtual std::uint64_t                                  GetSaveHandleForStruct(const BSScript::Struct* a_Struct) const override;                                                                                                           //14307D998 	// 0C
				virtual void                                           SetSaveHandleForStruct(const BSScript::Struct* a_Struct, std::uint64_t) override;                                                                                                  //14307D9A0 	// 0D
				virtual bool                                           GetStructBySaveHandle(std::uint64_t, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>& a_object_pointer) const override;                                        //14307D9A8 	// 0E
				virtual std::uint64_t                                  GetSaveHandleForArray(const BSScript::Array* a_Array) const override;                                                                                                              //14307D9B0 	// 0F
				virtual void                                           SetSaveHandleForArray(const BSScript::Array* a_Array, std::uint64_t) override;                                                                                                     //14307D9B8 	// 10
				virtual bool                                           GetArrayBySaveHandle(std::uint64_t handle, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>& a_array_pointer) const override;                                    //14307D9C0 	// 11
				virtual bool                                           GetStackByID(unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>& a_stack_pointer) const override;                                                    //14307D9C8 	// 12
				virtual const BSScript::Internal::WritableStringTable& GetWritableStringTable() const override;                                                                                                                                           //14307D9D0 	// 13
				virtual const BSScript::Internal::WritableStringTable& GetWritableStringTable() override;                                                                                                                                                 //14307D9D8 	// 14
				virtual BSScript::Internal::ReadableStringTable&       GetReadableStringTable() const override;                                                                                                                                           //14307D9E0 	// 15
				virtual const BSScript::Internal::WritableTypeTable&   GetWritableTypeTable() const override;                                                                                                                                             //14307D9E8 	// 16
				virtual BSScript::Internal::WritableTypeTable&         GetWritableTypeTable() override;                                                                                                                                                   //14307D9F0 	// 17
				virtual const BSScript::Internal::ReadableTypeTable&   GetReadableTypeTable() const override;                                                                                                                                             //14307D9F8 	// 18
				virtual bool                                           CreateEmptyTasklet(BSScript::Stack* a_Stack, BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>& a_tasklet_pointer) override;                      //14307DA00 	// 19

				// override (IVMDebugInterface)
				virtual void DumpRunningStacksToLog() override;                                                                                // 01   // 14307DA18
				virtual void DumpStackFrameToLog(unsigned int a_v, unsigned int b_v, bool a_flag) override;                                    // 02   // 14307DA20
				virtual void GetStackFrame(unsigned int a_v, unsigned int b_v, bool a_flag, BSFixedString& a_identifier) override;             // 03   // 14307DA28
				virtual void DumpPersistenceInformationToLog(char const* logfile, uint64_t a_v) const override;                                // 04   // 14307DA30
				virtual void DumpEventRelayInformationToLog(char const* logfile, uint64_t a_v, BSFixedString const& a_string) const override;  // 05   // 14307DA38

				static VirtualMachine* GetSingleton();

				//bool StackExists(std::uint32_t stack_id);

				/**
				* Cleans every unneeded object, array and struct now, as a save does.
				*/
				void ForceFullGarbageCollection()
				{
					using func_t = decltype(&VirtualMachine::ForceFullGarbageCollection);
					static REL::Relocation<func_t> func{ REL::RelocationID(1202197, 2315243) };  // VR: tested
					return func(this);
				}

				/**
				* One frame's cleanup of objects nothing holds, within a_budget milliseconds, or to the end when it is 0.
				* True when it took an object out.
				*/
				[[nodiscard]] bool ProcessUnneededObjectCleanup(float a_budget)
				{
					using func_t = decltype(&VirtualMachine::ProcessUnneededObjectCleanup);
					static REL::Relocation<func_t> func{ REL::RelocationID(925208, 2315242) };  // VR: checked
					return func(this, a_budget);
				}

				/**
				* One frame's cleanup of arrays nothing holds, within a_budget milliseconds.
				*/
				[[nodiscard]] bool ProcessArrayCleanup(float a_budget)
				{
					using func_t = decltype(&VirtualMachine::ProcessArrayCleanup);
					static REL::Relocation<func_t> func{ REL::RelocationID(780305, 2315239) };  // VR: tested
					return func(this, a_budget);
				}

				/**
				* One frame's cleanup of structs nothing holds, within a_budget milliseconds.
				*/
				[[nodiscard]] bool ProcessStructCleanup(float a_budget)
				{
					using func_t = decltype(&VirtualMachine::ProcessStructCleanup);
					static REL::Relocation<func_t> func{ REL::RelocationID(155003, 2315240) };  // VR: tested
					return func(this, a_budget);
				}

				/**
				 * Whether every running stack is frozen: true once a freeze took effect.
				 */
				[[nodiscard]] bool AllStacksFrozen()
				{
					using func_t = decltype(&VirtualMachine::AllStacksFrozen);
					static REL::Relocation<func_t> func{ REL::RelocationID(87721, 2315259) };  // VR: verified
					return func(this);
				}

				/**
				 * Starts the call a_query describes on a_stack: checks the arguments, pushes the frame, runs a native function at once. 0:
				 * a script function was set up; 1: the call is over and the caller goes on; 2: the caller stops, as its stack was queued,
				 * suspended or waits. Hook it to see or stop a script call.
				 */
				std::uint32_t AttemptFunctionCall(Stack* a_stack, const BSTSmartPointer<IFuncCallQuery>& a_query, bool a_fromTasklet)
				{
					using func_t = decltype(&VirtualMachine::AttemptFunctionCall);
					static REL::Relocation<func_t> func{ REL::RelocationID(1500402, 2315231) };  // VR: tested
					return func(this, a_stack, a_query, a_fromTasklet);
				}

				/**
				 * One frame's reset of the objects whose reset was asked for, within a_budget milliseconds.
				 */
				void ProcessResetQueue(float a_budget)
				{
					using func_t = decltype(&VirtualMachine::ProcessResetQueue);
					static REL::Relocation<func_t> func{ REL::RelocationID(188657, 2315236) };  // VR: checked
					return func(this, a_budget);
				}

				/**
				 * One frame's function calls and returns from other threads, within a_budget milliseconds. The two counts are taken before
				 * it starts.
				 */
				void ProcessMessageQueue(float a_budget, std::uint32_t& a_runningStacks, std::uint32_t& a_waitingMessages)
				{
					using func_t = decltype(&VirtualMachine::ProcessMessageQueue);
					static REL::Relocation<func_t> func{ REL::RelocationID(412932, 2315237) };  // VR: checked
					return func(this, a_budget, a_runningStacks, a_waitingMessages);
				}

				/**
				 * Lets a frozen stack go on, unless another stack holds the lock of the object it runs on: then it stays frozen. Always
				 * true, so freezeState has the answer. The caller holds the VM's locks.
				 */
				[[nodiscard]] bool AttemptStackThaw(BSScript::Stack* a_stack)
				{
					using func_t = decltype(&VirtualMachine::AttemptStackThaw);
					static REL::Relocation<func_t> func{ REL::RelocationID(428326, 2315248) };  // VR: checked
					return func(this, a_stack);
				}

				/**
				 * What DispatchMethodCall does: makes a stack for the call and queues it.
				 */
				[[nodiscard]] bool DispatchMethodCallImpl(const BSTSmartPointer<BSScript::Object>& a_self, const BSFixedString& a_function, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& a_arguments, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& a_callback, bool a_unbindSelfAfterCall)
				{
					using func_t = decltype(&VirtualMachine::DispatchMethodCallImpl);
					static REL::Relocation<func_t> func{ REL::RelocationID(1334919, 2315262) };  // VR: checked
					return func(this, a_self, a_function, a_arguments, a_callback, a_unbindSelfAfterCall);
				}

				/**
				 * Looks a function up in a type and the types it extends, in a state and then outside of any. a_owner is the
				 * type that has it.
				 */
				[[nodiscard]] bool GetMethod(const BSTSmartPointer<BSScript::ObjectTypeInfo>& a_type, const BSFixedString& a_function, const BSFixedString& a_state, BSTSmartPointer<BSScript::ObjectTypeInfo>& a_owner, BSTSmartPointer<BSScript::IFunction>& a_result)
				{
					using func_t = decltype(&VirtualMachine::GetMethod);
					static REL::Relocation<func_t> func{ REL::RelocationID(549268, 2315224) };  // VR: tested
					return func(this, a_type, a_function, a_state, a_owner, a_result);
				}

				/**
				 * Looks a property up in a type and the types it extends.
				 */
				[[nodiscard]] bool GetProperty(const BSTSmartPointer<BSScript::ObjectTypeInfo>& a_type, const char* a_name, BSTSmartPointer<BSScript::ObjectTypeInfo>& a_owner, BSScript::PropertyTypeInfo& a_result)
				{
					using func_t = decltype(&VirtualMachine::GetProperty);
					static REL::Relocation<func_t> func{ REL::RelocationID(1201966, 2315222) };  // VR: tested
					return func(this, a_type, a_name, a_owner, a_result);
				}

				/**
				 * Frees objects nothing refers to, for up to a_budget milliseconds. a_left is how many waited at the start.
				 */
				[[nodiscard]] bool ProcessObjectCleanup(float a_budget, std::uint32_t& a_left)
				{
					using func_t = decltype(&VirtualMachine::ProcessObjectCleanup);
					static REL::Relocation<func_t> func{ REL::RelocationID(1111819, 2315241) };  // VR: tested
					return func(this, a_budget, a_left);
				}

				/**
				 * Queues a call a stack makes.
				 */
				[[nodiscard]] bool QueueFunctionCall(BSScript::Stack* a_stack, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery>& a_query)
				{
					using func_t = decltype(&VirtualMachine::QueueFunctionCall);
					static REL::Relocation<func_t> func{ REL::RelocationID(1039670, 2315226) };  // VR: checked
					return func(this, a_stack, a_query);
				}

				/**
				 * Queues the end of the function a stack runs.
				 */
				[[nodiscard]] bool QueueReturn(BSScript::Stack* a_stack)
				{
					using func_t = decltype(&VirtualMachine::QueueReturn);
					static REL::Relocation<func_t> func{ REL::RelocationID(1185086, 2315227) };  // VR: checked
					return func(this, a_stack);
				}

				/**
				 * Gives a_stack a tasklet, or takes the one it has, and puts it in the list of what runs next (PushTask). Always true.
				 */
				bool StartScriptExecution(BSScript::Stack* a_stack)
				{
					using func_t = decltype(&VirtualMachine::StartScriptExecution);
					static REL::Relocation<func_t> func{ REL::RelocationID(370149, 2315230) };  // VR: tested
					return func(this, a_stack);
				}

				/**
				 * Ends the function a_stack runs. True means the function that called it goes on in the same tasklet; else the stack is
				 * suspended, or finished when that was its last frame.
				 */
				bool AttemptFunctionReturn(BSScript::Stack* a_stack, bool a_popFrame, bool a_fromTasklet)
				{
					using func_t = decltype(&VirtualMachine::AttemptFunctionReturn);
					static REL::Relocation<func_t> func{ REL::RelocationID(4306, 2315232) };  // VR: tested
					return func(this, a_stack, a_popFrame, a_fromTasklet);
				}

				/**
				 * One frame's stacks that wait to go on, for up to a_budget milliseconds: frozen ones, latent functions that ended, then the
				 * queue. a_waitingStacks gets how many the queues held.
				 */
				void ProcessResumeQueue(float a_budget, std::uint32_t& a_waitingStacks)
				{
					using func_t = decltype(&VirtualMachine::ProcessResumeQueue);
					static REL::Relocation<func_t> func{ REL::RelocationID(464818, 2315238) };  // VR: checked
					return func(this, a_budget, a_waitingStacks);
				}

				/**
				 * Queues a_stack for a later frame, with the call it wants to make or none. Always true.
				 */
				bool SuspendStack(BSScript::Stack* a_stack, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery>& a_query)
				{
					using func_t = decltype(&VirtualMachine::SuspendStack);
					static REL::Relocation<func_t> func{ REL::RelocationID(1292242, 2315249) };  // VR: checked
					return func(this, a_stack, a_query);
				}

				/**
				 * Takes the next stack that waits to go on, from the queue or its overflow. False when there is none.
				 */
				[[nodiscard]] bool PopNextStackToResume(BSScript::Internal::SuspendedStack& a_stack)
				{
					using func_t = decltype(&VirtualMachine::PopNextStackToResume);
					static REL::Relocation<func_t> func{ REL::RelocationID(121235, 2315250) };  // VR: tested
					return func(this, a_stack);
				}

				/**
				 * A new, empty stack with a free ID, among the running ones. a_callback gets its result; a_objToUnbind is unbound when it
				 * ends.
				 */
				void CreateStack(BSScript::Stack::StackType a_type, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& a_callback, const BSTSmartPointer<BSScript::Object>& a_objToUnbind, BSTSmartPointer<BSScript::Stack>& a_stack)
				{
					using func_t = decltype(&VirtualMachine::CreateStack);
					static REL::Relocation<func_t> func{ REL::RelocationID(107558, 2315251) };  // VR: tested
					return func(this, a_type, a_callback, a_objToUnbind, a_stack);
				}

				/**
				 * Takes a stack that has ended out of the running ones, which frees it unless something else holds it.
				 */
				void CleanUpStack(BSScript::Stack* a_stack)
				{
					using func_t = decltype(&VirtualMachine::CleanUpStack);
					static REL::Relocation<func_t> func{ REL::RelocationID(38511, 2315254) };  // VR: tested
					return func(this, a_stack);
				}

				/**
				 * Runs a new script object's OnInit on a stack of its own. An object without the event is only marked as initialized.
				 */
				void CallOnInit(const BSTSmartPointer<BSScript::Object>& a_object)
				{
					using func_t = decltype(&VirtualMachine::CallOnInit);
					static REL::Relocation<func_t> func{ REL::RelocationID(888703, 2315256) };  // VR: tested
					return func(this, a_object);
				}

				/**
				 * Takes the next call or return other threads have queued, from the queue or its overflow. False when there is none.
				 */
				[[nodiscard]] bool PopNextFunctionMessage(BSScript::Internal::FunctionMessage& a_message)
				{
					using func_t = decltype(&VirtualMachine::PopNextFunctionMessage);
					static REL::Relocation<func_t> func{ REL::RelocationID(153591, 2315260) };  // VR: tested
					return func(this, a_message);
				}

				/**
				 * Puts a tasklet in the list the next frame's tasks are made of (vmTasks).
				 */
				void PushTask(BSScript::Internal::CodeTasklet* a_tasklet)
				{
					using func_t = decltype(&VirtualMachine::PushTask);
					static REL::Relocation<func_t> func{ REL::RelocationID(497808, 2315569) };  // VR: tested
					return func(this, a_tasklet);
				}

				/**
				 * What SaveGame does first: it cleans up what nothing uses, then collects the strings and types of every object, stack and
				 * message for the save's tables.
				 */
				void PreSave()
				{
					using func_t = decltype(&VirtualMachine::PreSave);
					static REL::Relocation<func_t> func{ REL::VariantID(0, 2315264, 0x2712590) };  // VR: tested
					return func(this);
				}

				// members
				ErrorLogger*                                               errorLogger;                 // 0080
				IMemoryPagePolicy*                                         memoryPagePolicy;            // 0088
				IObjectHandlePolicy*                                       handlePolicy;                // 0090
				ObjectBindPolicy*                                          objectBindPolicy;            // 0098
				IClientVM*                                                 clientVM;                    // 00A0
				IStackCallbackSaveInterface*                               stackCallbackSaveInterface;  // 00A8
				IProfilePolicy*                                            profilePolicy;               // 00B0
				ISavePatcherInterface*                                     savePatcherInterface;        // 00B8
				mutable BSSpinLock                                         typeInfoLock;                // 00C0
				LinkerProcessor                                            linker;                      // 00C8
				BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo>> objectTypeMap;               // 0168
				BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo>> structTypeMap;               // 0198
				BSTHashMap<std::uint32_t, BSFixedString>                   typeIDToObjectType;          // 01C8
				BSTHashMap<BSFixedString, std::uint32_t>                   objectTypeToTypeID;          // 01F8
				BSTArray<BSTSmartPointer<ObjectTypeInfo>>                  typesToUnload;               // 0228
				mutable BSSpinLock                                         funcQueueLock;               // 0240
				BSTStaticFreeList<FunctionMessage, 1024>                   funcMsgPool;                 // 0248
				BSTCommonLLMessageQueue<FunctionMessage>                   funcMsgQueue;                // 8260
				BSTArray<FunctionMessage>                                  overflowFuncMsgs;            // 8288
				BSTArray<CodeTasklet*>                                     vmTasks;                     // 82A0
				std::uint32_t                                              uiWaitingFunctionMessages;   // 82B8
				bool                                                       overstressed;                // 82BC
				bool                                                       initialized;                 // 82BD
				std::byte                                                  pad82BE[0x8300 - 0x82BE];    // 82BE
				BSTCommonStaticMessageQueue_SuspendedStack_128             suspendQueue1;               // 8300
				BSTCommonStaticMessageQueue_SuspendedStack_128             suspendQueue2;               // A000
				BSTArray<SuspendedStack>                                   overflowSuspendArray1;       // BD00
				BSTArray<SuspendedStack>                                   overflowSuspendArray2;       // BD18
				mutable BSSpinLock                                         suspendQueueLock;            // BD30
				BSTCommonStaticMessageQueue_SuspendedStack_128*            stacksToResume;              // BD38 - ref to suspendQueue2 @ 8300
				BSTArray<SuspendedStack>*                                  stacksToResumeOverflow;      // BD40 - ref to overflowSuspendArray2 @BD00
				BSTCommonStaticMessageQueue_SuspendedStack_128*            stacksToSuspend;             // BD48 - ref to suspendQueue1 @A000
				BSTArray<SuspendedStack>*                                  stacksToSuspendOverflow;     // BD50 - ref to overflowSuspendArray1 @BD18
				mutable BSSpinLock                                         runningStacksLock;           // BD58
				BSTHashMap<std::uint32_t, BSTSmartPointer<Stack>>          allRunningStacks;            // BD60
				BSTHashMap<std::uint32_t, BSTSmartPointer<Stack>>          waitingLatentReturns;        // BD90
				std::uint32_t                                              nextStackID;                 // BDC0
				mutable BSSpinLock                                         frozenStacksLock;            // BDC4
				std::byte                                                  padBDCC[0xBDD0 - 0xBDCC];    // BDCC
				BSTArray<msvc::unique_ptr<PendingLatentReturn>>            pendingLatentReturns;        // BDD0
				BSTSmartPointer<BSScript::Stack>                           frozenStacksHead;            // BDE8
				std::uint32_t                                              frozenStacksCount;           // BDF0
				REX::EnumSet<FreezeState, std::uint32_t>                   freezeState;                 // BDF4
				mutable BSSpinLock                                         attachedScriptsLock;         // BDF8
				BSTHashMap<uint64_t, BSTSmallSharedArray<AttachedScript>>  attachedScripts;             // BE00
				std::uint32_t                                              nextObjectToClean;           // BE30
				std::byte                                                  padBE34[0xBE38 - 0xBE34];    // BE34
				std::uint64_t                                              nextAttachedObjectToClean;   // BE38
				BSTArray<BSTSmartPointer<Object>>                          detachedScripts;             // BE40
				mutable BSSpinLock                                         structsLock;                 // BE58
				std::uint32_t                                              nextStructToClean;           // BE60
				std::byte                                                  padBE64[0xBE68 - 0xBE64];    // BE64
				BSTArray<BSTSmartPointer<Struct>>                          allStructs;                  // BE68
				mutable BSSpinLock                                         arraysLock;                  // BE80
				std::uint32_t                                              nextArrayToClean;            // BE88
				std::byte                                                  padBE8C[0xBE90 - 0xBE8C];    // BE8C
				BSTArray<BSTSmartPointer<Array>>                           arrays;                      // BE90
				mutable BSSpinLock                                         objectResetLock;             // BEA8
				BSTArray<BSTSmartPointer<Object>>                          objectsAwaitingReset;        // BEB0
				mutable BSSpinLock                                         loadTableLock;               // BEC8
				BSTHashMap<std::uint64_t, BSTSmartPointer<Object>>         loadTable;                   // BED0
				BSTHashMap<std::uint64_t, std::uint64_t>                   loadHandlesTable;            // BF00
				BSTHashMap<std::uint64_t, BSTSmartPointer<Struct>>         structLoadTable;             // BF30
				BSTHashMap<std::uint64_t, LoadedArrayEntry>                arrayLoadTable;              // BF60
				mutable BSSpinLock                                         queuedUnbindLock;            // BF90
				BSTArray<QueuedUnbindRefs>                                 queuedUnbinds;               // BF98
				mutable BSSpinLock                                         eventRelayLock;              // BFB0
				BSTHashMap<std::uint64_t, BSTSmartPointer<EventRelay>>     eventRelays;                 // BFB8
				std::uint16_t                                              currentSaveGameVersion;      // BFE8
				std::byte                                                  padBFEA[0xBFEC - 0xBFEA];    // BFEA
				std::uint32_t                                              saveObjectCount;             // BFEC
				std::uint32_t                                              saveStructCount;             // BFF0
				std::uint32_t                                              saveArrayCount;              // BFF4
				WritableStringTable                                        writableStringTable;         // BFF8
				ReadableStringTable                                        readableStringTable;         // C010
				WritableTypeTable                                          writableTypeTable;           // C028
				ReadableTypeTable                                          readableTypeTable;           // C038
				std::byte                                                  padC040[0xC080 - 0xC040];    // C040
			};
#ifdef ENABLE_FALLOUT_VR
			// the member offsets above are flat ones: from suspendQueue2 on, VR's are 0x400 lower (see
			// BSTCommonStaticMessageQueue_SuspendedStack_128), read off Fallout4VR.exe 1.2.72: its own accesses of
			// each, and the 0xBC80 the game allocates for the VM
			static_assert(offsetof(VirtualMachine, suspendQueue2) == 0x9E00);
			static_assert(offsetof(VirtualMachine, runningStacksLock) == 0xB958);
			static_assert(offsetof(VirtualMachine, frozenStacksLock) == 0xB9C4);
			static_assert(offsetof(VirtualMachine, freezeState) == 0xB9F4);
			static_assert(offsetof(VirtualMachine, attachedScriptsLock) == 0xB9F8);
			static_assert(offsetof(VirtualMachine, structsLock) == 0xBA58);
			static_assert(offsetof(VirtualMachine, readableTypeTable) == 0xBC38);
			static_assert(sizeof(VirtualMachine) == 0xBC80);
#else
			static_assert(sizeof(VirtualMachine) == 0xC080);
#endif

			/**
			 * Checks a call's arguments against the function's parameters, and gives a None argument the parameter's type.
			 * a_error gets why it failed, up to a_errorSize characters; it may be null. The engine's own is in an unnamed namespace.
			 */
			[[nodiscard]] inline bool ValidateSignatureAndFixupNones(const BSTSmartPointer<BSScript::IFunction>& a_function, BSScrapArray<BSScript::Variable>& a_arguments, char* a_error, std::uint32_t a_errorSize)
			{
				using func_t = decltype(&ValidateSignatureAndFixupNones);
				static REL::Relocation<func_t> func{ REL::RelocationID(713830, 2315603) };  // VR: tested
				return func(a_function, a_arguments, a_error, a_errorSize);
			}
		}

		/**
		 * Makes the script VM and gives it with two of its interfaces. GameVM's constructor calls it, once.
		 */
		inline bool CreateVirtualMachine(BSTSmartPointer<IVirtualMachine>& a_vm, IVMSaveLoadInterface*& a_saveLoad, IVMDebugInterface*& a_debug, ErrorLogger& a_logger, IMemoryPagePolicy& a_pagePolicy, IObjectHandlePolicy& a_handlePolicy, ObjectBindPolicy& a_bindPolicy, IClientVM& a_client, IStackCallbackSaveInterface& a_callbackSaver, IProfilePolicy* a_profilePolicy, ISavePatcherInterface& a_savePatcher)
		{
			using func_t = decltype(&CreateVirtualMachine);
			static REL::Relocation<func_t> func{ REL::RelocationID(424587, 2314605) };  // VR: tested
			return func(a_vm, a_saveLoad, a_debug, a_logger, a_pagePolicy, a_handlePolicy, a_bindPolicy, a_client, a_callbackSaver, a_profilePolicy, a_savePatcher);
		}
	}
}
