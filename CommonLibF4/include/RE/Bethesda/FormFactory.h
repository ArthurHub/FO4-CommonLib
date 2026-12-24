#pragma once

#include "RE/Bethesda/TESForms.h"

namespace RE
{
	namespace BGSMod::Property
	{
		class BridgeI;
	}

	enum class ENUM_FORM_ID;
	enum class OBJECT_CATEGORY_TYPE;
	enum class OBJECT_TYPE;

	class TESForm;

	class __declspec(novtable) IFormFactory
	{
	public:
		static constexpr auto RTTI{ RTTI::IFormFactory };
		static constexpr auto VTABLE{ VTABLE::IFormFactory };
		class IFactoryVisitor;

		virtual ~IFormFactory();  // 00

		// add
		[[nodiscard]] virtual TESForm*                   DoCreate() = 0;                                // 01
		[[nodiscard]] virtual const char*                GetFormName() const = 0;                       // 02
		[[nodiscard]] virtual ENUM_FORM_ID               GetFormID() const = 0;                         // 03
		[[nodiscard]] virtual const char*                GetObjectName() const { return nullptr; }      // 04
		[[nodiscard]] virtual OBJECT_TYPE                GetObjectType() const;                         // 05
		[[nodiscard]] virtual OBJECT_CATEGORY_TYPE       GetObjectCategory() const;                     // 06
		[[nodiscard]] virtual BGSMod::Property::BridgeI* GetPropertyBridge() const { return nullptr; }  // 07

		[[nodiscard]] static auto GetFormFactories()
			-> std::span<IFormFactory*, std::to_underlying(ENUM_FORM_ID::kTotal)>
		{
			constexpr auto                                len = std::to_underlying(ENUM_FORM_ID::kTotal);
			static REL::Relocation<IFormFactory*(*)[len]> factories{ REL::RelocationID(228366, 2689177, 228366, 4796464) };
			return { *factories };
		}

		/**
		 * Puts a_factory in the factory table at a_formID, replacing the one there; a type past the table's end
		 * (ENUM_FORM_ID::kTotal) is ignored.
		 */
		static void RegisterFormFactory(ENUM_FORM_ID a_formID, IFormFactory* a_factory)
		{
			using func_t = void (*)(std::uint8_t, IFormFactory*);
			static REL::Relocation<func_t> func{ REL::VariantID(297236, 2193060, 0x158800) };  // VR: tested
			return func(static_cast<std::uint8_t>(std::to_underlying(a_formID)), a_factory);
		}

		/**
		 * The first factory in the factory table whose GetObjectType() is a_type; null when none is.
		 */
		[[nodiscard]] static IFormFactory* FindObjectTypeFactory(OBJECT_TYPE a_type)
		{
			using func_t = decltype(&IFormFactory::FindObjectTypeFactory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1067779, 2193064) };  // VR: tested
			return func(a_type);
		}

		/**
		 * Empties the factory table's slot of a_formID.
		 */
		static void UnregisterFormFactory(ENUM_FORM_ID a_formID)
		{
			using func_t = void (*)(std::uint8_t);
			static REL::Relocation<func_t> func{ REL::VariantID(1347480, 2193061, 0x158860) };  // VR: tested
			return func(static_cast<std::uint8_t>(std::to_underlying(a_formID)));
		}

		/**
		 * Calls a_visitor for each factory of the factory table, in form type order, until it answers kStop; nothing
		 * before the table is filled.
		 */
		static void VisitFormFactories(IFactoryVisitor& a_visitor)
		{
			using func_t = decltype(&IFormFactory::VisitFormFactories);
			static REL::Relocation<func_t> func{ REL::VariantID(815795, 2193062, 0x1588C0) };  // VR: checked
			return func(a_visitor);
		}

		/**
		 * As VisitFormFactories, for the factories of an object type only: GetObjectType() other than 0x7E.
		 */
		static void VisitObjectFactories(IFactoryVisitor& a_visitor)
		{
			using func_t = decltype(&IFormFactory::VisitObjectFactories);
			static REL::Relocation<func_t> func{ REL::VariantID(722797, 2193063, 0x158930) };  // VR: checked
			return func(a_visitor);
		}
	};
	static_assert(sizeof(IFormFactory) == 0x8);

	template <class T, ENUM_FORM_ID ID = T::FORM_ID>
	class __declspec(novtable) ConcreteFormFactory :
		public IFormFactory  // 00
	{
	public:
		[[nodiscard]] static ConcreteFormFactory* GetFormFactory()
		{
			const auto factories = GetFormFactories();
			return static_cast<ConcreteFormFactory*>(factories[std::to_underlying(ID)]);
		}

		[[nodiscard]] T* Create() { return static_cast<T*>(DoCreate()); }

		// members
		const char* name{ nullptr };
	};

	template <class T, ENUM_FORM_ID ID, OBJECT_TYPE TYPE, OBJECT_CATEGORY_TYPE CATEGORY>
	class __declspec(novtable) ConcreteObjectFormFactory :
		public ConcreteFormFactory<T, ID>  // 00
	{
	public:
	};

	class DefaultObjectFormFactory :
		public IFormFactory  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::__DefaultObjectFormFactory };
		static constexpr auto VTABLE{ VTABLE::__DefaultObjectFormFactory };

		virtual ~DefaultObjectFormFactory();  // 00

		// override
		[[nodiscard]] TESForm* DoCreate() override  // 01
		{
			return new BGSDefaultObject("", ENUM_FORM_ID::kNONE, "");
		}

		[[nodiscard]] const char*          GetFormName() const override { return "DefaultObject"; }    // 02
		[[nodiscard]] ENUM_FORM_ID         GetFormID() const override { return ENUM_FORM_ID::kDFOB; }  // 03
		[[nodiscard]] const char*          GetObjectName() const override { return "DefaultObject"; }  // 04
		[[nodiscard]] OBJECT_TYPE          GetObjectType() const override;                             // 05
		[[nodiscard]] OBJECT_CATEGORY_TYPE GetObjectCategory() const override;                         // 06

		[[nodiscard]] static BGSDefaultObject* Create(const char* a_name, const char* a_description, ENUM_FORM_ID a_formType)
		{
			auto form = new BGSDefaultObject(a_name, a_formType, a_description);
			return form;
		}

		[[nodiscard]] static BGSDefaultObject* Create(const char* a_name, ENUM_FORM_ID a_formType)
		{
			return Create(a_name, "", a_formType);
		}
	};
	static_assert(sizeof(DefaultObjectFormFactory) == 0x08);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IFormFactory::IFactoryVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::IFormFactory__IFactoryVisitor };
		static constexpr auto VTABLE{ VTABLE::IFormFactory__IFactoryVisitor };

		// add
		virtual ~IFactoryVisitor() = default;  // 00

		/**
		 * Called with each factory VisitFormFactories / VisitObjectFactories walks; they go on while it answers kContinue.
		 */
		virtual BSContainer::ForEachResult VisitFactory(IFormFactory& a_factory) = 0;  // 01
	};
	static_assert(sizeof(IFormFactory::IFactoryVisitor) == 0x8);

	/**
	 * A IFormFactory of the engine's. It adds no fields to IFormFactory.
	 */
	class __declspec(novtable) PackageCreator :
		public IFormFactory  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PackageCreator };
		static constexpr auto VTABLE{ VTABLE::PackageCreator };
	};
	static_assert(sizeof(PackageCreator) == 0x8);
}
