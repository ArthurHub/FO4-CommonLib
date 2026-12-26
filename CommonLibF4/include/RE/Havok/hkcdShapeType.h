#pragma once

namespace RE
{
	struct hkcdShapeDispatchType
	{
	public:
		enum class ShapeDispatchTypeEnum : std::int32_t
		{
			kConvexImplicit = 0,
			kConvex = 1,
			kHeightField = 2,
			kComposite = 3,
			kUser = 4,
			kNumDispatchTypes = 5
		};

		// members
		std::uint8_t unk00[0x1];  // 00
	};
	static_assert(sizeof(hkcdShapeDispatchType) == 0x1);

	struct hkcdShapeInfoCodecType
	{
	public:
		enum class ShapeInfoCodecTypeEnum : std::int32_t
		{
			kNullCodec = 0,
			kUfm358 = 1,
			kMaxNumCodecs = 16
		};

		// members
		std::uint8_t unk00[0x1];  // 00
	};
	static_assert(sizeof(hkcdShapeInfoCodecType) == 0x1);

	struct hkcdShapeType
	{
	public:
		enum class ShapeTypeEnum : std::int32_t
		{
			kSphere = 0,
			kCylinder = 1,
			kTriangle = 2,
			kBox = 3,
			kCapsule = 4,
			kConvexVertices = 5,
			kTriSampledHeightFieldCollection = 6,
			kTriSampledHeightFieldBvTree = 7,
			kList = 8,
			kMopp = 9,
			kConvexTranslate = 10,
			kConvexTransform = 11,
			kSampledHeightField = 12,
			kExtendedMesh = 13,
			kTransform = 14,
			kCompressedMesh = 15,
			kStaticCompound = 16,
			kBvCompressedMesh = 17,
			kCollection = 18,
			kUser0 = 19,
			kUser1 = 20,
			kUser2 = 21,
			kBvTree = 22,
			kConvex = 23,
			kConvexPiece = 24,
			kMultiSphere = 25,
			kConvexList = 26,
			kTriangleCollection = 27,
			kHeightField = 28,
			kSphereRep = 29,
			kBv = 30,
			kPlane = 31,
			kPhantomCallback = 32,
			kMultiRay = 33,
			kInvalid = 34,
			kFirstShapeType = 0,
			kMaxSpuShapeType = 22,
			kMaxPpuShapeType = 35,
			kAllShapeTypes = -1
		};

		// members
		std::uint8_t unk00[0x1];  // 00
	};
	static_assert(sizeof(hkcdShapeType) == 0x1);
}
