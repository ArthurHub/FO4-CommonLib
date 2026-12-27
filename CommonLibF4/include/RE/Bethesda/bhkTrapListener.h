#pragma once

namespace RE
{
	struct hknpCollisionResult;

	/**
	 * The physics side of a trap: the contacts of its bodies.
	 */
	class __declspec(novtable) bhkTrapListener
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkTrapListener };
		static constexpr auto VTABLE{ VTABLE::bhkTrapListener };

		// add
		virtual void Update(float a_value) = 0;                                            // 00
		virtual bool contactPointAddedCallback(const hknpCollisionResult& a_collision);    // 01
		virtual bool contactPointRemovedCallback(const hknpCollisionResult& a_collision);  // 02
		virtual void onBodyRemovedSignalImpl() = 0;                                        // 03 - PDB: TESTrapListener::onBodyRemovedSignalImpl(hknpBSWorld *,hknpBodyId)
		virtual void onBodyAddedSignalImpl() = 0;                                          // 04 - PDB: TESTrapListener::onBodyAddedSignalImpl(hknpBSWorld *,hknpBodyId)

		// members
		void* unk08;  // 08
	};
	static_assert(sizeof(bhkTrapListener) == 0x10);
}
