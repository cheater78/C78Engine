#include "C78EPCH.h"
#include <C78E/Utils/ImGui/ImGuiUtils.h>

#ifdef C78E_PLATFORM_GLFW
#ifdef _MSC_VER
#pragma warning(push, 0)
#endif
#include <backends/imgui_impl_glfw.cpp>
#ifdef _MSC_VER
#pragma warning(pop)
#endif
#endif