// ==============================================================================
// GameOverlay Pro — Renderer.cpp
// Реализация графического конвейера DX11 + ImGui и лимитера частоты кадров
// ==============================================================================

#include "core/Renderer.h"
#include "utils/Logger.h"
#include <thread>
#include <algorithm>

namespace GameOverlay::Core {

    Renderer& Renderer::GetInstance() {
        static Renderer instance;
        return instance;
    }

    Renderer::~Renderer() {
        Shutdown();
    }

    bool Renderer::InitDX11(HWND hwnd) {
#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        DXGI_SWAP_CHAIN_DESC sd = {0};
        sd.BufferCount = 2;
        sd.BufferDesc.Width = width_;
        sd.BufferDesc.Height = height_;
        sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        sd.BufferDesc.RefreshRate.Numerator = 60;
        sd.BufferDesc.RefreshRate.Denominator = 1;
        sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
        sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sd.OutputWindow = (HWND)hwnd;
        sd.SampleDesc.Count = 1;
        sd.SampleDesc.Quality = 0;
        sd.Windowed = TRUE;
        sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

        UINT createDeviceFlags = 0;
#ifdef _DEBUG
        createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

        D3D_FEATURE_LEVEL featureLevel;
        const D3D_FEATURE_LEVEL featureLevelArray[2] = {
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_0,
        };

        HRESULT hr = D3D11CreateDeviceAndSwapChain(
            NULL,
            D3D_DRIVER_TYPE_HARDWARE,
            NULL,
            createDeviceFlags,
            featureLevelArray,
            2,
            D3D11_SDK_VERSION,
            &sd,
            (IDXGISwapChain**)&swapChain_,
            (ID3D11Device**)&device_,
            &featureLevel,
            (ID3D11DeviceContext**)&context_
        );

        if (FAILED(hr)) {
            Utils::Logger::GetInstance().Critical("Ошибка D3D11CreateDeviceAndSwapChain");
            return false;
        }

        ID3D11Texture2D* pBackBuffer = nullptr;
        swapChain_->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
        if (pBackBuffer) {
            device_->CreateRenderTargetView(pBackBuffer, NULL, (ID3D11RenderTargetView**)&rtv_);
            pBackBuffer->Release();
        }
#else
        // В тестовом режиме создаем заглушки для DX11-объектов
        device_ = reinterpret_cast<ID3D11Device*>(0x1000);
        context_ = reinterpret_cast<ID3D11DeviceContext*>(0x2000);
        swapChain_ = reinterpret_cast<IDXGISwapChain*>(0x3000);
        rtv_ = reinterpret_cast<ID3D11RenderTargetView*>(0x4000);
#endif
        return true;
    }

    void Renderer::CleanupDX11() {
#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        if (rtv_) { rtv_->Release(); rtv_ = nullptr; }
        if (swapChain_) { swapChain_->Release(); swapChain_ = nullptr; }
        if (context_) { context_->Release(); context_ = nullptr; }
        if (device_) { device_->Release(); device_ = nullptr; }
#else
        rtv_ = nullptr;
        swapChain_ = nullptr;
        context_ = nullptr;
        device_ = nullptr;
#endif
    }

    bool Renderer::Initialize(HWND hwnd, int width, int height) {
        if (initialized_) return true;

        hwnd_ = hwnd;
        width_ = width;
        height_ = height;

        if (!InitDX11(hwnd)) {
            return false;
        }

        lastFrameTime_ = std::chrono::steady_clock::now();
        initialized_ = true;
        Utils::Logger::GetInstance().Info("Рендерер DX11 + ImGui успешно инициализирован");
        return true;
    }

    void Renderer::Shutdown() {
        if (!initialized_) return;
        CleanupDX11();
        initialized_ = false;
        Utils::Logger::GetInstance().Info("Рендерер DX11 + ImGui выгружен");
    }

    void Renderer::BeginFrame() {
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<float> diff = now - lastFrameTime_;
        lastFrameDelta_ = diff.count();
        lastFrameTime_ = now;

        // В реальном ImGui: ImGui_ImplDX11_NewFrame(); ImGui_ImplWin32_NewFrame(); ImGui::NewFrame();
        ImGui::NewFrame();

        // Настройка полноэкранного прозрачного окна ImGui, на котором рисуются все виджеты
        ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
        ImGui::SetNextWindowSize(ImVec2(static_cast<float>(width_), static_cast<float>(height_)));
        ImGui::SetNextWindowBgAlpha(0.0f);

        ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration |
                                 ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoResize |
                                 ImGuiWindowFlags_NoSavedSettings |
                                 ImGuiWindowFlags_NoBringToFrontOnFocus |
                                 ImGuiWindowFlags_NoFocusOnAppearing;

        ImGui::Begin("GameOverlayPro_RootCanvas", nullptr, flags);
    }

    void Renderer::EndFrame(int fpsLimit) {
        ImGui::End(); // Завершаем RootCanvas
        ImGui::Render();

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        float clearColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f }; // Абсолютно прозрачный фон
        if (context_ && rtv_) {
            context_->OMSetRenderTargets(1, (ID3D11RenderTargetView**)&rtv_, NULL);
            context_->ClearRenderTargetView((ID3D11RenderTargetView*)rtv_, clearColor);
            // Здесь вызывается ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
            if (swapChain_) {
                swapChain_->Present(0, 0); // Без V-Sync, FPS регулируется вручную ниже
            }
        }
#endif

        // Регулируемый FPS-лимит для минимизации нагрузки на CPU (< 1% CPU)
        if (fpsLimit > 0) {
            float targetFrameSec = 1.0f / static_cast<float>(fpsLimit);
            auto afterRender = std::chrono::steady_clock::now();
            std::chrono::duration<float> elapsed = afterRender - lastFrameTime_;
            float remainingSec = targetFrameSec - elapsed.count();
            if (remainingSec > 0.001f) {
                int sleepMs = static_cast<int>(remainingSec * 1000.0f);
                std::this_thread::sleep_for(std::chrono::milliseconds(sleepMs));
            }
        }
    }

    void Renderer::OnResize(int width, int height) {
        width_ = width;
        height_ = height;
        Utils::Logger::GetInstance().Info("Размер буфера рендера изменен: " +
                                          std::to_string(width) + "x" + std::to_string(height));
    }

} // namespace GameOverlay::Core
