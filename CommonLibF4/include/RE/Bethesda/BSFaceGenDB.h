#pragma once

#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSResource/Stream.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE::BSFaceGenDB::FG
{
	// The data of one FaceGen file (header "FRFG0001"), reference counted at +0. Its fields are not mapped.
	struct CoordData;

	/**
	 * The traits of the resource database of FaceGen files (BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>): what its
	 * entries are made from and how they are freed.
	 */
	struct DBTraits
	{
	public:
		/**
		 * Reads the FaceGen file a_name from a_stream into a new CoordData put in a_result. The database's loads call it.
		 */
		static void Create(BSTSmartPointer<BSResource::Stream>& a_stream, const char* a_name, bool a_unk3, BSTSmartPointer<CoordData>& a_result)
		{
			using func_t = decltype(&DBTraits::Create);
			static REL::Relocation<func_t> func{ REL::RelocationID(1191819, 2209179) };  // VR: checked
			return func(a_stream, a_name, a_unk3, a_result);
		}

		/**
		 * Empties a_data and drops its reference: the data is freed with the last one.
		 */
		static void Destroy(BSTSmartPointer<CoordData>& a_data)
		{
			using func_t = decltype(&DBTraits::Destroy);
			static REL::Relocation<func_t> func{ REL::VariantID(1443986, 2209180, 0x65A420) };  // VR: checked
			return func(a_data);
		}

		/**
		 * Whether the database may release the entry of a_id: always true.
		 */
		[[nodiscard]] static bool IsReleasable(BSResource::ID& a_id, BSTSmartPointer<CoordData>& a_data)
		{
			using func_t = decltype(&DBTraits::IsReleasable);
			static REL::Relocation<func_t> func{ REL::VariantID(1350577, 2209181, 0x65A490) };  // VR: checked
			return func(a_id, a_data);
		}
	};
	static_assert(std::is_empty_v<DBTraits>);
}
