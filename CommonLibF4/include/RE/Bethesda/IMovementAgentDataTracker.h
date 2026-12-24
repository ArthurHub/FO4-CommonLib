#pragma once

#include "RE/Bethesda/IPipelineStageInterface.h"

namespace RE
{
	namespace MovementPathManagerAgentReturnData
	{
		enum class AGENT_RESULT : std::int32_t;
	}

	/**
	 * The engine's interface that tracks one movement agent's data (Data) for an agent kind (Agent): a destructor
	 * and one pure function, nothing else (sized delete 8 on 1.10.984 and 1.11.240).
	 */
	template <class Agent, class Data>
	class __declspec(novtable) IMovementAgentDataTracker
	{
	public:
		// add
		virtual ~IMovementAgentDataTracker();  // 00
		virtual void Unk_01() = 0;             // 01
	};
	static_assert(sizeof(IMovementAgentDataTracker<IMovementPathManagerAgent, MovementPathManagerAgentReturnData::AGENT_RESULT>) == 0x8);

	/**
	 * A IMovementAgentDataTracker of the engine's. It adds no fields to IMovementAgentDataTracker<IMovementPathManagerAgent, MovementPathManagerAgentReturnData::AGENT_RESULT>.
	 */
	class __declspec(novtable) IMovementPathManagerDataTracker :
		public IMovementAgentDataTracker<IMovementPathManagerAgent, MovementPathManagerAgentReturnData::AGENT_RESULT>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementPathManagerDataTracker };
		static constexpr auto VTABLE{ VTABLE::IMovementPathManagerDataTracker };

		// add
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(IMovementPathManagerDataTracker) == 0x8);
}
