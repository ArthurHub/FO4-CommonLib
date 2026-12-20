#include <catch2/catch_test_macros.hpp>

#include "RE/Havok/hkRefPtr.h"

namespace
{
	/**
	 * A counted object, with no reference yet, that records its deletion and frees nothing.
	 */
	class Counted final : public RE::hkReferencedObject
	{
	public:
		Counted() { memSizeAndRefCount = 0x10 << 16; }

		void DeleteThisReferencedObject() const override { deleted = true; }

		mutable bool deleted{ false };
	};

	using Pointer = RE::hkRefPtr<Counted>;
}

TEST_CASE("hkRefPtr: holds one reference on its object and releases it", "[RE][hkRefPtr]")
{
	Counted object;
	{
		Pointer pointer(&object);
		CHECK(object.GetReferenceCount() == 1);
		CHECK(pointer.get() == &object);
		CHECK(&*pointer == &object);
		CHECK(pointer->GetMemorySize() == 0x10);
		CHECK(static_cast<bool>(pointer));
		{
			const Pointer copy(pointer);
			CHECK(object.GetReferenceCount() == 2);
		}
		CHECK(object.GetReferenceCount() == 1);
		CHECK_FALSE(object.deleted);
	}
	CHECK(object.GetReferenceCount() == 0);
	CHECK(object.deleted);
}

TEST_CASE("hkRefPtr: an empty one holds nothing", "[RE][hkRefPtr]")
{
	const Pointer none;
	const Pointer null(nullptr);
	CHECK_FALSE(static_cast<bool>(none));
	CHECK(none.get() == nullptr);
	CHECK(null.get() == nullptr);
}

TEST_CASE("hkRefPtr: assigning counts the new object and releases the old one", "[RE][hkRefPtr]")
{
	Counted first;
	Counted second;
	Pointer one(&first);
	Pointer two(&second);

	one = two;
	CHECK(first.deleted);
	CHECK(second.GetReferenceCount() == 2);

	one = &second;
	CHECK(second.GetReferenceCount() == 2);

	const auto& self = one;
	one = self;
	CHECK(second.GetReferenceCount() == 2);

	one = nullptr;
	CHECK(one.get() == nullptr);
	CHECK(second.GetReferenceCount() == 1);
	CHECK_FALSE(second.deleted);
}

TEST_CASE("hkRefPtr: moving keeps the count", "[RE][hkRefPtr]")
{
	Counted object;
	Pointer from(&object);
	Pointer to(std::move(from));
	CHECK(from.get() == nullptr);
	CHECK(object.GetReferenceCount() == 1);

	from = std::move(to);
	CHECK(to.get() == nullptr);
	CHECK(from.get() == &object);
	CHECK(object.GetReferenceCount() == 1);
}
