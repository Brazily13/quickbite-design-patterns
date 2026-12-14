#include "gui/Theme.h"

#include "PoppinsFont.h"

namespace quickbite {
namespace gui {

namespace {

// The current colours, fonts and mode
Palette palette;
Fonts loadedFonts;
bool darkMode = false;

// Body text size in pixels
constexpr float BASE_SIZE = 17.0f;

// Turns a hex colour like 0xFF6A2C into an ImGui colour
ImVec4 hex(unsigned int rgb, float alpha = 1.0f) {
    return ImVec4(((rgb >> 16) & 0xFF) / 255.0f, ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f, alpha);
}

// Blends colour a towards b (t = 0 gives a, t = 1 gives b)
ImVec4 mix(const ImVec4& a, const ImVec4& b, float t) {
    return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}

// Returns the colour with a new transparency
ImVec4 alpha(ImVec4 c, float a) {
    c.w = a;
    return c;
}

// Colours for light mode
Palette lightPalette() {
    Palette p;
    p.background = hex(0xFFF6EC);
    p.surface = hex(0xFFFFFF);
    p.surfaceAlt = hex(0xFFF0E1);
    p.border = hex(0xF1DFCC);
    p.text = hex(0x2A1F17);
    p.textMuted = hex(0x8E7A68);
    p.primary = hex(0xFF6A2C);
    p.primaryHover = hex(0xFF844D);
    p.primaryActive = hex(0xE5571B);
    p.accent = hex(0xFF3E7A);
    p.success = hex(0x1FAE6C);
    p.danger = hex(0xEC4152);
    p.warning = hex(0xF5A300);
    p.info = hex(0x3B82F6);
    p.purple = hex(0x8B5CF6);
    p.teal = hex(0x12A89A);
    p.shadow = hex(0x8A4B14, 0.10f);
    return p;
}

// Colours for dark mode
Palette darkPalette() {
    Palette p;
    p.background = hex(0x15121C);
    p.surface = hex(0x221C2C);
    p.surfaceAlt = hex(0x2C2539);
    p.border = hex(0x392F4B);
    p.text = hex(0xF6F1FA);
    p.textMuted = hex(0xA99CBA);
    p.primary = hex(0xFF7A3D);
    p.primaryHover = hex(0xFF9461);
    p.primaryActive = hex(0xE8662B);
    p.accent = hex(0xFF4F8B);
    p.success = hex(0x34D399);
    p.danger = hex(0xF87171);
    p.warning = hex(0xFBBF24);
    p.info = hex(0x60A5FA);
    p.purple = hex(0xA78BFA);
    p.teal = hex(0x2DD4BF);
    p.shadow = hex(0x000000, 0.35f);
    return p;
}

}  // namespace

// Loads the three Poppins fonts and makes regular the default
void Theme::loadFonts() {
    ImGuiIO& io = ImGui::GetIO();
    loadedFonts.regular = io.Fonts->AddFontFromMemoryCompressedBase85TTF(poppins_regular_compressed_data_base85, BASE_SIZE);
    loadedFonts.semibold = io.Fonts->AddFontFromMemoryCompressedBase85TTF(poppins_semibold_compressed_data_base85, BASE_SIZE);
    loadedFonts.bold = io.Fonts->AddFontFromMemoryCompressedBase85TTF(poppins_bold_compressed_data_base85, BASE_SIZE);
    io.FontDefault = loadedFonts.regular;
}

// Sets ImGui's spacing, padding and corner rounding
void Theme::applySizes() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.FontSizeBase = BASE_SIZE;
    style.WindowPadding = ImVec2(18, 16);
    style.FramePadding = ImVec2(12, 7);
    style.ItemSpacing = ImVec2(10, 9);
    style.ItemInnerSpacing = ImVec2(8, 6);
    style.CellPadding = ImVec2(10, 8);
    style.IndentSpacing = 20;
    style.ScrollbarSize = 11;
    style.GrabMinSize = 14;
    style.WindowRounding = 0;
    style.ChildRounding = 16;
    style.PopupRounding = 16;
    style.FrameRounding = 10;
    style.GrabRounding = 10;
    style.ScrollbarRounding = 10;
    style.TabRounding = 10;
    style.WindowBorderSize = 0;
    style.ChildBorderSize = 0;
    style.PopupBorderSize = 0;
    style.FrameBorderSize = 0;
    style.SeparatorTextBorderSize = 2;
}

// Picks the light or dark palette and copies it into ImGui's colour slots
void Theme::applyColors(bool dark) {
    darkMode = dark;
    palette = dark ? darkPalette() : lightPalette();
    const Palette& p = palette;

    ImVec4* c = ImGui::GetStyle().Colors;
    c[ImGuiCol_Text] = p.text;
    c[ImGuiCol_TextDisabled] = p.textMuted;
    c[ImGuiCol_WindowBg] = p.background;
    c[ImGuiCol_ChildBg] = ImVec4(0, 0, 0, 0);          // cards draw their own backgrounds
    c[ImGuiCol_PopupBg] = p.surface;
    c[ImGuiCol_Border] = p.border;
    c[ImGuiCol_BorderShadow] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_FrameBg] = p.surfaceAlt;
    c[ImGuiCol_FrameBgHovered] = mix(p.surfaceAlt, p.primary, 0.12f);
    c[ImGuiCol_FrameBgActive] = mix(p.surfaceAlt, p.primary, 0.20f);
    c[ImGuiCol_TitleBg] = p.primary;
    c[ImGuiCol_TitleBgActive] = p.primary;
    c[ImGuiCol_TitleBgCollapsed] = p.primary;
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = alpha(p.textMuted, 0.30f);
    c[ImGuiCol_ScrollbarGrabHovered] = alpha(p.textMuted, 0.50f);
    c[ImGuiCol_ScrollbarGrabActive] = alpha(p.textMuted, 0.70f);
    c[ImGuiCol_CheckMark] = p.primary;
    c[ImGuiCol_SliderGrab] = p.primary;
    c[ImGuiCol_SliderGrabActive] = p.primaryActive;
    c[ImGuiCol_Button] = mix(p.surfaceAlt, p.border, 0.5f);   // plain buttons stay neutral
    c[ImGuiCol_ButtonHovered] = mix(p.surfaceAlt, p.primary, 0.25f);
    c[ImGuiCol_ButtonActive] = mix(p.surfaceAlt, p.primary, 0.40f);
    c[ImGuiCol_Header] = alpha(p.primary, 0.16f);
    c[ImGuiCol_HeaderHovered] = alpha(p.primary, 0.26f);
    c[ImGuiCol_HeaderActive] = alpha(p.primary, 0.36f);
    c[ImGuiCol_Separator] = p.border;
    c[ImGuiCol_SeparatorHovered] = p.primary;
    c[ImGuiCol_SeparatorActive] = p.primary;
    c[ImGuiCol_ResizeGrip] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_TableHeaderBg] = p.surfaceAlt;
    c[ImGuiCol_TableBorderStrong] = p.border;
    c[ImGuiCol_TableBorderLight] = p.border;
    c[ImGuiCol_TableRowBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_TableRowBgAlt] = alpha(p.surfaceAlt, 0.55f);
    c[ImGuiCol_TextSelectedBg] = alpha(p.primary, 0.30f);
    c[ImGuiCol_NavCursor] = p.primary;
    // Dims the window behind popups
    c[ImGuiCol_ModalWindowDimBg] = dark ? ImVec4(0, 0, 0, 0.60f) : hex(0x3A2412, 0.35f);
}

bool Theme::isDark() {
    return darkMode;
}

const Palette& Theme::colors() {
    return palette;
}

const Fonts& Theme::fonts() {
    return loadedFonts;
}

float Theme::baseSize() {
    return BASE_SIZE;
}

}  // namespace gui
}  // namespace quickbite
