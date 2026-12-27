#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTaskJobber
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTaskJobber };
		static constexpr auto VTABLE{ VTABLE::BSTaskJobber };

		class Task;

		// add
		virtual ~BSTaskJobber();  // 00

		/**
		 * Waits until every task that was given to the jobber is done, and does tasks itself meanwhile.
		 */
		void Flush()
		{
			using func_t = decltype(&BSTaskJobber::Flush);
			static REL::Relocation<func_t> func{ REL::RelocationID(955202, 2269116) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t unk08[0x50];  // 08
	};
	static_assert(sizeof(BSTaskJobber) == 0x58);

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTaskJobber::Task
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTaskJobber__Task };
		static constexpr auto VTABLE{ VTABLE::BSTaskJobber__Task };

		// add
		virtual ~Task();        // 00
		virtual void Unk_01();  // 01

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSTaskJobber::Task) == 0x18);

	/**
	 * A BSTaskJobber::Task of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSProceduralLightningTasklet :
		public BSTaskJobber::Task  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSProceduralLightningTasklet };
		static constexpr auto VTABLE{ VTABLE::BSProceduralLightningTasklet };

		// members
		std::uint8_t unk18[0xB8];  // 18
	};
	static_assert(sizeof(BSProceduralLightningTasklet) == 0xD0);

	/**
	 * A BSTaskJobber::Task of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ObstacleTaskData :
		public BSTaskJobber::Task  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ObstacleTaskData };
		static constexpr auto VTABLE{ VTABLE::ObstacleTaskData };

		// members
		std::uint8_t unk18[0x30];  // 18
	};
	static_assert(sizeof(ObstacleTaskData) == 0x48);
}
