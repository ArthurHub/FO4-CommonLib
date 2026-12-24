#pragma once

namespace RE
{
	namespace BSPlatform
	{
		class BSBethesdaPlatform;

		/**
		 * The Creations marketplace's uploader. Only 1.11.240 has it.
		 */
		class __declspec(novtable) BSMarketplaceUploader
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSMarketplaceUploader };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSMarketplaceUploader };

			virtual ~BSMarketplaceUploader();  // 00

			// members
			/**
			 * The platform that made it: its constructor stores its second argument here, and 1.11.240's
			 * BSBethesdaPlatform passes itself.
			 */
			BSBethesdaPlatform* platform;  // 08
		};
		static_assert(sizeof(BSMarketplaceUploader) == 0x10);

		/**
		 * A creation (user content) as Bethesda.net lists it. Only 1.11.240 has it. Its fields are not mapped.
		 */
		class __declspec(novtable) BSUserContent
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUserContent };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUserContent };

			virtual ~BSUserContent();  // 00

			// members
			std::uint8_t unk08[0x278];  // 08
		};
		static_assert(sizeof(BSUserContent) == 0x280);

		/**
		 * A collection of creations as Bethesda.net lists it. Only 1.11.240 has it. Its fields are not mapped.
		 */
		class __declspec(novtable) BSUserContentCollection
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUserContentCollection };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUserContentCollection };

			virtual ~BSUserContentCollection();  // 00

			// members
			std::uint8_t unk08[0x1A0];  // 08
		};
		static_assert(sizeof(BSUserContentCollection) == 0x1A8);

		/**
		 * The operations on creations (download, enable, delete). Only 1.11.240 has it.
		 */
		class __declspec(novtable) BSUserContentOperations
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUserContentOperations };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUserContentOperations };

			virtual ~BSUserContentOperations();  // 00

			// members
			/**
			 * The platform that made it: its constructor stores its second argument here, and 1.11.240's
			 * BSBethesdaPlatform passes itself.
			 */
			BSBethesdaPlatform* platform;  // 08
		};
		static_assert(sizeof(BSUserContentOperations) == 0x10);

		/**
		 * The agent that searches Bethesda.net for creations. Only 1.11.240 has it.
		 */
		class __declspec(novtable) BSUserContentSearcherAgent
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUserContentSearcherAgent };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUserContentSearcherAgent };

			virtual ~BSUserContentSearcherAgent();  // 00

			// add
			virtual void Unk_01();  // 01
			virtual void Unk_02();  // 02
			virtual void Unk_03();  // 03
			virtual void Unk_04();  // 04
			virtual void Unk_05();  // 05
			virtual void Unk_06();  // 06
			virtual void Unk_07();  // 07
			virtual void Unk_08();  // 08
			virtual void Unk_09();  // 09
			virtual void Unk_0A();  // 0A
			virtual void Unk_0B();  // 0B
			virtual void Unk_0C();  // 0C
			virtual void Unk_0D();  // 0D
			virtual void Unk_0E();  // 0E

			// members
			void* unk08;  // 08, its constructor's second argument
		};
		static_assert(sizeof(BSUserContentSearcherAgent) == 0x10);
	}
}
