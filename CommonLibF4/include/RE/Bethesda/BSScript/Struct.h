#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSScript/StructTypeInfo.h"
#include "RE/Bethesda/BSScript/Variable.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	namespace BSScript
	{
		class StructTypeInfo;
		class Variable;

		class Struct :
			public BSIntrusiveRefCounted  // 00
		{
		public:
			F4_HEAP_REDEFINE_NEW(Struct);

			~Struct();

			/**
			* Builds the struct's variables from its type's defaults.
			*/
			void Construct()
			{
				using func_t = decltype(&Struct::Construct);
				static REL::Relocation<func_t> func{ REL::RelocationID(459744, 2314964) };  // VR: tested
				return func(this);
			}

			/**
			* Writes the struct as Papyrus prints it. a_buffer must hold the whole text: the engine's secure CRT copy
			* ends the game on a buffer too short for it.
			*/
			void CastToString(char* a_buffer, std::uint32_t a_bufferSize, bool a_handleOnly)
			{
				using func_t = decltype(&Struct::CastToString);
				static REL::Relocation<func_t> func{ REL::RelocationID(1223123, 2314958) };  // VR: tested
				return func(this, a_buffer, a_bufferSize, a_handleOnly);
			}

			// members
			BSSpinLock                      structLock;           // 04
			BSTSmartPointer<StructTypeInfo> type;                 // 10
			bool                            constructed{ true };  // 18
			bool                            valid{ false };       // 19
			Variable                        variables[0];         // 20

		private:
			/**
			 * The engine's destructor (it releases what the variables hold, and the type). CL's ~Struct() is its own C++, so this
			 * binding is not called by it.
			 */
			void dtor()
			{
				using func_t = decltype(&Struct::dtor);
				static REL::Relocation<func_t> func{ REL::RelocationID(877265, 2314957) };  // VR: tested
				return func(this);
			}
		};
		static_assert(sizeof(Struct) == 0x20);
	}
}
