// Standalone Windows D3D9 diagnostic probe. Not part of DXVK runtime.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <chrono>
#include <cstdio>

int main() {
  HWND window = CreateWindowExW(0, L"STATIC", L"D3D9 present probe",
    WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT,
    800, 600, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
  if (!window) return 1;
  IDirect3D9* api = Direct3DCreate9(D3D_SDK_VERSION);
  if (!api) { DestroyWindow(window); return 2; }
  D3DPRESENT_PARAMETERS pp{};
  pp.Windowed = TRUE;
  pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
  pp.BackBufferFormat = D3DFMT_UNKNOWN;
  pp.hDeviceWindow = window;
  pp.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
  IDirect3DDevice9* device = nullptr;
  HRESULT hr = api->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL,
    window, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &device);
  if (FAILED(hr)) { api->Release(); DestroyWindow(window); return 3; }
  using Clock = std::chrono::steady_clock;
  auto previous = Clock::now();
  std::puts("frame,phase,frame_ms,present_ms,hresult");
  bool stop = false;
  int result = 0;
  for (unsigned frame = 0; frame < 1800 && !stop; ++frame) {
    MSG msg{};
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
      if (msg.message == WM_QUIT) stop = true;
      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }
    if (stop || !IsWindow(window)) break;
    bool menu = (frame / 300) % 2 != 0;
    hr = device->Clear(0, nullptr, D3DCLEAR_TARGET,
      menu ? D3DCOLOR_XRGB(0,0,0) : D3DCOLOR_XRGB(frame % 255,80,120), 1.0f, 0);
    if (FAILED(hr)) { result = 4; break; }
    auto begin = Clock::now();
    hr = device->Present(nullptr, nullptr, nullptr, nullptr);
    auto end = Clock::now();
    std::printf("%u,%s,%.6f,%.6f,0x%08lx\n", frame, menu ? "menu" : "active",
      std::chrono::duration<double,std::milli>(end-previous).count(),
      std::chrono::duration<double,std::milli>(end-begin).count(),
      static_cast<unsigned long>(hr));
    previous = end;
    if (FAILED(hr)) { result = 5; break; }
  }
  device->Release();
  api->Release();
  if (IsWindow(window)) DestroyWindow(window);
  return result;
}
