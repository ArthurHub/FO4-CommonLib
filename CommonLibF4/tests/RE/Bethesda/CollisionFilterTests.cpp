#include <catch2/catch_test_macros.hpp>

#include "RE/Fallout.h"

TEST_CASE("CFilter: reads each field of a filter word", "[RE][Havok]")
{
	// the game's comparison of two words takes the layer from 0x7F, the part from 0x1F00, the flags from 0x4000 and
	// 0x8000, and the group from 0xFFFF0000
	const RE::CFilter filter{ (0x1234u << 16) | (1u << 15) | (28u << 8) | 30u };
	CHECK(filter.GetCollisionLayer() == RE::COL_LAYER::kCharController);
	CHECK(filter.GetBipedPart() == RE::BIPED_PART::kAddonLeg);
	CHECK(filter.QLinkedGroup());
	CHECK_FALSE(filter.QNoCollision());
	CHECK(filter.GetSystemGroup() == 0x1234);
	CHECK(RE::CFilter{ 1u << 14 }.QNoCollision());
	CHECK_FALSE(RE::CFilter{ 1u << 14 }.QLinkedGroup());
}

TEST_CASE("CFilter: a setter changes its own bits only", "[RE][Havok]")
{
	for (const std::uint32_t word : { 0u, 0xFFFFFFFFu, 0x02420028u }) {
		RE::CFilter filter{ word };
		filter.SetCollisionLayer(RE::COL_LAYER::kDeadBip);
		CHECK(filter.filter == ((word & 0xFFFFFF80) | 32));

		filter.filter = word;
		filter.SetBipedPart(RE::BIPED_PART::kRHand);
		CHECK(filter.filter == ((word & 0xFFFFE0FF) | (13 << 8)));

		filter.filter = word;
		filter.SetSystemGroup(0xABCD);
		CHECK(filter.filter == ((word & 0x0000FFFF) | 0xABCD0000));

		filter.filter = word;
		filter.SetNoCollision(true);
		CHECK(filter.filter == (word | 0x4000));
		filter.SetNoCollision(false);
		CHECK(filter.filter == (word & 0xFFFFBFFF));

		filter.filter = word;
		filter.SetLinkedGroup(true);
		CHECK(filter.filter == (word | 0x8000));
		filter.SetLinkedGroup(false);
		CHECK(filter.filter == (word & 0xFFFF7FFF));
	}
}

TEST_CASE("CFilter: agrees with the layer helpers", "[RE][Havok]")
{
	const RE::CFilter filter{ RE::CollisionLayers::ITEM_PICK_FILTER };
	CHECK(filter.GetCollisionLayer() == RE::COL_LAYER::kItemPick);
	CHECK(filter.GetCollisionLayer() == RE::CollisionLayers::GetLayer(filter.filter));
	STATIC_REQUIRE(std::to_underlying(RE::COL_LAYER::kNumFilterLayers) == std::size(RE::CollisionLayers::detail::NAMES));
}

TEST_CASE("HK_TO_NI and NI_TO_HK: a position goes there and back", "[RE][Havok]")
{
	const auto point = RE::HK_TO_NI<RE::NiPoint3>(RE::hkVector4f(1.0F, -2.0F, 100.0F, 5.0F));
	CHECK(RE::NiFloatEqual(point.x, 69.99125F, 0.0001F));
	CHECK(RE::NiFloatEqual(point.y, -139.9825F, 0.0001F));
	CHECK(RE::NiFloatEqual(point.z, 6999.125F, 0.001F));

	const auto back = RE::NI_TO_HK<RE::hkVector4f>(point);
	CHECK(RE::NiFloatEqual(back.x, 1.0F, 0.0001F));
	CHECK(RE::NiFloatEqual(back.y, -2.0F, 0.0001F));
	CHECK(RE::NiFloatEqual(back.z, 100.0F, 0.001F));
	CHECK(RE::NiFloatEqual(back.w, 0.0F));
}

TEST_CASE("HK_TO_NI and NI_TO_HK: a rotation keeps its axes", "[RE][Havok]")
{
	// the node's x axis points along y, its y axis along -x: Havok has them in its columns, NiMatrix3 in its rows
	RE::hkTransformf body;
	body.rotation = { 0.0F, 1.0F, 0.0F, 7.0F, -1.0F, 0.0F, 0.0F, 7.0F, 0.0F, 0.0F, 1.0F, 7.0F };
	body.translation = { 1.0F, 2.0F, 3.0F, 1.0F };

	const auto node = RE::HK_TO_NI<RE::NiTransform>(body);
	CHECK(node.rotate[0] == RE::NiPoint4(0.0F, 1.0F, 0.0F, 0.0F));
	CHECK(node.rotate[1] == RE::NiPoint4(-1.0F, 0.0F, 0.0F, 0.0F));
	CHECK(RE::NiFloatEqual(node.translate.y, 139.9825F, 0.0001F));
	CHECK(RE::NiFloatEqual(node.scale, 1.0F));

	const auto back = RE::NI_TO_HK<RE::hkTransformf>(node);
	CHECK(back.rotation == node.rotate);
	CHECK(RE::NiFloatEqual(back.translation.z, 3.0F, 0.0001F));
}

TEST_CASE("BSPointerHandle: * and -> hold the object", "[RE][BSPointerHandle]")
{
	using Manager = RE::BSPointerHandleManagerInterface<RE::TESObjectREFR>;
	const RE::ObjectRefHandle handle;
	STATIC_REQUIRE(std::is_same_v<decltype(*handle), RE::NiPointer<RE::TESObjectREFR>>);
	STATIC_REQUIRE(std::is_same_v<decltype(handle->GetFormID()), std::uint32_t>);
	STATIC_REQUIRE(std::is_same_v<decltype(Manager::GetSmartPointer(handle)), RE::NiPointer<RE::TESObjectREFR>>);
	CHECK_FALSE(static_cast<bool>(handle));
}
