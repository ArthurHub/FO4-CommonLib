#pragma once

namespace RE
{
	class NiCamera;

	class TESActorBase;

	/**
	 * What ProcessLists::IterateMobs calls for each actor in one of ProcessLists' four arrays.
	 */
	class __declspec(novtable) MobIterOperator
	{
	public:
		static constexpr auto RTTI{ RTTI::MobIterOperator };
		static constexpr auto VTABLE{ VTABLE::MobIterOperator };

		// add
		virtual ~MobIterOperator();  // 00
		virtual void Operate();      // 01 - PDB: _Script::ResetDialogueFlags_::_2_::MobDialogueFlagResetter::Operate

		// members
		std::int32_t listIndex{ 0 };  // 08 - which of the four arrays, 0 to 3; the actors in high process are in 0
	};
	static_assert(sizeof(MobIterOperator) == 0x10);

	/**
	 * A MobIterOperator of the engine's, 0x148 with the same offsets and size on all four runtimes. Its fields are not mapped.
	 */
	class __declspec(novtable) HighActorCuller :
		public MobIterOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HighActorCuller };
		static constexpr auto VTABLE{ VTABLE::HighActorCuller };

		/**
		 * The one Main::Swap runs.
		 */
		[[nodiscard]] static HighActorCuller* GetSingleton()
		{
			static REL::Relocation<HighActorCuller*> singleton{ REL::VariantID(854620, 2698090, 0x5B04590) };  // VR: checked
			return singleton.get();
		}

		/**
		 * Goes over the actors the game keeps and says which of them a_camera can see. Main::Swap does it once a frame, before the draw.
		 */
		void Run(NiCamera* a_camera)
		{
			using func_t = decltype(&HighActorCuller::Run);
			static REL::Relocation<func_t> func{ REL::VariantID(1127689, 2232734, 0xEE91B0) };  // VR: checked
			return func(this, a_camera);
		}

		// members
		std::uint8_t unk10[0x138];  // 10
	};
	static_assert(sizeof(HighActorCuller) == 0x148);

	/**
	 * Resets the 3D of the actors it goes over.
	 */
	class __declspec(novtable) Reset3DMobIterator :
		public MobIterOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Reset3DMobIterator };
		static constexpr auto VTABLE{ VTABLE::Reset3DMobIterator };

		// override (MobIterOperator)
		~Reset3DMobIterator() override;  // 00
		void Operate() override;         // 01

		// members
		TESActorBase* actorBase;     // 10 - only the actors made from it
		std::uint8_t  reset3DFlags;  // 18 - what AIProcess::Set3DUpdateFlag gets
	};
	static_assert(sizeof(Reset3DMobIterator) == 0x20);
}
