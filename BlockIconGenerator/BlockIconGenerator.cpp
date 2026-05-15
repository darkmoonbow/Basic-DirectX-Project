#define UNICODE
#define _UNICODE

#include <iostream>
#include <filesystem>
#include <vector>

#include <windows.h>
#include <commdlg.h>
#include <commctrl.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "Comctl32.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxgi.lib")

#include <d3d11.h>
#include <DirectXMath.h>
#include <dxgi.h>
#include <d3dcompiler.h>

//directxtk
#include <WICTextureLoader.h>

// headers
#include "MainWindow.hpp"
#include "Vertex.hpp"

ID3D11Device* device = nullptr;
ID3D11DeviceContext* context = nullptr;
IDXGISwapChain* swapChain = nullptr;
ID3D11RenderTargetView* renderTargetView = nullptr;


#define WIDTH 600
#define HEIGHT 600

using namespace DirectX;

struct Uniforms
{
	XMMATRIX mvp;
	XMMATRIX world;

	int ID;
	float pad0;
	float pad1;
	float pad2;

	float iTime;
	XMFLOAT2 iResolution;
	float pad3;

};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	AllocConsole();

	FILE* f;
	freopen_s(&f, "CONOUT$", "w", stdout);
	freopen_s(&f, "CONOUT$", "w", stderr);
	freopen_s(&f, "CONIN$", "r", stdin);

	std::cout << "Console is active..." << std::endl;

	CoInitializeEx(nullptr, COINIT_MULTITHREADED);

	MainWindow win;

	if (!win.Create(
		L"Voxel Icon Generator",
		WS_OVERLAPPEDWINDOW,
		0,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		WIDTH,
		HEIGHT
	)) {
		return -1;
	}

	HWND hwnd = win.Window();

	if (!hwnd) {
		MessageBox(nullptr, L"HWND is NULL. Window creation failed", L"Error", MB_OK);
		return -1;
	}

	DXGI_SWAP_CHAIN_DESC scd = {};
	scd.BufferCount = 1;
	scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	scd.OutputWindow = hwnd;
	scd.SampleDesc.Count = 1;
	scd.Windowed = true;
	scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;


	

	HRESULT hr = D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0,
		nullptr,
		0,
		D3D11_SDK_VERSION,
		&scd,
		&swapChain,
		&device,
		nullptr,
		&context
	);

	if (FAILED(hr)) {
		MessageBox(hwnd, L"Failed to create D3D11 device", L"Error", MB_OK);
	}

	ID3D11Texture2D* backBuffer = nullptr;

	swapChain->GetBuffer(
		0,
		__uuidof(ID3D11Texture2D),
		(void**)&backBuffer);

	device->CreateRenderTargetView(
		backBuffer,
		nullptr,
		&renderTargetView
	);

	context->OMSetRenderTargets(
		1,
		&renderTargetView,
		nullptr
	);

	D3D11_VIEWPORT viewport = {};

	viewport.TopLeftX = 0;
	viewport.TopLeftY = 0;

	viewport.Width = WIDTH;
	viewport.Height = HEIGHT;

	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;

	context->RSSetViewports(1, &viewport);

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	bool running = true;

	MSG msg = {};

	while (running) {
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT)
				running = false;

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		float color[4] = { 0.5f, 0.7f, 0.95f, 1.0f };

		context->ClearRenderTargetView(
			renderTargetView,
			color
		);

		swapChain->Present(1, 0);

		
	}
	CoUninitialize();

	return 0;
}