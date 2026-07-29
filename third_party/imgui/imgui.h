#ifndef IMGUI_H_MOCK
#define IMGUI_H_MOCK

// ==============================================================================
// Заголовочный файл-адаптер Dear ImGui (содержит интерфейс для автономных тестов)
// При сборке с реальным ImGui на Windows можно использовать стандартный imgui.h.
// ==============================================================================

#include <string>
#include <vector>
#include <cstdint>
#include <functional>
#include <cstdarg>

struct ImVec2 {
    float x = 0.0f;
    float y = 0.0f;
    ImVec2() = default;
    ImVec2(float _x, float _y) : x(_x), y(_y) {}
};

struct ImVec4 {
    float x = 0.0f, y = 0.0f, z = 0.0f, w = 1.0f;
    ImVec4() = default;
    ImVec4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

typedef uint32_t ImU32;
typedef int ImGuiWindowFlags;
typedef int ImGuiCond;

enum ImGuiWindowFlags_ {
    ImGuiWindowFlags_None = 0,
    ImGuiWindowFlags_NoTitleBar = 1 << 0,
    ImGuiWindowFlags_NoResize = 1 << 1,
    ImGuiWindowFlags_NoMove = 1 << 2,
    ImGuiWindowFlags_NoScrollbar = 1 << 3,
    ImGuiWindowFlags_NoCollapse = 1 << 4,
    ImGuiWindowFlags_AlwaysAutoResize = 1 << 5,
    ImGuiWindowFlags_NoBackground = 1 << 6,
    ImGuiWindowFlags_NoSavedSettings = 1 << 7,
    ImGuiWindowFlags_NoMouseInputs = 1 << 8,
    ImGuiWindowFlags_MenuBar = 1 << 9,
    ImGuiWindowFlags_HorizontalScrollbar = 1 << 10,
    ImGuiWindowFlags_NoFocusOnAppearing = 1 << 11,
    ImGuiWindowFlags_NoBringToFrontOnFocus = 1 << 12,
    ImGuiWindowFlags_AlwaysVerticalScrollbar = 1 << 13,
    ImGuiWindowFlags_AlwaysHorizontalScrollbar = 1 << 14,
    ImGuiWindowFlags_NoNavInputs = 1 << 15,
    ImGuiWindowFlags_NoNavFocus = 1 << 16,
    ImGuiWindowFlags_UnsavedDocument = 1 << 17,
    ImGuiWindowFlags_NoDocking = 1 << 18,
    ImGuiWindowFlags_NoDecoration = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse
};

enum ImGuiCond_ {
    ImGuiCond_None = 0,
    ImGuiCond_Always = 1 << 0,
    ImGuiCond_Once = 1 << 1,
    ImGuiCond_FirstUseEver = 1 << 2,
    ImGuiCond_Appearing = 1 << 3
};

struct ImDrawList {
    void AddLine(const ImVec2& /*p1*/, const ImVec2& /*p2*/, ImU32 /*col*/, float /*thickness*/ = 1.0f) {}
    void AddRect(const ImVec2& /*p_min*/, const ImVec2& /*p_max*/, ImU32 /*col*/, float /*rounding*/ = 0.0f, int /*flags*/ = 0, float /*thickness*/ = 1.0f) {}
    void AddRectFilled(const ImVec2& /*p_min*/, const ImVec2& /*p_max*/, ImU32 /*col*/, float /*rounding*/ = 0.0f, int /*flags*/ = 0) {}
    void AddCircle(const ImVec2& /*center*/, float /*radius*/, ImU32 /*col*/, int /*num_segments*/ = 12, float /*thickness*/ = 1.0f) {}
    void AddCircleFilled(const ImVec2& /*center*/, float /*radius*/, ImU32 /*col*/, int /*num_segments*/ = 12) {}
    void AddText(const ImVec2& /*pos*/, ImU32 /*col*/, const char* /*text_begin*/, const char* /*text_end*/ = nullptr) {}
};

struct ImGuiIO {
    ImVec2 DisplaySize{ 1920.0f, 1080.0f };
    float DeltaTime = 0.016f;
    float Framerate = 60.0f;
    bool WantCaptureMouse = false;
    bool WantCaptureKeyboard = false;
};

namespace ImGui {
    inline ImGuiIO& GetIO() {
        static ImGuiIO io;
        return io;
    }
    inline bool Begin(const char* /*name*/, bool* /*p_open*/ = nullptr, ImGuiWindowFlags /*flags*/ = 0) { return true; }
    inline void End() {}
    inline void NewFrame() {}
    inline void Render() {}
    inline void SameLine(float /*offset_from_start_x*/ = 0.0f, float /*spacing*/ = -1.0f) {}
    inline void SetNextWindowPos(const ImVec2& /*pos*/, ImGuiCond /*cond*/ = 0, const ImVec2& /*pivot*/ = ImVec2(0, 0)) {}
    inline void SetNextWindowSize(const ImVec2& /*size*/, ImGuiCond /*cond*/ = 0) {}
    inline void SetNextWindowBgAlpha(float /*alpha*/) {}
    inline ImVec2 GetWindowPos() { return ImVec2(100.0f, 100.0f); }
    inline ImVec2 GetWindowSize() { return ImVec2(200.0f, 150.0f); }
    inline ImDrawList* GetWindowDrawList() {
        static ImDrawList dl;
        return &dl;
    }
    inline void Text(const char* /*fmt*/, ...) {}
    inline void TextColored(const ImVec4& /*col*/, const char* /*fmt*/, ...) {}
    inline void Separator() {}
    inline bool Button(const char* /*label*/, const ImVec2& /*size*/ = ImVec2(0, 0)) { return false; }
    inline bool Checkbox(const char* /*label*/, bool* /*v*/) { return false; }
    inline bool SliderFloat(const char* /*label*/, float* /*v*/, float /*v_min*/, float /*v_max*/, const char* /*format*/ = "%.3f", int /*flags*/ = 0) { return false; }
    inline bool SliderInt(const char* /*label*/, int* /*v*/, int /*v_min*/, int /*v_max*/, const char* /*format*/ = "%d", int /*flags*/ = 0) { return false; }
    inline bool ColorEdit4(const char* /*label*/, float /*col*/[4], int /*flags*/ = 0) { return false; }
    inline void PlotLines(const char* /*label*/, const float* /*values*/, int /*values_count*/, int /*values_offset*/ = 0, const char* /*overlay_text*/ = nullptr, float /*scale_min*/ = 3.402823466e+38F, float /*scale_max*/ = 3.402823466e+38F, ImVec2 /*graph_size*/ = ImVec2(0, 0), int /*stride*/ = sizeof(float)) {}
    inline bool IsWindowHovered(int /*flags*/ = 0) { return false; }
    inline void PushStyleVar(int /*idx*/, float /*val*/) {}
    inline void PushStyleVar(int /*idx*/, const ImVec2& /*val*/) {}
    inline void PopStyleVar(int /*count*/ = 1) {}
    inline void PushStyleColor(int /*idx*/, ImU32 /*col*/) {}
    inline void PopStyleColor(int /*count*/ = 1) {}
    inline ImU32 GetColorU32(const ImVec4& col) {
        return ((uint32_t)(col.w * 255.0f) << 24) |
               ((uint32_t)(col.z * 255.0f) << 16) |
               ((uint32_t)(col.y * 255.0f) << 8)  |
               ((uint32_t)(col.x * 255.0f));
    }
}

#endif // IMGUI_H_MOCK
