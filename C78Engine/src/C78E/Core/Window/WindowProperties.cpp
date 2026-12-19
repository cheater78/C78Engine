#include "C78EPCH.h"
#include "WindowProperties.h"

namespace C78E {

	const std::array<Math::ivec2, 25> Resolution::s_Resolutions = {
		Math::ivec2{ 640,  360},
		Math::ivec2{ 640,  480},
		Math::ivec2{ 800,  600},
		Math::ivec2{1024,  768},
		Math::ivec2{1280,  720},
		Math::ivec2{1280,  800},
		Math::ivec2{1280, 1024},
		Math::ivec2{1360,  768},
		Math::ivec2{1366,  768},
		Math::ivec2{1440,  900},
		Math::ivec2{1600,  900},
		Math::ivec2{1600, 1200},
		Math::ivec2{1680, 1050},
		Math::ivec2{1920, 1080},
		Math::ivec2{1920, 1200},
		Math::ivec2{2048, 1152},
		Math::ivec2{2048, 1536},
		Math::ivec2{2560, 1080},
		Math::ivec2{2560, 1440},
		Math::ivec2{2560, 1600},
		Math::ivec2{3440, 1440},
		Math::ivec2{3840, 2160},
		Math::ivec2{5120, 2880},
		Math::ivec2{7680, 2160},
		Math::ivec2{7680, 4320}
	};

	Math::ivec2 Resolution::resolution(Resolution resolution) {
		C78E_CORE_VALIDATE(resolution.m_Resolution < 25, return s_Resolutions[FHD], "Window::Resolution::resolution: resolution was illegal!")
			return s_Resolutions[resolution.m_Resolution];
	}

	std::string Resolution::resolutionToString(const Resolution& resolution) {
		switch (resolution.m_Resolution) {
		case C78E::Resolution::nHD:		return "Resolution::nHD(640x360)";
		case C78E::Resolution::VGA:		return "Resolution::VGA(640x480)";
		case C78E::Resolution::SVGA:	return "Resolution::SVGA(800x600)";
		case C78E::Resolution::XGA:		return "Resolution::XGA(1024x768)";
		case C78E::Resolution::WXGA:	return "Resolution::WXGA(1280x720)";
		case C78E::Resolution::WXGAe:	return "Resolution::WXGAe(1280x800)";
		case C78E::Resolution::SXGA:	return "Resolution::SXGA(1280x1024)";
		case C78E::Resolution::HD:		return "Resolution::HD(1360x768)";
		case C78E::Resolution::HDe:		return "Resolution::HDe(1366x768)";
		case C78E::Resolution::WXGAp:	return "Resolution::WXGAp(1440x900)";
		case C78E::Resolution::HDp:		return "Resolution::HDp(1600x900)";
		case C78E::Resolution::UXGA:	return "Resolution::UXGA(1600x1200)";
		case C78E::Resolution::WSXGAp:	return "Resolution::WSXGAp(1680x1050)";
		case C78E::Resolution::FHD:		return "Resolution::FHD(1920x1080)";
		case C78E::Resolution::WUXGA:	return "Resolution::WUXGA(1920x1200)";
		case C78E::Resolution::QWXGA:	return "Resolution::QWXGA(2048x1152)";
		case C78E::Resolution::QXGA:	return "Resolution::QXGA(2048x1536)";
		case C78E::Resolution::UWFHD:	return "Resolution::UWFHD(2560x1080)";
		case C78E::Resolution::QHD:		return "Resolution::QHD(2560x1440)";
		case C78E::Resolution::WQXGA:	return "Resolution::WQXGA(2560x1600)";
		case C78E::Resolution::UWQHD:	return "Resolution::UWQHD(3440x1440)";
		case C78E::Resolution::UHD_4K:	return "Resolution::UHD_4K(3840x2160)";
		case C78E::Resolution::UHD_5K:	return "Resolution::UHD_5K(5120x2880)";
		case C78E::Resolution::DUHD:	return "Resolution::DUHD(7680x2160)";
		case C78E::Resolution::UHD_8K:	return "Resolution::UHD_8K(7680x4320)";
		default: return "Resolution::None";
		}
	}

	Resolution Resolution::resolutionFromString(const std::string& resolutionString) {
		if (resolutionString == "Resolution::nHD(640x360)")			return C78E::Resolution::nHD;
		if (resolutionString == "Resolution::VGA(640x480)")			return C78E::Resolution::VGA;
		if (resolutionString == "Resolution::SVGA(800x600)")		return C78E::Resolution::SVGA;
		if (resolutionString == "Resolution::XGA(1024x768)")		return C78E::Resolution::XGA;
		if (resolutionString == "Resolution::WXGA(1280x720)")		return C78E::Resolution::WXGA;
		if (resolutionString == "Resolution::WXGAe(1280x800)")		return C78E::Resolution::WXGAe;
		if (resolutionString == "Resolution::SXGA(1280x1024)")		return C78E::Resolution::SXGA;
		if (resolutionString == "Resolution::HD(1360x768)")			return C78E::Resolution::HD;
		if (resolutionString == "Resolution::HDe(1366x768)")		return C78E::Resolution::HDe;
		if (resolutionString == "Resolution::WXGAp(1440x900)")		return C78E::Resolution::WXGAp;
		if (resolutionString == "Resolution::HDp(1600x900)")		return C78E::Resolution::HDp;
		if (resolutionString == "Resolution::UXGA(1600x1200)")		return C78E::Resolution::UXGA;
		if (resolutionString == "Resolution::WSXGAp(1680x1050)")	return C78E::Resolution::WSXGAp;
		if (resolutionString == "Resolution::FHD(1920x1080)")		return C78E::Resolution::FHD;
		if (resolutionString == "Resolution::WUXGA(1920x1200)")		return C78E::Resolution::WUXGA;
		if (resolutionString == "Resolution::QWXGA(2048x1152)")		return C78E::Resolution::QWXGA;
		if (resolutionString == "Resolution::QXGA(2048x1536)")		return C78E::Resolution::QXGA;
		if (resolutionString == "Resolution::UWFHD(2560x1080)")		return C78E::Resolution::UWFHD;
		if (resolutionString == "Resolution::QHD(2560x1440)")		return C78E::Resolution::QHD;
		if (resolutionString == "Resolution::WQXGA(2560x1600)")		return C78E::Resolution::WQXGA;
		if (resolutionString == "Resolution::UWQHD(3440x1440)")		return C78E::Resolution::UWQHD;
		if (resolutionString == "Resolution::UHD_4K(3840x2160)")	return C78E::Resolution::UHD_4K;
		if (resolutionString == "Resolution::UHD_5K(5120x2880)")	return C78E::Resolution::UHD_5K;
		if (resolutionString == "Resolution::DUHD(7680x2160)")		return C78E::Resolution::DUHD;
		if (resolutionString == "Resolution::UHD_8K(7680x4320)")	return C78E::Resolution::UHD_8K;
		return C78E::Resolution::FHD;
	}

	const std::array<Math::ivec2, 25>& Resolution::resolutions() {
		return s_Resolutions;
	}

	const std::array<uint8_t, 25>& Resolution::resolutionTypes() {
		static const std::array<uint8_t, 25> resolutionTypes{ 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
		return resolutionTypes;
	}

}