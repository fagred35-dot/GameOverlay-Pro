#ifndef GAMEOVERLAY_RENDERER_H
#define GAMEOVERLAY_RENDERER_H

// ==============================================================================
// GameOverlay Pro — Renderer.h
// Инициализация собственного DirectX 11 Swap Chain и Dear ImGui.
// Обеспечивает аппаратное ускорение рендеринга поверх любых игр,
// поддержку Dirty Flag и регулируемый FPS-лимит (30/60 FPS).
// ==============================================================================

#include "core/PlatformHeaders.h"
#include "third_party/imgui/imgui.h"
#include <chrono>

namespace GameOverlay::Core {

    class Renderer {
    public:
        static Renderer& GetInstance();

        bool Initialize(HWND hwnd, int width = 1920, int height = 1080);
        void Shutdown();

        // Начало кадра ImGui (создание главного прозрачного холста)
        void BeginFrame();

        // Завершение кадра, отрисовка и Present через Swap Chain с контролем FPS
        void EndFrame(int fpsLimit = 60);

        void OnResize(int width, int height);

        ID3D11Device* GetDevice() const { return device_; }
        ID3D11DeviceContext* GetContext() const { return context_; }

        float GetLastFrameTimeSeconds() const { return lastFrameDelta_; }

    private:
        Renderer() = default;
        ~Renderer();

        bool InitDX11(HWND hwnd);
        void CleanupDX11();

        ID3D11Device* device_ = nullptr;
        ID3D11DeviceContext* context_ = nullptr;
        IDXGISwapChain* swapChain_ = nullptr;
        ID3D11RenderTargetView* rtv_ = nullptr;

        HWND hwnd_ = nullptr;
        int width_ = 1920;
        int height_ = 1080;
        bool initialized_ = false;

        std::chrono::steady_clock::time_point lastFrameTime_;
        float lastFrameDelta_ = 0.01667f;
    };

} // namespace GameOverlay::Core

#endif // GAMEOVERLAY_RENDERER_H
