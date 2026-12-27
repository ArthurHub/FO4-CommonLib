#pragma once

namespace RE
{
	/**
	 * A class of the engine's. It has no fields.
	 */
	class __declspec(novtable) IProcedureTreeVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::IProcedureTreeVisitor };
		static constexpr auto VTABLE{ VTABLE::IProcedureTreeVisitor };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(IProcedureTreeVisitor) == 0x8);

	namespace CustomUtils
	{
		/**
		 * Whether a package's procedures have a forced greeting.
		 */
		class __declspec(novtable) HasForceGreetVisitor :
			public IProcedureTreeVisitor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::CustomUtils__HasForceGreetVisitor };
			static constexpr auto VTABLE{ VTABLE::CustomUtils__HasForceGreetVisitor };

			// members
			bool hasForceGreet;  // 08
		};
		static_assert(sizeof(HasForceGreetVisitor) == 0x10);
	}
}
