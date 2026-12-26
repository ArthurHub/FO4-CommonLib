#pragma once

namespace RE
{
	class hkDisplayGeometry;
	class hkDisplayGeometryBuilder;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkDebugDisplayHandler
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDebugDisplayHandler };
		static constexpr auto VTABLE{ VTABLE::hkDebugDisplayHandler };

		using Hash = std::uint64_t;

		// add
		virtual ~hkDebugDisplayHandler();                                                                                                                                                                                                                     // 00
		virtual hkResult AddGeometry(hkDisplayGeometry* a_displayGeometry, std::uint64_t a_number1, std::int32_t a_number2, std::uint64_t a_number3);                                                                                                         // 02
		virtual hkResult AddGeometry(const hkArrayBase<hkDisplayGeometry*>& a_geometries, const hkTransformf& a_transform, std::uint64_t a_id, std::int32_t a_tag, std::uint64_t a_shapeIdHint, std::int32_t a_createDynamicGeometry);                        // 01
		virtual hkResult AddGeometryInstance(std::uint64_t a_originalGeometryId, const hkTransformf& a_transform, std::uint64_t a_id, std::int32_t a_tag, std::uint64_t a_shapeIdHint);                                                                       // 03
		virtual hkResult SetGeometryPickable(hkBool a_isPickable, std::uint64_t a_id, std::int32_t a_tag);                                                                                                                                                    // 04
		virtual hkResult SetGeometryVisibility(std::int32_t a_geometryIndex, bool a_isEnabled, std::uint64_t a_id, std::int32_t a_tag);                                                                                                                       // 05
		virtual hkResult SetGeometryColor(std::uint32_t a_color, std::uint64_t a_id, std::int32_t a_tag);                                                                                                                                                     // 06
		virtual hkResult SetGeometryTransparency(float a_alpha, std::uint64_t a_id, std::int32_t a_tag);                                                                                                                                                      // 07
		virtual hkResult UpdateGeometry(const hkTransformf& a_transform, std::uint64_t a_id, std::int32_t a_tag);                                                                                                                                             // 09
		virtual hkResult UpdateGeometry(const hkMatrix4f& a_transform, std::uint64_t a_id, std::int32_t a_tag);                                                                                                                                               // 08
		virtual hkResult UpdateGeometries(hkTransformf* a_transform, std::uint64_t* a_number1, std::int32_t a_number2, std::int32_t a_number3);                                                                                                               // 0A
		virtual hkResult SkinGeometry(std::uint64_t* a_ids, std::int32_t a_numIds, const hkMatrix4f* a_poseModel, std::int32_t a_numPoseModel, const hkMatrix4f& a_worldFromModel, std::int32_t a_tag);                                                       // 0B
		virtual void     AddTextureSearchPath();                                                                                                                                                                                                              // 0C - the exe's versions read no arguments
		virtual void     ClearTextureSearchPaths();                                                                                                                                                                                                           // 0D
		virtual hkResult RemoveGeometry(std::uint64_t a_id, std::int32_t a_tag, std::uint64_t a_shapeIdHint);                                                                                                                                                 // 0E
		virtual hkResult UpdateCamera(const hkVector4f& a_from, const hkVector4f& a_to, const hkVector4f& a_up, float a_nearPlane, float a_farPlane, float a_fov, const char* a_name);                                                                        // 0F
		virtual hkResult DisplayPoint(const hkVector4f& a_position, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                                                                            // 10
		virtual hkResult DisplayLine(const hkVector4f& a_start, const hkVector4f& a_end, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                                                       // 11
		virtual hkResult DisplayTriangle(const hkVector4f& a_v0, const hkVector4f& a_v1, const hkVector4f& a_v2, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                               // 12
		virtual hkResult DisplayText(const char* a_text, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                                                                                       // 13
		virtual hkResult Display3dText(const char* a_text, const hkVector4f& a_pos, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                                                            // 14
		virtual hkResult DisplayPoint2d(const hkVector4f& a_position, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                                                                          // 15
		virtual hkResult DisplayLine2d(const hkVector4f& a_start, const hkVector4f& a_end, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                                                     // 16
		virtual hkResult DisplayTriangle2d(const hkVector4f& a_v0, const hkVector4f& a_v1, const hkVector4f& a_v2, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                             // 17
		virtual hkResult DisplayText2d(const char* a_text, const hkVector4f& a_pos, float a_sizeScale, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                                         // 18
		virtual hkResult DisplayAnnotation(const char* a_text, std::int32_t a_id, std::int32_t a_tag);                                                                                                                                                        // 19
		virtual hkResult DisplayBone(const hkVector4f& a_start, const hkVector4f& a_end, const hkQuaternionf& a_orientation, std::uint32_t a_color, std::int32_t a_tag);                                                                                      // 1A
		virtual hkResult DisplayGeometry(const hkArrayBase<hkDisplayGeometry*>& a_geometries, const hkTransformf& a_transform, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                 // 1C
		virtual hkResult DisplayGeometry(const hkArrayBase<hkDisplayGeometry*>& a_geometries, std::uint32_t a_color, std::int32_t a_id, std::int32_t a_tag);                                                                                                  // 1B
		virtual hkResult SendMemStatsDump(const char* a_data, std::int32_t a_length);                                                                                                                                                                         // 1D
		virtual hkResult HoldImmediate();                                                                                                                                                                                                                     // 1E
		virtual void     LockForUpdate();                                                                                                                                                                                                                     // 1F
		virtual void     UnlockForUpdate();                                                                                                                                                                                                                   // 20
		virtual hkResult AddGeometryLazily(const hkReferencedObject* a_source, hkDisplayGeometryBuilder* a_builder, const hkTransformf& a_transform, std::uint64_t a_id, std::int32_t a_tag, std::uint64_t a_shapeIdHint);                                    // 21
		virtual hkBool   DoesSupportHashes() const;                                                                                                                                                                                                           // 22
		virtual hkResult AddGeometryHash(const hkReferencedObject* a_source, hkDisplayGeometryBuilder* a_builder, const Hash& a_hash, const hkAabb& a_aabb, std::uint32_t a_color, const hkTransformf& a_transform, std::uint64_t a_id, std::int32_t a_tag);  // 23
		virtual hkResult UpdateGeometryVerts(std::uint64_t a_geometryId, const hkArray<hkVector4f>& a_newVerts, std::int32_t a_tag);                                                                                                                          // 24
	};
	static_assert(sizeof(hkDebugDisplayHandler) == 0x8);
}
