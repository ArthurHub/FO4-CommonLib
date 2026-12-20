#include <catch2/catch_test_macros.hpp>

#include "RE/NetImmerse/NiTransform.h"

#include <numbers>

namespace
{
	RE::NiTransform MakeTransform(const RE::NiMatrix3& a_rotate, const RE::NiPoint3& a_translate, float a_scale)
	{
		RE::NiTransform result;
		result.rotate = a_rotate;
		result.translate = a_translate;
		result.scale = a_scale;
		return result;
	}

	/**
	 * A rotation by an angle in degrees about an axis (0 x, 1 y, 2 z), stored as the engine does: each row is an axis of the node.
	 */
	RE::NiMatrix3 Turn(std::size_t a_axis, float a_degrees)
	{
		const float       sine = std::sin(a_degrees * std::numbers::pi_v<float> / 180.0F);
		const float       cosine = std::cos(a_degrees * std::numbers::pi_v<float> / 180.0F);
		const std::size_t next = (a_axis + 1) % 3;
		const std::size_t last = (a_axis + 2) % 3;
		RE::NiMatrix3     result;
		result[a_axis][a_axis] = 1.0F;
		result[next][next] = cosine;
		result[next][last] = sine;
		result[last][next] = -sine;
		result[last][last] = cosine;
		return result;
	}

	/**
	 * The engine's NiTransform::operator*, as its code does it (1.10.163's 0x1401A0D00): row by row.
	 */
	RE::NiTransform EngineMultiply(const RE::NiTransform& a_lhs, const RE::NiTransform& a_rhs)
	{
		RE::NiTransform result;
		for (std::size_t column = 0; column < 3; ++column) {
			for (std::size_t row = 0; row < 3; ++row) {
				for (std::size_t i = 0; i < 3; ++i) {
					result.rotate[row][column] += a_rhs.rotate[row][i] * a_lhs.rotate[i][column];
				}
			}
			for (std::size_t i = 0; i < 3; ++i) {
				result.translate[column] += a_rhs.translate[i] * a_lhs.rotate[i][column];
			}
			result.translate[column] = result.translate[column] * a_lhs.scale + a_lhs.translate[column];
		}
		result.scale = a_lhs.scale * a_rhs.scale;
		return result;
	}

	/**
	 * Whether two transforms are the same but for the rounding of a few float operations.
	 */
	bool IsNear(const RE::NiTransform& a_lhs, const RE::NiTransform& a_rhs)
	{
		for (std::size_t row = 0; row < 3; ++row) {
			for (std::size_t column = 0; column < 3; ++column) {
				if (!RE::NiFloatEqual(a_lhs.rotate[row][column], a_rhs.rotate[row][column], 0.0001F)) {
					return false;
				}
			}
			if (!RE::NiFloatEqual(a_lhs.translate[row], a_rhs.translate[row], 0.001F)) {
				return false;
			}
		}
		return RE::NiFloatEqual(a_lhs.scale, a_rhs.scale, 0.0001F);
	}

	RE::NiTransform A() { return MakeTransform(Turn(2, 30.0F) * Turn(0, 50.0F), { 10.0F, -20.0F, 5.0F }, 2.0F); }
	RE::NiTransform B() { return MakeTransform(Turn(1, -70.0F) * Turn(2, 15.0F), { 3.0F, 4.0F, -6.0F }, 0.5F); }
	RE::NiTransform C() { return MakeTransform(Turn(0, 110.0F), { -1.0F, 8.0F, 2.0F }, 1.5F); }
}

TEST_CASE("NiFloatEqual: equal within the epsilon only", "[RE][NiPoint]")
{
	STATIC_REQUIRE(RE::NiFloatEqual(1.0F, 1.0F));
	STATIC_REQUIRE(RE::NiFloatEqual(1.0F, 1.000005F));
	STATIC_REQUIRE(RE::NiFloatEqual(1.000005F, 1.0F));
	STATIC_REQUIRE_FALSE(RE::NiFloatEqual(1.0F, 1.0001F));
	STATIC_REQUIRE_FALSE(RE::NiFloatEqual(1.0001F, 1.0F));
	STATIC_REQUIRE(RE::NiFloatEqual(1.0F, 1.0001F, 0.001F));
	CHECK_FALSE(RE::NiFloatEqual(std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::quiet_NaN()));
}

TEST_CASE("NiPoint2, NiPoint3, NiPoint4 and NiMatrix3 compare within the epsilon, in every element", "[RE][NiPoint]")
{
	CHECK(RE::NiPoint2(1.0F, 2.0F) == RE::NiPoint2(1.000005F, 2.0F));
	CHECK(RE::NiPoint3(1.0F, 2.0F, 3.0F) == RE::NiPoint3(1.000005F, 2.0F, 3.0F));
	CHECK(RE::NiPoint4(1.0F, 2.0F, 3.0F, 4.0F) == RE::NiPoint4(1.000005F, 2.0F, 3.0F, 4.0F));
	for (std::size_t i = 0; i < 4; ++i) {
		RE::NiPoint4 point(1.0F, 2.0F, 3.0F, 4.0F);
		point[i] += 0.001F;
		CHECK(point != RE::NiPoint4(1.0F, 2.0F, 3.0F, 4.0F));
		if (i < 3) {
			CHECK(RE::NiPoint3(point.x, point.y, point.z) != RE::NiPoint3(1.0F, 2.0F, 3.0F));
		}
		if (i < 2) {
			CHECK(RE::NiPoint2(point.x, point.y) != RE::NiPoint2(1.0F, 2.0F));
		}
	}

	RE::NiMatrix3 matrix = A().rotate;
	matrix[2][1] += 0.000005F;
	CHECK(matrix == A().rotate);
	matrix[2][1] += 0.001F;
	CHECK(matrix != A().rotate);
}

TEST_CASE("NiMatrix3: IDENTITY is the identity", "[RE][NiMatrix3]")
{
	for (std::size_t row = 0; row < 3; ++row) {
		for (std::size_t column = 0; column < 4; ++column) {
			CHECK(RE::NiFloatEqual(RE::NiMatrix3::IDENTITY[row][column], row == column ? 1.0F : 0.0F));
		}
	}
	CHECK(RE::NiMatrix3::IDENTITY * A().rotate == A().rotate);
	CHECK(A().rotate * RE::NiMatrix3::IDENTITY == A().rotate);
}

TEST_CASE("NiTransform: == is within the epsilon, in the rotation, the translation and the scale", "[RE][NiTransform]")
{
	CHECK(A() == A());
	CHECK_FALSE(A() != A());

	auto other = A();
	other.scale += 0.000005F;
	CHECK(other == A());
	other.scale += 0.001F;
	CHECK(other != A());

	other = A();
	other.translate.z += 0.001F;
	CHECK(other != A());

	other = A();
	other.rotate[0][2] += 0.001F;
	CHECK(other != A());
}

TEST_CASE("NiTransform: a turned parent moves its child along its own axes", "[RE][NiTransform]")
{
	// the parent's x axis points along the world's y, its y axis along the world's -x
	const auto parent = MakeTransform(Turn(2, 90.0F), { 100.0F, 0.0F, 0.0F }, 2.0F);
	const auto child = MakeTransform(Turn(0, 90.0F), { 1.0F, 0.0F, 0.0F }, 1.0F);

	const RE::NiPoint3 point = parent * RE::NiPoint3(1.0F, 0.0F, 0.0F);
	CHECK(RE::NiFloatEqual(point.x, 100.0F, 0.0001F));
	CHECK(RE::NiFloatEqual(point.y, 2.0F, 0.0001F));
	CHECK(RE::NiFloatEqual(point.z, 0.0F, 0.0001F));

	// the child turns about the x axis it shares with the parent: that still points along the world's y, and its y axis up
	const auto world = parent * child;
	CHECK(world.rotate[0] == RE::NiPoint4(0.0F, 1.0F, 0.0F, 0.0F));
	CHECK(world.rotate[1] == RE::NiPoint4(0.0F, 0.0F, 1.0F, 0.0F));
	CHECK(world.rotate[2] == RE::NiPoint4(1.0F, 0.0F, 0.0F, 0.0F));
	CHECK(RE::NiFloatEqual(world.translate.y, 2.0F, 0.0001F));
	CHECK(RE::NiFloatEqual(world.scale, 2.0F));
}

TEST_CASE("NiTransform: composes as the engine's operator does, and not the other way round", "[RE][NiTransform]")
{
	CHECK(IsNear(A() * B(), EngineMultiply(A(), B())));
	CHECK(IsNear(B() * C(), EngineMultiply(B(), C())));
	CHECK_FALSE(IsNear(A() * B(), EngineMultiply(B(), A())));
	CHECK(IsNear((A() * B()) * C(), A() * (B() * C())));

	const RE::NiPoint3 point(7.0F, -3.0F, 2.0F);
	const RE::NiPoint3 once = (A() * B()) * point;
	const RE::NiPoint3 twice = A() * (B() * point);
	for (std::size_t i = 0; i < 3; ++i) {
		CHECK(RE::NiFloatEqual(once[i], twice[i], 0.001F));
	}
}

TEST_CASE("NiTransform: the identity changes nothing", "[RE][NiTransform]")
{
	RE::NiTransform identity;
	identity.MakeIdentity();
	CHECK(IsNear(identity * A(), A()));
	CHECK(IsNear(A() * identity, A()));
	CHECK(IsNear(identity.Invert(), identity));
}

TEST_CASE("NiTransform: the inverse takes a transform back", "[RE][NiTransform]")
{
	RE::NiTransform identity;
	identity.MakeIdentity();
	CHECK(IsNear(A() * A().Invert(), identity));
	CHECK(IsNear(A().Invert() * A(), identity));
	CHECK(IsNear(A().Invert().Invert(), A()));
	CHECK(IsNear(A().Invert() * (A() * B()), B()));

	auto inverted = A();
	CHECK(&inverted.MakeInvert() == &inverted);
	CHECK(IsNear(inverted, A().Invert()));
}
