#include <C78E/Core/Window/Window.h>

#include <imgui.h>
#include <imgui_internal.h>
#include <C78E/Utils/ImGui/TextureHandle.h>

#ifdef _MSC_VER
#pragma warning(push, 0)
#endif
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <backends/imgui_impl_vulkan.h>
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace C78E::ImGuiImplementation {

    //TODO:: Platform Abstraction

    void init();

    void newFrame();

    void renderDrawData(ImDrawData* draw_data);

}
