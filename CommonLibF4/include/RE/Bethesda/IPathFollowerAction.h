#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IPathFollowerAction
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathFollowerAction };
		static constexpr auto VTABLE{ VTABLE::IPathFollowerAction };

		// add
		virtual ~IPathFollowerAction();  // 00
		virtual bool Init();             // 01 - PDB: MovementMessageActivateDoor::Init(PathFollowerStateUpdateData const &,float,float &)
		virtual void Unk_02();           // 02
		virtual void Unk_03();           // 03
	};
	static_assert(sizeof(IPathFollowerAction) == 0x8);
}
