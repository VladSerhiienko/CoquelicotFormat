#include "coquelicot/coquelicot_format_base.h"
#include "coquelicot/coquelicot_format_query.h"
#include "coquelicot/coquelicot_format_decode.h"
#include "coquelicot/coquelicot_format_encode.h"
#include "coquelicot/coquelicot_format_apis.h"
#include "utils.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <float.h>

using Catch::Approx;

TEST_CASE("Packed BGRA4 graphics mappings and component order", "[Image]") {
    CHECK(CqFormat_ToVkFormat(CqFormat_B4G4R4A4_UNORM) == CQ_VK_FORMAT_A4R4G4B4_UNORM_PACK16);
    CHECK(CqFormat_FromVkFormat(CQ_VK_FORMAT_A4R4G4B4_UNORM_PACK16) == CqFormat_B4G4R4A4_UNORM);
    CHECK(CqFormat_ToDXGI_FORMAT(CqFormat_B4G4R4A4_UNORM) == CQ_DXGI_FORMAT_B4G4R4A4_UNORM);
    // Vulkan packed spelling is MSB first; the Cq/DXGI spelling is LSB first.
    uint16_t const packed = 0x4321;
    CqFormat_DecodeInput input{};
    input.pixel = &packed;
    float rgba[4]{};
    REQUIRE(CqFormat_DecodeLogicalPixelsF(CqFormat_B4G4R4A4_UNORM, &input, 1, rgba));
    CHECK(rgba[0] == Approx(3.f / 15));
    CHECK(rgba[1] == Approx(2.f / 15));
    CHECK(rgba[2] == Approx(1.f / 15));
    CHECK(rgba[3] == Approx(4.f / 15));
}

TEST_CASE("ETC2 and EAC block footprints", "[Image]") {
    for (const CqFormat format : {CqFormat_ETC2_R8G8B8A8_UNORM, CqFormat_ETC2_R8G8B8A8_SRGB,
                                  CqFormat_ETC2_EAC_R11G11_UNORM, CqFormat_ETC2_EAC_R11G11_SNORM}) {
        CHECK(CqFormat_BitSizeOfBlock(format) == 128);
        CHECK(coquelicot::fmt::block_byte_size(static_cast<coquelicot::fmt::Format>(format)) == 16);
    }
    CHECK(CqFormat_BitSizeOfBlock(CqFormat_ETC2_R8G8B8_UNORM) == 64);
    CHECK(CqFormat_BitSizeOfBlock(CqFormat_ETC2_R8G8B8A1_UNORM) == 64);
    CHECK(CqFormat_BitSizeOfBlock(CqFormat_ETC2_EAC_R11_UNORM) == 64);
}

TEST_CASE("Format Cracker IsDepthOnly (C/Cpp)", "[Image]") {
    for (uint32_t i = 0; i < CqFormat_Count; ++i) {
        coquelicot::fmt::Format fmt = (coquelicot::fmt::Format)i;
        char const *name = CqFormat_Name(CqFormat(i));
        bool shouldBe = strstr(name, "D16") != nullptr;
        shouldBe |= strstr(name, "D24") != nullptr;
        shouldBe |= strstr(name, "D32") != nullptr;
        shouldBe &= (strstr(name, "S8") == nullptr);

        if (coquelicot::fmt::is_depth_only(fmt) != shouldBe) { LOGERROR("CqFormat_IsDepthOnly failed %s", name); }
        CHECK(coquelicot::fmt::is_depth_only(fmt) == shouldBe);
    }
}

TEST_CASE("Format Cracker IsDepthOnly (C)", "[Image]") {

	for (uint32_t i = 0; i < CqFormat_Count; ++i) {
		CqFormat fmt = (CqFormat) i;
		char const *name = CqFormat_Name(fmt);
		bool shouldBe = strstr(name, "D16") != nullptr;
		shouldBe |= strstr(name, "D24") != nullptr;
		shouldBe |= strstr(name, "D32") != nullptr;
		shouldBe &= (strstr(name, "S8") == nullptr);

		if (CqFormat_IsDepthOnly(fmt) != shouldBe) {
			LOGINFO("CqFormat_IsDepthOnly failed %s", name);
		}
		CHECK(CqFormat_IsDepthOnly(fmt) == shouldBe);
	}
}

TEST_CASE("Format Cracker IsStencilOnly (C)", "[Image]") {

	for (uint32_t i = 0; i < CqFormat_Count; ++i) {
		CqFormat fmt = (CqFormat) i;
		char const *name = CqFormat_Name(fmt);
		bool shouldBe = (strstr(name, "S8") != nullptr) &&
										(strstr(name, "D") == nullptr);

		if (CqFormat_IsStencilOnly(fmt) != shouldBe) {
			LOGINFO("CqFormat_IsStencilOnly failed %s", name);
		}
		CHECK(CqFormat_IsStencilOnly(fmt) == shouldBe);
	}
}

TEST_CASE("Format Cracker IsDepthAndStencil (C)", "[Image]") {

  for (uint32_t i = 0; i < CqFormat_Count; ++i) {
		CqFormat fmt = (CqFormat) i;
		char const *name = CqFormat_Name(fmt);
		bool shouldBe = strstr(name, "D16") != nullptr;
		shouldBe |= strstr(name, "D24") != nullptr;
		shouldBe |= strstr(name, "D32") != nullptr;
		shouldBe &= strstr(name, "S8") != nullptr;

		if (CqFormat_IsDepthAndStencil(fmt) != shouldBe) {
			LOGINFO("CqFormat_IsDepthAndStencil failed %s", name);
		}
		CHECK(CqFormat_IsDepthAndStencil(fmt) == shouldBe);
  }
}

TEST_CASE("Format Cracker IsFloat (C)", "[Image]") {

  for (uint32_t i = 0; i < CqFormat_Count; ++i) {
		CqFormat fmt = (CqFormat) i;
		char const *name = CqFormat_Name(fmt);
		bool shouldBe = strstr(name, "SFLOAT") != nullptr;
		shouldBe |= strstr(name, "UFLOAT") != nullptr;
		shouldBe |= strstr(name, "SBFLOAT") != nullptr;

		if (CqFormat_IsFloat(fmt) != shouldBe) {
			LOGINFO("CqFormat_IsFloat failed %s", name);
		}
		CHECK(CqFormat_IsFloat(fmt) == shouldBe);
  }
}

TEST_CASE("Format Cracker IsNormalised (C)", "[Image]") {

  for (uint32_t i = 0; i < CqFormat_Count; ++i) {
		CqFormat fmt = (CqFormat) i;
		char const *name = CqFormat_Name(fmt);
		bool shouldBeNormalised = strstr(name, "UNORM") != nullptr;
		shouldBeNormalised |= strstr(name, "SNORM") != nullptr;
		shouldBeNormalised |= strstr(name, "SRGB") != nullptr;

		if (CqFormat_IsNormalised(fmt) != shouldBeNormalised) {
			LOGINFO("CqFormat_IsNormalised failed %s", name);
		}
		CHECK(CqFormat_IsNormalised(fmt) == shouldBeNormalised);
	}
}

TEST_CASE("Format Cracker IsSigned (C)", "[Image]") {
  for (uint32_t i = 0; i < CqFormat_Count; ++i) {
		CqFormat fmt = (CqFormat) i;
		char const *name = CqFormat_Name(fmt);
		bool shouldBe = strstr(name, "SNORM") != nullptr;
		shouldBe |= strstr(name, "SSCALED") != nullptr;
		shouldBe |= strstr(name, "SINT") != nullptr;
		shouldBe |= strstr(name, "SFLOAT") != nullptr;
		shouldBe |= strstr(name, "SBFLOAT") != nullptr;

		if (CqFormat_IsSigned(fmt) != shouldBe) {
			LOGINFO("CqFormat_IsSigned failed %s", name);
		}
		CHECK(CqFormat_IsSigned(fmt) == shouldBe);
  }
}

TEST_CASE("Format Cracker IsSRGB (C)", "[Image]") {

  for (uint32_t i = 0; i < CqFormat_Count; ++i) {
		CqFormat fmt = (CqFormat) i;
		char const *name = CqFormat_Name(fmt);
		bool shouldBe = strstr(name, "SRGB") != nullptr;

		if (CqFormat_IsSRGB(fmt) != shouldBe) {
			LOGINFO("CqFormat_IsSRGB failed %s", name);
		}
		CHECK(CqFormat_IsSRGB(fmt) == shouldBe);
  }
}

TEST_CASE("Format Cracker IsCompressed (C)", "[Image]") {

	for (uint32_t i = 0; i < CqFormat_Count; ++i) {
		CqFormat fmt = (CqFormat) i;
		char const *name = CqFormat_Name(fmt);
		bool shouldBe = false;
		shouldBe |=	(strstr(name, "DXBC") != nullptr);
		shouldBe |=	(strstr(name, "ETC") != nullptr);
		shouldBe |=	(strstr(name, "PVRTC") != nullptr);
		shouldBe |=	(strstr(name, "ASTC") != nullptr);

		if (CqFormat_IsCompressed(fmt) != shouldBe) {
			LOGINFO("CqFormat_IsCompressed failed %s", name);
		}
		CHECK(CqFormat_IsCompressed(fmt) == shouldBe);
	}
}

TEST_CASE("Format Cracker Min (C)", "[Image]") {

  // random sample a few to check
  REQUIRE(CqFormat_Min(CqFormat_R8G8B8A8_UINT, CqFormat_LC_Red) == Approx(0));
  REQUIRE(CqFormat_Min(CqFormat_R8G8B8A8_UINT, CqFormat_LC_Green) == Approx(0));
  REQUIRE(CqFormat_Min(CqFormat_R8G8B8A8_UINT, CqFormat_LC_Blue) == Approx(0));
  REQUIRE(CqFormat_Min(CqFormat_R8G8B8A8_UINT, CqFormat_LC_Alpha) == Approx(0));

  REQUIRE(CqFormat_Min(CqFormat_R8G8B8A8_SINT, CqFormat_LC_Red) == Approx(-128));
  REQUIRE(CqFormat_Min(CqFormat_R8G8B8A8_SINT, CqFormat_LC_Green) == Approx(-128));
  REQUIRE(CqFormat_Min(CqFormat_R8G8B8A8_SINT, CqFormat_LC_Blue) == Approx(-128));
  REQUIRE(CqFormat_Min(CqFormat_R8G8B8A8_SINT, CqFormat_LC_Alpha) == Approx(-128));

  REQUIRE(CqFormat_Min(CqFormat_R32G32B32A32_SFLOAT, CqFormat_LC_Red) == Approx(-FLT_MAX));
  REQUIRE(CqFormat_Min(CqFormat_R32G32B32A32_SFLOAT, CqFormat_LC_Green) == Approx(-FLT_MAX));
  REQUIRE(CqFormat_Min(CqFormat_R32G32B32A32_SFLOAT, CqFormat_LC_Blue) == Approx(-FLT_MAX));
  REQUIRE(CqFormat_Min(CqFormat_R32G32B32A32_SFLOAT, CqFormat_LC_Alpha) == Approx(-FLT_MAX));

	REQUIRE(CqFormat_Min(CqFormat_R8G8B8X8_UNORM, CqFormat_LC_Red) == Approx(0.0));
	REQUIRE(CqFormat_Min(CqFormat_R8G8B8A8_SNORM, CqFormat_LC_Red) == Approx(-1.0));


}

TEST_CASE("Format Cracker Max (C)", "[Image]") {

  // random sample a few to check
  REQUIRE(CqFormat_Max(CqFormat_R8G8B8A8_UINT, CqFormat_LC_Red) == Approx(255));
  REQUIRE(CqFormat_Max(CqFormat_R8G8B8A8_UINT, CqFormat_LC_Green) == Approx(255));
  REQUIRE(CqFormat_Max(CqFormat_R8G8B8A8_UINT, CqFormat_LC_Blue) == Approx(255));
  REQUIRE(CqFormat_Max(CqFormat_R8G8B8A8_UINT, CqFormat_LC_Alpha) == Approx(255));

  REQUIRE(CqFormat_Max(CqFormat_R8G8B8A8_SINT, CqFormat_LC_Red) == Approx(127));
  REQUIRE(CqFormat_Max(CqFormat_R8G8B8A8_SINT, CqFormat_LC_Green) == Approx(127));
  REQUIRE(CqFormat_Max(CqFormat_R8G8B8A8_SINT, CqFormat_LC_Blue) == Approx(127));
  REQUIRE(CqFormat_Max(CqFormat_R8G8B8A8_SINT, CqFormat_LC_Alpha) == Approx(127));

  REQUIRE(CqFormat_Max(CqFormat_R32G32B32A32_SFLOAT, CqFormat_LC_Red) == Approx(FLT_MAX));
  REQUIRE(CqFormat_Max(CqFormat_R32G32B32A32_SFLOAT, CqFormat_LC_Green) == Approx(FLT_MAX));
  REQUIRE(CqFormat_Max(CqFormat_R32G32B32A32_SFLOAT, CqFormat_LC_Blue) == Approx(FLT_MAX));
  REQUIRE(CqFormat_Max(CqFormat_R32G32B32A32_SFLOAT, CqFormat_LC_Alpha) == Approx(FLT_MAX));

  REQUIRE(CqFormat_Max(CqFormat_D32_SFLOAT_S8_UINT, CqFormat_LC_Depth) == Approx(FLT_MAX));
  REQUIRE(CqFormat_Max(CqFormat_D32_SFLOAT_S8_UINT, CqFormat_LC_Stencil) == Approx(255));

	REQUIRE(CqFormat_Max(CqFormat_D32_SFLOAT, CqFormat_LC_Depth) == Approx(FLT_MAX));
	REQUIRE(CqFormat_Max(CqFormat_S8_UINT, CqFormat_LC_Stencil) == Approx(255));

	REQUIRE(CqFormat_Max(CqFormat_B8G8R8X8_UNORM, CqFormat_LC_Red) == Approx(1.0));
	REQUIRE(CqFormat_Max(CqFormat_B8G8R8A8_SNORM, CqFormat_LC_Red) == Approx(1.0));
}

// Every coquelicot::fmt thin wrapper must agree with its C twin for every format — this pins the
// Format <-> CqFormat value parity and the delegation itself (query/decode/encode/apis groups).
TEST_CASE("Cpp thin wrappers mirror the C API", "[Image]") {
	namespace fmtns = coquelicot::fmt;
	for (uint32_t i = 0; i < CqFormat_Count; ++i) {
		CqFormat const cfmt = (CqFormat) i;
		fmtns::Format const fmt = fmtns::from_c_type(cfmt);
		CHECK(fmtns::to_c_type(fmt) == cfmt);

		CHECK(fmtns::code(fmt) == CqFormat_Code(cfmt));
		CHECK(strcmp(fmtns::name(fmt), CqFormat_Name(cfmt)) == 0);
		CHECK(fmtns::from_name(CqFormat_Name(cfmt)) == fmt);
		CHECK(fmtns::block_pixel_count(fmt) == CqFormat_PixelCountOfBlock(cfmt));
		CHECK(fmtns::block_byte_size(fmt) == CqFormat_ByteSizeOfBlock(cfmt));
		CHECK(fmtns::block_byte_size(fmt) == CqFormat_BitSizeOfBlock(cfmt) / 8);

		for (int c = 0; c < 4; ++c) {
			CqFormat_LogicalChannel const lc = (CqFormat_LogicalChannel) c;
			fmtns::LogicalChannel const lcpp = fmtns::from_c_type(lc);
			CHECK((int8_t) fmtns::logical_channel_to_physical(fmt, lcpp) == CqFormat_LogicalChannelToPhysical(cfmt, lc));
			CHECK(fmtns::channel_bit_width(fmt, lcpp) == CqFormat_ChannelBitWidth(cfmt, lc));
			CHECK(fmtns::min(fmt, lcpp) == CqFormat_Min(cfmt, lc));
			CHECK(fmtns::max(fmt, lcpp) == CqFormat_Max(cfmt, lc));

			fmtns::PhysicalChannel const pcpp = (fmtns::PhysicalChannel) c;
			CHECK((int) fmtns::physical_channel_to_logical(fmt, pcpp) ==
			      (int) CqFormat_PhysicalChannelToLogical(cfmt, (int8_t) c));
		}

		CHECK(fmtns::can_decode_logical_pixels_f(fmt) == CqFormat_CanDecodeLogicalPixelsF(cfmt));
		CHECK(fmtns::can_decode_logical_pixels_d(fmt) == CqFormat_CanDecodeLogicalPixelsD(cfmt));
		CHECK(fmtns::can_encode_logical_pixels_f(fmt) == CqFormat_CanEncodeLogicalPixelsF(cfmt));
		CHECK(fmtns::can_encode_logical_pixels_d(fmt) == CqFormat_CanEncodeLogicalPixelsD(cfmt));

		CHECK(fmtns::to_vk_format(fmt) == CqFormat_ToVkFormat(cfmt));
		CHECK(fmtns::from_vk_format(CqFormat_ToVkFormat(cfmt)) == fmtns::from_c_type(CqFormat_FromVkFormat(CqFormat_ToVkFormat(cfmt))));
		CHECK(fmtns::to_dxgi_format(fmt) == CqFormat_ToDXGI_FORMAT(cfmt));
		CHECK(fmtns::to_mtl_pixel_format(fmt) == CqFormat_ToMTLPixelFormat(cfmt));
	}

	CHECK(fmtns::lookup_srgb(128) == CqFormat_LookupSRGB(128));
	CHECK(fmtns::dxgi_format_to_typeless(CQ_DXGI_FORMAT_R8G8B8A8_UNORM) ==
	      CqFormat_DXGI_FORMATToTypeless(CQ_DXGI_FORMAT_R8G8B8A8_UNORM));
	CHECK(fmtns::is_mtl_pixel_format_on_macos(fmtns::to_mtl_pixel_format(fmtns::Format::R8G8B8A8_UNORM)) ==
	      CqFormat_MTLPixelFormat_macOS(CqFormat_ToMTLPixelFormat(CqFormat_R8G8B8A8_UNORM)));
	CHECK(fmtns::is_mtl_pixel_format_on_ios(fmtns::to_mtl_pixel_format(fmtns::Format::R8G8B8A8_UNORM)) ==
	      CqFormat_MTLPixelFormat_iOS(CqFormat_ToMTLPixelFormat(CqFormat_R8G8B8A8_UNORM)));

}
