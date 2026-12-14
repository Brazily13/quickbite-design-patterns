// QuickBite window version.
// Opens a window with GLFW and draws the app every frame with Dear ImGui.

#include <cstdio>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <GLFW/glfw3.h>   // also brings in the system OpenGL header

#include "gui/GuiApp.h"
#include "gui/Theme.h"

#ifdef __EMSCRIPTEN__
// Browser build: the page calls drawOneFrame() itself, so there is no while loop.
#include <emscripten.h>
#include <GLFW/emscripten_glfw3.h>
#endif

// Prints GLFW errors to the console.
static void onGlfwError(int error, const char* description) {
    std::fprintf(stderr, "GLFW error %d: %s\n", error, description);
}

// Draws one frame. Used by both the desktop loop and the browser.
static void drawOneFrame(GLFWwindow* window, quickbite::gui::GuiApp& app) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    app.drawFrame();
    ImGui::Render();

    // Clear the screen and show the new frame
    int width = 0;
    int height = 0;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);
    const ImVec4& background = quickbite::gui::Theme::colors().background;
    glClearColor(background.x, background.y, background.z, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
}

#ifdef __EMSCRIPTEN__
static GLFWwindow* webWindow = nullptr;
static quickbite::gui::GuiApp* webApp = nullptr;
// Called by the browser for each frame.
static void browserFrame() {
    glfwPollEvents();
    drawOneFrame(webWindow, *webApp);
}
#endif

// Opens the window, runs the app loop, then cleans up.
int main(int, char**) {
    glfwSetErrorCallback(onGlfwError);
    if (!glfwInit()) {
        return 1;
    }

    // Pick the OpenGL version for each platform
#if defined(__EMSCRIPTEN__)
    // Browsers use WebGL 2, which is OpenGL ES 3.0.
    const char* glslVersion = "#version 300 es";
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#elif defined(__APPLE__)
    // macOS needs a "core profile" OpenGL 3.2 context.
    const char* glslVersion = "#version 150";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#else
    // Windows and Linux: OpenGL 3.0.
    const char* glslVersion = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#endif

    // Scale up for high-DPI screens (macOS does this by itself).
    float scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
    GLFWwindow* window = glfwCreateWindow(static_cast<int>(1440 * scale), static_cast<int>(900 * scale),
                                          "QuickBite - Food Ordering & Delivery", nullptr, nullptr);
    if (window == nullptr) {
        std::fprintf(stderr, "Could not open a window. Does this computer support OpenGL 3?\n");
        glfwTerminate();
        return 1;
    }
#ifdef __EMSCRIPTEN__
    emscripten_glfw_make_canvas_resizable(window, "window", nullptr);   // fill the browser tab
#else
    glfwSetWindowSizeLimits(window, static_cast<int>(1240 * scale), static_cast<int>(720 * scale),
                            GLFW_DONT_CARE, GLFW_DONT_CARE);
#endif
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);   // vsync

    // Set up Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;   // the layout is fixed, so don't write an imgui.ini file
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    quickbite::gui::GuiApp::setUpStyle();   // Poppins fonts, rounded shapes, light theme
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(scale);
    style.FontScaleDpi = scale;

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glslVersion);

#ifdef __EMSCRIPTEN__
    // Browser: hand the loop to the page
    ImGui_ImplGlfw_InstallEmscriptenCallbacks(window, "#canvas");
    webWindow = window;
    webApp = new quickbite::gui::GuiApp();
    emscripten_set_main_loop(browserFrame, 0, true);   // runs until the tab is closed
    return 0;
#endif

    // Desktop: draw frames until the window is closed
    {
        quickbite::gui::GuiApp app;
        while (!glfwWindowShouldClose(window)) {
            glfwWaitEventsTimeout(1.0 / 30.0);   // about 30 frames a second, less CPU when idle
            if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0) {   // minimized: just wait
                ImGui_ImplGlfw_Sleep(10);
                continue;
            }
            drawOneFrame(window, app);
        }
    }

    // Clean up
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
