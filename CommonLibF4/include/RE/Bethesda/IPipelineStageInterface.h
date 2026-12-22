#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) IPipelineStageInterface
	{
	public:
		static constexpr auto RTTI{ RTTI::IPipelineStageInterface };
		static constexpr auto VTABLE{ VTABLE::IPipelineStageInterface };

		// add
		virtual ~IPipelineStageInterface();  // 00
	};
	static_assert(sizeof(IPipelineStageInterface) == 0x8);

	/**
	 * A IPipelineStageInterface of the engine's. It adds no fields to IPipelineStageInterface.
	 */
	struct __declspec(novtable) IMovementPlannerAgent :
		public IPipelineStageInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementPlannerAgent };
		static constexpr auto VTABLE{ VTABLE::IMovementPlannerAgent };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(IMovementPlannerAgent) == 0x8);

	/**
	 * A IPipelineStageInterface of the engine's. It adds no fields to IPipelineStageInterface.
	 */
	struct __declspec(novtable) IMovementPathManagerAgent :
		public IPipelineStageInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementPathManagerAgent };
		static constexpr auto VTABLE{ VTABLE::IMovementPathManagerAgent };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
	};
	static_assert(sizeof(IMovementPathManagerAgent) == 0x8);

	/**
	 * A IPipelineStageInterface of the engine's. It adds no fields to IPipelineStageInterface.
	 */
	struct __declspec(novtable) IMovementHandlerAgent :
		public IPipelineStageInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementHandlerAgent };
		static constexpr auto VTABLE{ VTABLE::IMovementHandlerAgent };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(IMovementHandlerAgent) == 0x8);

	/**
	 * A IPipelineStageInterface of the engine's. It adds no fields to IPipelineStageInterface.
	 */
	struct __declspec(novtable) IMovementTweenerAgent :
		public IPipelineStageInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementTweenerAgent };
		static constexpr auto VTABLE{ VTABLE::IMovementTweenerAgent };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
	};
	static_assert(sizeof(IMovementTweenerAgent) == 0x8);
}
