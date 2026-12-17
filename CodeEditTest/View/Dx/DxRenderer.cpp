/*@file
*************************************************************************
模块:  CodeEditTest
文件:  DxRenderer.cpp
功能:  D3D11 主窗口渲染器实现（2D 标题栏、标题贴图、3D 立方体 Logo）
作者:  tangweichao, 2026.12.15
************************************************************************/
/*
TANG01: 整体初始化入口
TANG02: 设备与交换链初始化
	ID3D11Device
	ID3D11DeviceContext
	IDXGISwapChain
	-
	D3D_FEATURE_LEVEL
	DXGI_SWAP_CHAIN_DESC
	DXGI_FORMAT
	DXGI_USAGE
	DXGI_SWAP_EFFECT
	D3D_DRIVER_TYPE
	D3D11_SDK_VERSION
	-
	D3D11CreateDeviceAndSwapChain

TANG03: 渲染目标与深度模板
	ID3D11Texture2D
	ID3D11RenderTargetView
	ID3D11Texture2D
	ID3D11DepthStencilView
	-
	D3D11_TEXTURE2D_DESC
	DXGI_FORMAT
	D3D11_USAGE
	D3D11_BIND_FLAG
	IID_PPV_ARGS
	-
	IDXGISwapChain::GetBuffer()
	ID3D11Device::CreateRenderTargetView()
	ID3D11Device::CreateTexture2D()
	ID3D11Device::CreateDepthStencilView()

TANG04: 着色器与管线状态资源
	ID3DBlob
	ID3D11VertexShader
	ID3D11PixelShader
	ID3D11InputLayout
	ID3D11RasterizerState
	ID3D11DepthStencilState
	ID3D11BlendState
	ID3D11SamplerState
	ID3D11Buffer
	-
	D3D11_INPUT_ELEMENT_DESC
	DXGI_FORMAT_R32G32_FLOAT
	DXGI_FORMAT_R32G32B32_FLOAT
	DXGI_FORMAT_R32G32B32A32_FLOAT
	D3D11_INPUT_CLASSIFICATION
	D3D11_RASTERIZER_DESC
	D3D11_FILL_MODE
	D3D11_CULL_MODE
	D3D11_DEPTH_STENCIL_DESC
	D3D11_DEPTH_WRITE_MASK
	D3D11_COMPARISON_FUNC
	D3D11_BLEND_DESC
	D3D11_BLEND
	D3D11_BLEND_OP
	D3D11_COLOR_WRITE_ENABLE
	D3D11_SAMPLER_DESC
	D3D11_FILTER
	D3D11_TEXTURE_ADDRESS_MODE
	D3D11_BUFFER_DESC
	D3D11_USAGE
	D3D11_BIND_FLAG
	D3DCOMPILE_ENABLE_STRICTNESS
	XMFLOAT4X4
	-
	D3DCompile()
	ID3DBlob::GetBufferPointer()、GetBufferSize()
	ID3D11Device::CreateVertexShader()
	ID3D11Device::CreatePixelShader()
	ID3D11Device::CreateInputLayout()
	ID3D11Device::CreateRasterizerState()
	ID3D11Device::CreateDepthStencilState()
	ID3D11Device::CreateBlendState()
	ID3D11Device::CreateSamplerState()
	ID3D11Device::CreateBuffer()

TANG05: 2D/文字/3D 几何缓冲
	ID3D11Buffer
	-
	D3D11_BUFFER_DESC			顶点缓冲/索引缓冲描述
	D3D11_SUBRESOURCE_DATA		立方体顶点和索引的初始数据
	D3D11_USAGE_DYNAMIC			2D/文字动态缓冲
	D3D11_USAGE_DEFAULT			立方体静态缓冲
	D3D11_BIND_VERTEX_BUFFER	顶点缓冲绑定类型
	D3D11_BIND_INDEX_BUFFER		索引缓冲绑定类型
	D3D11_CPU_ACCESS_WRITE		允许 CPU 写入动态缓冲
	Vertex2D					自定义 2D 顶点结构：位置 + 颜色
	VertexText					自定义文字顶点结构：位置 + UV + 颜色
	Vertex3D					自定义 3D 顶点结构：位置 + 颜色
	-
	ID3D11Device::CreateBuffer()

TANG06: 标题纹理创建
	ID3D11Texture2D
	ID3D11ShaderResourceView
	-
	D3D11_TEXTURE2D_DESC			标题纹理描述：宽高、MipLevels、ArraySize、格式、采样、Usage、BindFlags
	DXGI_FORMAT_R8G8B8A8_UNORM		标题纹理像素格式
	D3D11_USAGE_DEFAULT				默认 GPU 资源
	D3D11_BIND_SHADER_RESOURCE		作为像素着色器采样资源
	-
	ID3D11Device::CreateTexture2D()
	ID3D11Device::CreateShaderResourceView()
	
-	
TANG07: Resize 重建交换链和渲染目标
	ID3D11DeviceContext									解除绑定、重新设置视口
	ID3D11RenderTargetView								释放旧 RTV
	ID3D11DepthStencilView								释放旧 DSV
	ID3D11Texture2D										释放旧深度纹理
	IDXGISwapChain										调用 ResizeBuffers() 重建后缓冲
	ID3D11RenderTargetView								绑定到输出合并阶段
	-
	D3D11_VIEWPORT										重建后设置新的全窗口视口
	DXGI_FORMAT_UNKNOWN									调用 ResizeBuffers() 时保持原格式
	-
	ID3D11DeviceContext::OMSetRenderTargets()
	IDXGISwapChain::ResizeBuffers()
	ID3D11DeviceContext::RSSetViewports()

-
TANG08: 渲染阶段（含标题纹理更新、UI 几何构建、2D UI、标题文字、3D Logo、Present）
	ID3D11DeviceContext									所有绘制命令和状态设置
	ID3D11RenderTargetView								颜色渲染目标
	ID3D11DepthStencilView								3D 深度模板目标
	IDXGISwapChain										Present() 提交画面
	ID3D11RasterizerState								设置光栅化状态
	ID3D11DepthStencilState								3D 开关深度、2D 关闭深度
	ID3D11BlendState									标题文字透明混合
	ID3D11SamplerState									标题纹理采样
	ID3D11ShaderResourceView							标题文字纹理资源
	ID3D11Texture2D										标题文字纹理
	ID3D11Buffer										2D UI / 文字顶点缓冲
	ID3D11InputLayout									输入布局
	ID3D11VertexShader									顶点着色器
	ID3D11PixelShader									像素着色器
	-
	D3D11_VIEWPORT										全窗口视口和 Logo 44×44 小视口
	D3D11_MAPPED_SUBRESOURCE							Map() 后得到 CPU 可写的映射内存
	D3D11_MAP											使用 D3D11_MAP_WRITE_DISCARD 重写动态顶点缓冲
	D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST				两个阶段都以三角形列表绘制
	D3D11_CLEAR_FLAG / D3D11_CLEAR_DEPTH				清空深度缓冲
	DXGI_FORMAT_R16_UINT								立方体索引缓冲格式为 16 位无符号整数
	XMFLOAT4 / XMFLOAT4X4 / XMMATRIX					颜色、MVP 矩阵等 DirectXMath 数据
	Vertex2D / VertexText / Vertex3D					自定义顶点结构体
	-
	ID3D11DeviceContext::UpdateSubresource()
	ID3D11Texture2D（m_titleTexture）
	ID3D11DeviceContext::Map()
	ID3D11DeviceContext::Unmap()
	ID3D11DeviceContext::IASetInputLayout()
	ID3D11DeviceContext::IASetPrimitiveTopology()
	ID3D11DeviceContext::IASetVertexBuffers()
	ID3D11DeviceContext::VSSetShader()
	ID3D11DeviceContext::PSSetShader()
	ID3D11DeviceContext::Draw()
	ID3D11DeviceContext::UpdateSubresource()（视口常量缓冲）
	ID3D11DeviceContext::VSSetConstantBuffers()
	ID3D11DeviceContext::OMSetDepthStencilState()（使用 m_depthDisabled）
	ID3D11DeviceContext::OMSetBlendState()
	ID3D11DeviceContext::Map() / Unmap()（文字顶点缓冲）
	ID3D11DeviceContext::IASetInputLayout()
	ID3D11DeviceContext::IASetPrimitiveTopology()
	ID3D11DeviceContext::IASetVertexBuffers()
	ID3D11DeviceContext::VSSetShader() / PSSetShader()
	ID3D11DeviceContext::PSSetShaderResources()（绑定/解绑 m_titleSrv）
	ID3D11DeviceContext::PSSetSamplers()（绑定 m_sampler）
	ID3D11DeviceContext::Draw()
	ID3D11DeviceContext::ClearDepthStencilView()
	ID3D11DeviceContext::RSSetViewports()（Logo 视口）
	ID3D11DeviceContext::OMSetDepthStencilState()（使用 m_depthEnabled）
	ID3D11DeviceContext::OMSetBlendState()
	ID3D11DeviceContext::UpdateSubresource()（上传 MVP 矩阵到 m_cbCube）
	ID3D11DeviceContext::VSSetConstantBuffers()
	ID3D11DeviceContext::IASetVertexBuffers()
	ID3D11DeviceContext::IASetIndexBuffer()
	ID3D11DeviceContext::IASetInputLayout()
	ID3D11DeviceContext::IASetPrimitiveTopology()
	ID3D11DeviceContext::VSSetShader() / PSSetShader()
	ID3D11DeviceContext::DrawIndexed()
	ID3D11DeviceContext::ClearRenderTargetView()
	ID3D11DeviceContext::ClearDepthStencilView()
	ID3D11DeviceContext::OMSetRenderTargets()
	ID3D11DeviceContext::RSSetViewports()
	ID3D11DeviceContext::RSSetState()
	IDXGISwapChain::Present()

-
TANG09: Shutdown 资源释放
	ID3D11DeviceContext
	ID3D11ShaderResourceView
	ID3D11Texture2D
	ID3D11SamplerState
	ID3D11BlendState
	ID3D11DepthStencilState
	ID3D11RasterizerState
	ID3D11Buffer
	ID3D11Buffer
	ID3D11InputLayout
	ID3D11PixelShader / ID3D11VertexShader
	ID3D11DepthStencilView
	ID3D11Texture2D
	ID3D11RenderTargetView
	IDXGISwapChain
	ID3D11DeviceContext
	ID3D11Device
	-
	ID3D11DeviceContext::ClearState()
	ID3D11DeviceContext::Flush()

*/
#include "pch.h"
#include "DxRenderer.h"

#include <d3dcompiler.h>
#include <algorithm>
#include <cmath>
#include <cstring>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

using namespace DirectX;

namespace nsCodeEditTest
{
	namespace
	{
		const int kMax2DVertices = 2048;
		const int kTitleTextureWidth = 1024;
		const int kTitleTextureHeight = 40;

		const char* kShader2D = R"hlsl(
cbuffer CBViewport : register(b0)
{
	float2 viewport;
	float2 pad;
};
struct VSIn
{
	float2 pos : POSITION;
	float4 color : COLOR;
};
struct PSIn
{
	float4 pos : SV_POSITION;
	float4 color : COLOR;
};
PSIn main(VSIn input)
{
	PSIn output;
	float2 ndc;
	ndc.x = input.pos.x / viewport.x * 2.0f - 1.0f;
	ndc.y = 1.0f - input.pos.y / viewport.y * 2.0f;
	output.pos = float4(ndc, 0.0f, 1.0f);
	output.color = input.color;
	return output;
}
)hlsl";

		const char* kPixel2D = R"hlsl(
struct PSIn
{
	float4 pos : SV_POSITION;
	float4 color : COLOR;
};
float4 main(PSIn input) : SV_TARGET
{
	return input.color;
}
)hlsl";

		const char* kShaderText = R"hlsl(
cbuffer CBViewport : register(b0)
{
	float2 viewport;
	float2 pad;
};
struct VSIn
{
	float2 pos : POSITION;
	float2 uv : TEXCOORD0;
	float4 color : COLOR;
};
struct PSIn
{
	float4 pos : SV_POSITION;
	float2 uv : TEXCOORD0;
	float4 color : COLOR;
};
PSIn main(VSIn input)
{
	PSIn output;
	float2 ndc;
	ndc.x = input.pos.x / viewport.x * 2.0f - 1.0f;
	ndc.y = 1.0f - input.pos.y / viewport.y * 2.0f;
	output.pos = float4(ndc, 0.0f, 1.0f);
	output.uv = input.uv;
	output.color = input.color;
	return output;
}
)hlsl";

		const char* kPixelText = R"hlsl(
Texture2D titleTexture : register(t0);
SamplerState titleSampler : register(s0);
struct PSIn
{
	float4 pos : SV_POSITION;
	float2 uv : TEXCOORD0;
	float4 color : COLOR;
};
float4 main(PSIn input) : SV_TARGET
{
	float alpha = titleTexture.Sample(titleSampler, input.uv).r;
	return float4(input.color.rgb, input.color.a * alpha);
}
)hlsl";

		const char* kShaderCube = R"hlsl(
cbuffer CBCube : register(b0)
{
	row_major float4x4 mvp;
};
struct VSIn
{
	float3 pos : POSITION;
	float4 color : COLOR;
};
struct PSIn
{
	float4 pos : SV_POSITION;
	float4 color : COLOR;
};
PSIn main(VSIn input)
{
	PSIn output;
	output.pos = mul(float4(input.pos, 1.0f), mvp);
	output.color = input.color;
	return output;
}
)hlsl";

		const char* kPixelCube = R"hlsl(
struct PSIn
{
	float4 pos : SV_POSITION;
	float4 color : COLOR;
};
float4 main(PSIn input) : SV_TARGET
{
	return input.color;
}
)hlsl";

		bool CompileShader(const char* source, const char* entry, const char* target, ID3DBlob** blob)
		{
			Microsoft::WRL::ComPtr<ID3DBlob> errors;
			HRESULT hr = ::D3DCompile(source, std::strlen(source), nullptr, nullptr, nullptr,
				entry, target, D3DCOMPILE_ENABLE_STRICTNESS, 0, blob, &errors);
			if (FAILED(hr))
			{
				if (errors)
				{
					::OutputDebugStringA(reinterpret_cast<const char*>(errors->GetBufferPointer()));
				}
				return false;
			}
			return true;
		}

		XMFLOAT4 MakeColor(float r, float g, float b, float a = 1.0f)
		{
			return XMFLOAT4(r, g, b, a);
		}
	}

	CDxRenderer::CDxRenderer()
	{
		m_vertices2D.reserve(kMax2DVertices);
	}

	CDxRenderer::~CDxRenderer()
	{
		Shutdown();
	}

	// TANG02: 设备与交换链初始化：优先硬件 D3D11 设备，硬件不可用时回退到 WARP 软件设备。
	bool CDxRenderer::CreateDevice(HWND hwnd, int width, int height)
	{
		D3D_FEATURE_LEVEL levels[] = {
			D3D_FEATURE_LEVEL_11_0,
			D3D_FEATURE_LEVEL_10_1,
			D3D_FEATURE_LEVEL_10_0,
		};
		D3D_FEATURE_LEVEL obtained = D3D_FEATURE_LEVEL_11_0;

		DXGI_SWAP_CHAIN_DESC desc = {};
		desc.BufferCount = 1;
		desc.BufferDesc.Width = static_cast<UINT>(width);
		desc.BufferDesc.Height = static_cast<UINT>(height);
		desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		desc.OutputWindow = hwnd;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.Windowed = TRUE;
		desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

		HRESULT hr = ::D3D11CreateDeviceAndSwapChain(
			nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
			levels, _countof(levels), D3D11_SDK_VERSION,
			&desc, m_swapChain.GetAddressOf(), m_device.GetAddressOf(),
			&obtained, m_context.GetAddressOf());
		if (FAILED(hr))
		{
			hr = ::D3D11CreateDeviceAndSwapChain(
				nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0,
				levels, _countof(levels), D3D11_SDK_VERSION,
				&desc, m_swapChain.GetAddressOf(), m_device.GetAddressOf(),
				&obtained, m_context.GetAddressOf());
		}
		return SUCCEEDED(hr);
	}

	// TANG03: 渲染目标初始化：从交换链后缓冲创建 RTV，并创建深度模板纹理及 DSV 供 3D 深度测试使用。
	bool CDxRenderer::CreateRenderTargets()
	{
		Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
		HRESULT hr = m_swapChain->GetBuffer(0, IID_PPV_ARGS(backBuffer.GetAddressOf()));
		if (FAILED(hr))
		{
			return false;
		}

		hr = m_device->CreateRenderTargetView(backBuffer.Get(), nullptr, m_rtv.GetAddressOf());
		if (FAILED(hr))
		{
			return false;
		}

		D3D11_TEXTURE2D_DESC depthDesc = {};
		depthDesc.Width = static_cast<UINT>(m_width);
		depthDesc.Height = static_cast<UINT>(m_height);
		depthDesc.MipLevels = 1;
		depthDesc.ArraySize = 1;
		depthDesc.Format = DXGI_FORMAT_D32_FLOAT;
		depthDesc.SampleDesc.Count = 1;
		depthDesc.Usage = D3D11_USAGE_DEFAULT;
		depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

		hr = m_device->CreateTexture2D(&depthDesc, nullptr, m_depthTexture.GetAddressOf());
		if (FAILED(hr))
		{
			return false;
		}

		hr = m_device->CreateDepthStencilView(m_depthTexture.Get(), nullptr, m_dsv.GetAddressOf());
		return SUCCEEDED(hr);
	}

	// TANG04: 管线资源初始化：编译 HLSL、创建着色器对象/输入布局/光栅化/深度/混合/采样器状态和常量缓冲。
	bool CDxRenderer::CreateResources()
	{
		Microsoft::WRL::ComPtr<ID3DBlob> vs2D;
		Microsoft::WRL::ComPtr<ID3DBlob> ps2D;
		Microsoft::WRL::ComPtr<ID3DBlob> vsText;
		Microsoft::WRL::ComPtr<ID3DBlob> psText;
		Microsoft::WRL::ComPtr<ID3DBlob> vsCube;
		Microsoft::WRL::ComPtr<ID3DBlob> psCube;

		if (!CompileShader(kShader2D, "main", "vs_4_0", vs2D.GetAddressOf()) ||
			!CompileShader(kPixel2D, "main", "ps_4_0", ps2D.GetAddressOf()) ||
			!CompileShader(kShaderText, "main", "vs_4_0", vsText.GetAddressOf()) ||
			!CompileShader(kPixelText, "main", "ps_4_0", psText.GetAddressOf()) ||
			!CompileShader(kShaderCube, "main", "vs_4_0", vsCube.GetAddressOf()) ||
			!CompileShader(kPixelCube, "main", "ps_4_0", psCube.GetAddressOf()))
		{
			return false;
		}

		if (FAILED(m_device->CreateVertexShader(vs2D->GetBufferPointer(), vs2D->GetBufferSize(), nullptr, m_vs2D.GetAddressOf())) ||
			FAILED(m_device->CreatePixelShader(ps2D->GetBufferPointer(), ps2D->GetBufferSize(), nullptr, m_ps2D.GetAddressOf())) ||
			FAILED(m_device->CreateVertexShader(vsText->GetBufferPointer(), vsText->GetBufferSize(), nullptr, m_vsText.GetAddressOf())) ||
			FAILED(m_device->CreatePixelShader(psText->GetBufferPointer(), psText->GetBufferSize(), nullptr, m_psText.GetAddressOf())) ||
			FAILED(m_device->CreateVertexShader(vsCube->GetBufferPointer(), vsCube->GetBufferSize(), nullptr, m_vsCube.GetAddressOf())) ||
			FAILED(m_device->CreatePixelShader(psCube->GetBufferPointer(), psCube->GetBufferSize(), nullptr, m_psCube.GetAddressOf())))
		{
			return false;
		}

		D3D11_INPUT_ELEMENT_DESC layout2D[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
		D3D11_INPUT_ELEMENT_DESC layoutText[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
		D3D11_INPUT_ELEMENT_DESC layoutCube[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};

		if (FAILED(m_device->CreateInputLayout(layout2D, _countof(layout2D), vs2D->GetBufferPointer(), vs2D->GetBufferSize(), m_layout2D.GetAddressOf())) ||
			FAILED(m_device->CreateInputLayout(layoutText, _countof(layoutText), vsText->GetBufferPointer(), vsText->GetBufferSize(), m_layoutText.GetAddressOf())) ||
			FAILED(m_device->CreateInputLayout(layoutCube, _countof(layoutCube), vsCube->GetBufferPointer(), vsCube->GetBufferSize(), m_layoutCube.GetAddressOf())))
		{
			return false;
		}

		D3D11_RASTERIZER_DESC rasterizerDesc = {};
		rasterizerDesc.FillMode = D3D11_FILL_SOLID;
		rasterizerDesc.CullMode = D3D11_CULL_NONE;
		rasterizerDesc.DepthClipEnable = TRUE;
		if (FAILED(m_device->CreateRasterizerState(&rasterizerDesc, m_rasterizer.GetAddressOf())))
		{
			return false;
		}

		D3D11_DEPTH_STENCIL_DESC depthEnabledDesc = {};
		depthEnabledDesc.DepthEnable = TRUE;
		depthEnabledDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		depthEnabledDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
		if (FAILED(m_device->CreateDepthStencilState(&depthEnabledDesc, m_depthEnabled.GetAddressOf())))
		{
			return false;
		}

		D3D11_DEPTH_STENCIL_DESC depthDisabledDesc = {};
		depthDisabledDesc.DepthEnable = FALSE;
		depthDisabledDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
		depthDisabledDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
		if (FAILED(m_device->CreateDepthStencilState(&depthDisabledDesc, m_depthDisabled.GetAddressOf())))
		{
			return false;
		}

		D3D11_BLEND_DESC blendDesc = {};
		blendDesc.RenderTarget[0].BlendEnable = TRUE;
		blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
		blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
		blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
		blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
		blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
		if (FAILED(m_device->CreateBlendState(&blendDesc, m_blendText.GetAddressOf())))
		{
			return false;
		}

		D3D11_SAMPLER_DESC samplerDesc = {};
		samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		if (FAILED(m_device->CreateSamplerState(&samplerDesc, m_sampler.GetAddressOf())))
		{
			return false;
		}

		D3D11_BUFFER_DESC cbDesc = {};
		cbDesc.Usage = D3D11_USAGE_DEFAULT;
		cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		cbDesc.ByteWidth = 16;
		if (FAILED(m_device->CreateBuffer(&cbDesc, nullptr, m_cbViewport.GetAddressOf())))
		{
			return false;
		}

		cbDesc.ByteWidth = sizeof(XMFLOAT4X4);
		if (FAILED(m_device->CreateBuffer(&cbDesc, nullptr, m_cbCube.GetAddressOf())))
		{
			return false;
		}

		return true;
	}

	// TANG05: 几何缓冲初始化：创建 2D/文字动态顶点缓冲，以及 3D 立方体的静态顶点缓冲和索引缓冲。
	bool CDxRenderer::CreateGeometryBuffers()
	{
		D3D11_BUFFER_DESC vbDesc = {};
		vbDesc.Usage = D3D11_USAGE_DYNAMIC;
		vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		vbDesc.ByteWidth = sizeof(Vertex2D) * kMax2DVertices;
		if (FAILED(m_device->CreateBuffer(&vbDesc, nullptr, m_vb2D.GetAddressOf())))
		{
			return false;
		}

		vbDesc.ByteWidth = sizeof(VertexText) * 6;
		if (FAILED(m_device->CreateBuffer(&vbDesc, nullptr, m_vbText.GetAddressOf())))
		{
			return false;
		}

		const float s = 0.85f;
		const Vertex3D cubeVertices[] = {
			// +Z
			{ -s, -s,  s, 0.65f, 0.48f, 0.98f, 1.0f },
			{  s, -s,  s, 0.65f, 0.48f, 0.98f, 1.0f },
			{  s,  s,  s, 0.65f, 0.48f, 0.98f, 1.0f },
			{ -s,  s,  s, 0.65f, 0.48f, 0.98f, 1.0f },
			// -Z
			{  s, -s, -s, 0.34f, 0.62f, 0.98f, 1.0f },
			{ -s, -s, -s, 0.34f, 0.62f, 0.98f, 1.0f },
			{ -s,  s, -s, 0.34f, 0.62f, 0.98f, 1.0f },
			{  s,  s, -s, 0.34f, 0.62f, 0.98f, 1.0f },
			// +X
			{  s, -s,  s, 0.98f, 0.56f, 0.30f, 1.0f },
			{  s, -s, -s, 0.98f, 0.56f, 0.30f, 1.0f },
			{  s,  s, -s, 0.98f, 0.56f, 0.30f, 1.0f },
			{  s,  s,  s, 0.98f, 0.56f, 0.30f, 1.0f },
			// -X
			{ -s, -s, -s, 0.45f, 0.45f, 0.95f, 1.0f },
			{ -s, -s,  s, 0.45f, 0.45f, 0.95f, 1.0f },
			{ -s,  s,  s, 0.45f, 0.45f, 0.95f, 1.0f },
			{ -s,  s, -s, 0.45f, 0.45f, 0.95f, 1.0f },
			// +Y
			{ -s,  s,  s, 0.32f, 0.86f, 0.88f, 1.0f },
			{  s,  s,  s, 0.32f, 0.86f, 0.88f, 1.0f },
			{  s,  s, -s, 0.32f, 0.86f, 0.88f, 1.0f },
			{ -s,  s, -s, 0.32f, 0.86f, 0.88f, 1.0f },
			// -Y
			{ -s, -s, -s, 0.95f, 0.42f, 0.68f, 1.0f },
			{  s, -s, -s, 0.95f, 0.42f, 0.68f, 1.0f },
			{  s, -s,  s, 0.95f, 0.42f, 0.68f, 1.0f },
			{ -s, -s,  s, 0.95f, 0.42f, 0.68f, 1.0f },
		};
		const WORD cubeIndices[] = {
			0, 1, 2, 0, 2, 3,
			4, 5, 6, 4, 6, 7,
			8, 9, 10, 8, 10, 11,
			12, 13, 14, 12, 14, 15,
			16, 17, 18, 16, 18, 19,
			20, 21, 22, 20, 22, 23,
		};

		D3D11_BUFFER_DESC cubeVbDesc = {};
		cubeVbDesc.Usage = D3D11_USAGE_DEFAULT;
		cubeVbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		cubeVbDesc.ByteWidth = sizeof(cubeVertices);
		D3D11_SUBRESOURCE_DATA cubeVbData = {};
		cubeVbData.pSysMem = cubeVertices;
		if (FAILED(m_device->CreateBuffer(&cubeVbDesc, &cubeVbData, m_vbCube.GetAddressOf())))
		{
			return false;
		}

		D3D11_BUFFER_DESC cubeIbDesc = {};
		cubeIbDesc.Usage = D3D11_USAGE_DEFAULT;
		cubeIbDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
		cubeIbDesc.ByteWidth = sizeof(cubeIndices);
		D3D11_SUBRESOURCE_DATA cubeIbData = {};
		cubeIbData.pSysMem = cubeIndices;
		if (FAILED(m_device->CreateBuffer(&cubeIbDesc, &cubeIbData, m_ibCube.GetAddressOf())))
		{
			return false;
		}

		return true;
	}

	// TANG06: 标题纹理初始化：创建固定尺寸的标题贴图纹理及其着色器资源视图。
	bool CDxRenderer::CreateTitleTexture()
	{
		D3D11_TEXTURE2D_DESC desc = {};
		desc.Width = kTitleTextureWidth;
		desc.Height = kTitleTextureHeight;
		desc.MipLevels = 1;
		desc.ArraySize = 1;
		desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.SampleDesc.Count = 1;
		desc.Usage = D3D11_USAGE_DEFAULT;
		desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

		if (FAILED(m_device->CreateTexture2D(&desc, nullptr, m_titleTexture.GetAddressOf())))
		{
			return false;
		}
		if (FAILED(m_device->CreateShaderResourceView(m_titleTexture.Get(), nullptr, m_titleSrv.GetAddressOf())))
		{
			return false;
		}
		m_titleDirty = true;
		return true;
	}

	// TANG01: D3D11 初始化入口：依次创建设备与交换链、渲染目标、着色器与管线状态、几何缓冲、标题纹理，任一步失败则整体释放并返回。
	bool CDxRenderer::Initialize(HWND hwnd, int width, int height)
	{
		if (!hwnd || width <= 0 || height <= 0)
		{
			return false;
		}

		m_width = width;
		m_height = height;

		if (!CreateDevice(hwnd, width, height) || !CreateRenderTargets() || !CreateResources() || !CreateGeometryBuffers() || !CreateTitleTexture())
		{
			Shutdown();
			return false;
		}

		m_startTick = ::GetTickCount64();
		m_titleDirty = true;
		return true;
	}

	// TANG09: 资源释放：清空并 Flush 设备上下文，然后 Reset 所有 D3D11 ComPtr 资源。
	void CDxRenderer::Shutdown()
	{
		if (m_context)
		{
			m_context->ClearState();
			m_context->Flush();
		}

		m_titleSrv.Reset();
		m_titleTexture.Reset();
		m_sampler.Reset();
		m_blendText.Reset();
		m_depthDisabled.Reset();
		m_depthEnabled.Reset();
		m_rasterizer.Reset();
		m_cbCube.Reset();
		m_cbViewport.Reset();
		m_ibCube.Reset();
		m_vbCube.Reset();
		m_vbText.Reset();
		m_vb2D.Reset();
		m_layoutCube.Reset();
		m_layoutText.Reset();
		m_layout2D.Reset();
		m_psCube.Reset();
		m_vsCube.Reset();
		m_psText.Reset();
		m_vsText.Reset();
		m_ps2D.Reset();
		m_vs2D.Reset();
		m_dsv.Reset();
		m_depthTexture.Reset();
		m_rtv.Reset();
		m_swapChain.Reset();
		m_context.Reset();
		m_device.Reset();

		m_vertices2D.clear();
		m_width = 0;
		m_height = 0;
	}

	// TANG07: 窗口尺寸变化处理：解除旧绑定并释放渲染目标，ResizeBuffers 重建后缓冲，再重新创建 RTV/DSV 和视口。
	void CDxRenderer::Resize(int width, int height)
	{
		if (!IsReady() || width <= 0 || height <= 0)
		{
			return;
		}
		if (width == m_width && height == m_height)
		{
			return;
		}

		m_width = width;
		m_height = height;

		m_context->OMSetRenderTargets(0, nullptr, nullptr);
		m_rtv.Reset();
		m_dsv.Reset();
		m_depthTexture.Reset();

		HRESULT hr = m_swapChain->ResizeBuffers(0, static_cast<UINT>(width), static_cast<UINT>(height), DXGI_FORMAT_UNKNOWN, 0);
		if (FAILED(hr))
		{
			return;
		}

		if (!CreateRenderTargets())
		{
			return;
		}

		ID3D11RenderTargetView* rtv = m_rtv.Get();
		m_context->OMSetRenderTargets(1, &rtv, m_dsv.Get());
		D3D11_VIEWPORT vp = { 0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), 0.0f, 1.0f };
		m_context->RSSetViewports(1, &vp);
	}

	void CDxRenderer::SetTitle(const std::wstring& title)
	{
		if (m_title != title)
		{
			m_title = title;
			m_titleDirty = true;
		}
	}

	void CDxRenderer::SetTitleMaxWidth(int maxWidth)
	{
		m_titleMaxWidth = maxWidth > 0 ? maxWidth : 0;
	}

	void CDxRenderer::UpdateTitleTexture()
	{
		if (!m_context || !m_titleTexture)
		{
			return;
		}

		const int texW = kTitleTextureWidth;
		const int texH = kTitleTextureHeight;

		BITMAPINFO bi = {};
		bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		bi.bmiHeader.biWidth = texW;
		bi.bmiHeader.biHeight = -texH;
		bi.bmiHeader.biPlanes = 1;
		bi.bmiHeader.biBitCount = 32;
		bi.bmiHeader.biCompression = BI_RGB;

		void* bits = nullptr;
		HDC hdc = ::CreateCompatibleDC(nullptr);
		HBITMAP hBitmap = ::CreateDIBSection(hdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
		if (!hBitmap || !bits)
		{
			if (hdc)
			{
				::DeleteDC(hdc);
			}
			return;
		}

		HGDIOBJ oldBitmap = ::SelectObject(hdc, hBitmap);
		std::memset(bits, 0, static_cast<size_t>(texW) * texH * 4);

		NONCLIENTMETRICSW metrics = {};
		metrics.cbSize = sizeof(metrics);
		HFONT hFont = nullptr;
		if (::SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0))
		{
			metrics.lfMessageFont.lfHeight = -16;
			metrics.lfMessageFont.lfWeight = FW_SEMIBOLD;
			metrics.lfMessageFont.lfQuality = ANTIALIASED_QUALITY;
			hFont = ::CreateFontIndirectW(&metrics.lfMessageFont);
		}
		if (!hFont)
		{
			hFont = ::CreateFontW(-16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
				DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
				ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
		}

		HGDIOBJ oldFont = ::SelectObject(hdc, hFont);
		::SetBkMode(hdc, TRANSPARENT);
		::SetTextColor(hdc, RGB(255, 255, 255));
		RECT textRect = { 0, 0, texW, texH };
		::DrawTextW(hdc, m_title.c_str(), static_cast<int>(m_title.size()), &textRect,
			DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
		::GdiFlush();

		::SelectObject(hdc, oldFont);
		if (hFont)
		{
			::DeleteObject(hFont);
		}
		::SelectObject(hdc, oldBitmap);

		m_context->UpdateSubresource(m_titleTexture.Get(), 0, nullptr, bits, static_cast<UINT>(texW * 4), 0);
		::DeleteObject(hBitmap);
		::DeleteDC(hdc);
		m_titleDirty = false;
	}

	void CDxRenderer::AddRect(float x, float y, float w, float h, const XMFLOAT4& color)
	{
		if (w <= 0.0f || h <= 0.0f)
		{
			return;
		}
		m_vertices2D.push_back({ x,     y,     color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ x + w, y,     color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ x + w, y + h, color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ x,     y,     color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ x + w, y + h, color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ x,     y + h, color.x, color.y, color.z, color.w });
	}

	void CDxRenderer::AddGradientRect(float x, float y, float w, float h, const XMFLOAT4& topColor, const XMFLOAT4& bottomColor)
	{
		if (w <= 0.0f || h <= 0.0f)
		{
			return;
		}
		m_vertices2D.push_back({ x,     y,     topColor.x, topColor.y, topColor.z, topColor.w });
		m_vertices2D.push_back({ x + w, y,     topColor.x, topColor.y, topColor.z, topColor.w });
		m_vertices2D.push_back({ x + w, y + h, bottomColor.x, bottomColor.y, bottomColor.z, bottomColor.w });
		m_vertices2D.push_back({ x,     y,     topColor.x, topColor.y, topColor.z, topColor.w });
		m_vertices2D.push_back({ x + w, y + h, bottomColor.x, bottomColor.y, bottomColor.z, bottomColor.w });
		m_vertices2D.push_back({ x,     y + h, bottomColor.x, bottomColor.y, bottomColor.z, bottomColor.w });
	}

	void CDxRenderer::AddLine(float x1, float y1, float x2, float y2, float thickness, const XMFLOAT4& color)
	{
		const float dx = x2 - x1;
		const float dy = y2 - y1;
		const float length = std::sqrt(dx * dx + dy * dy);
		if (length < 0.001f)
		{
			return;
		}

		const float half = thickness * 0.5f;
		const float nx = -dy / length * half;
		const float ny = dx / length * half;

		const float ax = x1 + nx;
		const float ay = y1 + ny;
		const float bx = x1 - nx;
		const float by = y1 - ny;
		const float cx = x2 - nx;
		const float cy = y2 - ny;
		const float dx2 = x2 + nx;
		const float dy2 = y2 + ny;

		m_vertices2D.push_back({ ax, ay, color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ bx, by, color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ cx, cy, color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ ax, ay, color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ cx, cy, color.x, color.y, color.z, color.w });
		m_vertices2D.push_back({ dx2, dy2, color.x, color.y, color.z, color.w });
	}

	void CDxRenderer::BuildUiGeometry(DxTitleButton hoverButton, DxTitleButton pressedButton, bool maximized)
	{
		m_vertices2D.clear();
		if (m_width <= 0 || m_height <= 0)
		{
			return;
		}

		const float w = static_cast<float>(m_width);
		const float h = static_cast<float>(m_height);
		const float titleH = static_cast<float>(DxLayout::TitleBarHeight);

		const XMFLOAT4 border = MakeColor(0.20f, 0.22f, 0.29f);
		const XMFLOAT4 titleTop = MakeColor(0.17f, 0.19f, 0.26f);
		const XMFLOAT4 titleBottom = MakeColor(0.11f, 0.12f, 0.17f);
		const XMFLOAT4 separator = MakeColor(0.28f, 0.31f, 0.42f);
		const XMFLOAT4 iconColor = MakeColor(0.90f, 0.92f, 0.98f);
		const XMFLOAT4 hoverNormal = MakeColor(0.23f, 0.25f, 0.33f);
		const XMFLOAT4 pressNormal = MakeColor(0.15f, 0.17f, 0.23f);
		const XMFLOAT4 hoverClose = MakeColor(0.78f, 0.18f, 0.12f);
		const XMFLOAT4 pressClose = MakeColor(0.56f, 0.11f, 0.08f);

		// 外边框与标题栏渐变
		AddRect(0.0f, 0.0f, w, 1.0f, border);
		AddRect(0.0f, h - 1.0f, w, 1.0f, border);
		AddRect(0.0f, 0.0f, 1.0f, h, border);
		AddRect(w - 1.0f, 0.0f, 1.0f, h, border);
		AddGradientRect(0.0f, 0.0f, w, titleH, titleTop, titleBottom);
		AddRect(0.0f, titleH - 1.0f, w, 1.0f, separator);

		const float bw = static_cast<float>(DxLayout::ButtonWidth);
		const float centerY = titleH * 0.5f;

		struct ButtonInfo
		{
			DxTitleButton	button;
			float			left;
		};
		const ButtonInfo buttons[3] = {
			{ DxTitleButton::Close, w - bw },
			{ DxTitleButton::Maximize, w - bw * 2.0f },
			{ DxTitleButton::Minimize, w - bw * 3.0f },
		};

		for (int i = 0; i < 3; ++i)
		{
			const DxTitleButton button = buttons[i].button;
			const float left = buttons[i].left;
			const bool hovered = (hoverButton == button);
			const bool pressed = (pressedButton == button);
			if (hovered || pressed)
			{
				const bool isClose = (button == DxTitleButton::Close);
				const XMFLOAT4 fill = pressed ? (isClose ? pressClose : pressNormal) : (isClose ? hoverClose : hoverNormal);
				AddRect(left, 0.0f, bw, titleH, fill);
			}

			const float cx = left + bw * 0.5f;
			const float cy = centerY;

			switch (button)
			{
			case DxTitleButton::Minimize:
				AddLine(cx - 5.0f, cy, cx + 5.0f, cy, 1.5f, iconColor);
				break;

			case DxTitleButton::Maximize:
				if (maximized)
				{
					// 还原图标：两个错开的小方框
					AddLine(cx - 3.0f, cy - 5.0f, cx + 4.0f, cy - 5.0f, 1.3f, iconColor);
					AddLine(cx + 4.0f, cy - 5.0f, cx + 4.0f, cy + 2.0f, 1.3f, iconColor);
					AddLine(cx - 5.0f, cy - 3.0f, cx - 5.0f, cy + 4.0f, 1.3f, iconColor);
					AddLine(cx - 5.0f, cy + 4.0f, cx + 2.0f, cy + 4.0f, 1.3f, iconColor);
					AddLine(cx - 5.0f, cy - 3.0f, cx + 2.0f, cy - 3.0f, 1.3f, iconColor);
					AddLine(cx + 2.0f, cy - 3.0f, cx + 2.0f, cy + 4.0f, 1.3f, iconColor);
					AddLine(cx - 3.0f, cy - 5.0f, cx - 3.0f, cy + 2.0f, 1.3f, iconColor);
				}
				else
				{
					const float half = 5.0f;
					AddLine(cx - half, cy - half, cx + half, cy - half, 1.3f, iconColor);
					AddLine(cx + half, cy - half, cx + half, cy + half, 1.3f, iconColor);
					AddLine(cx + half, cy + half, cx - half, cy + half, 1.3f, iconColor);
					AddLine(cx - half, cy + half, cx - half, cy - half, 1.3f, iconColor);
				}
				break;

			case DxTitleButton::Close:
				AddLine(cx - 5.0f, cy - 5.0f, cx + 5.0f, cy + 5.0f, 1.5f, iconColor);
				AddLine(cx + 5.0f, cy - 5.0f, cx - 5.0f, cy + 5.0f, 1.5f, iconColor);
				break;

			default:
				break;
			}
		}
	}

	void CDxRenderer::Draw2DVertices()
	{
		if (m_vertices2D.empty())
		{
			return;
		}

		UINT count = static_cast<UINT>(m_vertices2D.size());
		if (count > static_cast<UINT>(kMax2DVertices))
		{
			count = static_cast<UINT>(kMax2DVertices);
		}

		D3D11_MAPPED_SUBRESOURCE mapped = {};
		if (SUCCEEDED(m_context->Map(m_vb2D.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
		{
			std::memcpy(mapped.pData, m_vertices2D.data(), count * sizeof(Vertex2D));
			m_context->Unmap(m_vb2D.Get(), 0);
		}
		else
		{
			return;
		}

		ID3D11Buffer* vb = m_vb2D.Get();
		UINT stride = sizeof(Vertex2D);
		UINT offset = 0;
		m_context->IASetInputLayout(m_layout2D.Get());
		m_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		m_context->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
		m_context->VSSetShader(m_vs2D.Get(), nullptr, 0);
		m_context->PSSetShader(m_ps2D.Get(), nullptr, 0);
		m_context->Draw(count, 0);
	}

	void CDxRenderer::Render2D(DxTitleButton hoverButton, DxTitleButton pressedButton, bool maximized)
	{
		BuildUiGeometry(hoverButton, pressedButton, maximized);

		const float viewportData[4] = { static_cast<float>(m_width), static_cast<float>(m_height), 0.0f, 0.0f };
		m_context->UpdateSubresource(m_cbViewport.Get(), 0, nullptr, viewportData, 0, 0);
		ID3D11Buffer* cb = m_cbViewport.Get();
		m_context->VSSetConstantBuffers(0, 1, &cb);
		m_context->OMSetDepthStencilState(m_depthDisabled.Get(), 0);
		m_context->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF);
		Draw2DVertices();

		if (m_titleDirty)
		{
			UpdateTitleTexture();
		}
		if (m_titleSrv && !m_title.empty() && m_titleMaxWidth > 1)
		{
			const float texW = static_cast<float>(kTitleTextureWidth);
			const float texH = static_cast<float>(kTitleTextureHeight);
			const float maxW = (std::min)(static_cast<float>(m_titleMaxWidth), texW);
			const float x = static_cast<float>(DxLayout::TitleLeft);
			const float y = (static_cast<float>(DxLayout::TitleBarHeight) - texH) * 0.5f;
			const float uMax = maxW / texW;
			const XMFLOAT4 textColor = MakeColor(0.92f, 0.94f, 0.98f);

			VertexText quad[6] = {
				{ x,        y,        0.0f, 0.0f, textColor.x, textColor.y, textColor.z, textColor.w },
				{ x + maxW, y,        uMax, 0.0f, textColor.x, textColor.y, textColor.z, textColor.w },
				{ x + maxW, y + texH, uMax, 1.0f, textColor.x, textColor.y, textColor.z, textColor.w },
				{ x,        y,        0.0f, 0.0f, textColor.x, textColor.y, textColor.z, textColor.w },
				{ x + maxW, y + texH, uMax, 1.0f, textColor.x, textColor.y, textColor.z, textColor.w },
				{ x,        y + texH, 0.0f, 1.0f, textColor.x, textColor.y, textColor.z, textColor.w },
			};

			D3D11_MAPPED_SUBRESOURCE mapped = {};
			if (SUCCEEDED(m_context->Map(m_vbText.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
			{
				std::memcpy(mapped.pData, quad, sizeof(quad));
				m_context->Unmap(m_vbText.Get(), 0);

				ID3D11Buffer* vb = m_vbText.Get();
				UINT stride = sizeof(VertexText);
				UINT offset = 0;
				m_context->IASetInputLayout(m_layoutText.Get());
				m_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
				m_context->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
				m_context->VSSetShader(m_vsText.Get(), nullptr, 0);
				m_context->PSSetShader(m_psText.Get(), nullptr, 0);

				ID3D11ShaderResourceView* srv = m_titleSrv.Get();
				m_context->PSSetShaderResources(0, 1, &srv);
				ID3D11SamplerState* sampler = m_sampler.Get();
				m_context->PSSetSamplers(0, 1, &sampler);
				m_context->OMSetBlendState(m_blendText.Get(), nullptr, 0xFFFFFFFF);
				m_context->Draw(6, 0);

				ID3D11ShaderResourceView* nullSrv = nullptr;
				m_context->PSSetShaderResources(0, 1, &nullSrv);
			}
		}
	}

	void CDxRenderer::RenderLogo()
	{
		if (!m_vbCube || !m_ibCube || !m_cbCube || !m_dsv)
		{
			return;
		}

		m_context->ClearDepthStencilView(m_dsv.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);
		D3D11_VIEWPORT vp = {
			static_cast<float>(DxLayout::LogoLeft),
			static_cast<float>(DxLayout::LogoTop),
			static_cast<float>(DxLayout::LogoSize),
			static_cast<float>(DxLayout::LogoSize),
			0.0f, 1.0f
		};
		m_context->RSSetViewports(1, &vp);
		m_context->OMSetDepthStencilState(m_depthEnabled.Get(), 0);
		m_context->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF);

		const float t = static_cast<float>(::GetTickCount64() - m_startTick) / 1000.0f;
		const XMMATRIX world = XMMatrixRotationX(t * 0.8f) * XMMatrixRotationY(t * 1.25f);
		const XMMATRIX view = XMMatrixLookAtLH(XMVectorSet(0.0f, 0.0f, -3.0f, 0.0f), XMVectorZero(), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		const XMMATRIX proj = XMMatrixPerspectiveFovLH(XMConvertToRadians(42.0f), 1.0f, 0.1f, 10.0f);
		const XMMATRIX mvp = world * view * proj;

		XMFLOAT4X4 matrix = {};
		XMStoreFloat4x4(&matrix, mvp);
		m_context->UpdateSubresource(m_cbCube.Get(), 0, nullptr, &matrix, 0, 0);

		ID3D11Buffer* cb = m_cbCube.Get();
		m_context->VSSetConstantBuffers(0, 1, &cb);
		ID3D11Buffer* vb = m_vbCube.Get();
		UINT stride = sizeof(Vertex3D);
		UINT offset = 0;
		m_context->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
		m_context->IASetIndexBuffer(m_ibCube.Get(), DXGI_FORMAT_R16_UINT, 0);
		m_context->IASetInputLayout(m_layoutCube.Get());
		m_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		m_context->VSSetShader(m_vsCube.Get(), nullptr, 0);
		m_context->PSSetShader(m_psCube.Get(), nullptr, 0);
		m_context->DrawIndexed(36, 0, 0);
	}

	// TANG08: 渲染阶段：清空颜色与深度、绑定渲染目标/视口/光栅化状态，按需更新标题纹理、构建 2D UI 几何并依次绘制 2D UI、标题文字与 3D Logo，最后 Present。
	void CDxRenderer::Render(DxTitleButton hoverButton, DxTitleButton pressedButton, bool maximized)
	{
		if (!IsReady() || m_width <= 0 || m_height <= 0 || !m_rtv || !m_dsv)
		{
			return;
		}

		const float clearColor[4] = { 0.07f, 0.08f, 0.11f, 1.0f };
		m_context->ClearRenderTargetView(m_rtv.Get(), clearColor);
		m_context->ClearDepthStencilView(m_dsv.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);

		ID3D11RenderTargetView* rtv = m_rtv.Get();
		m_context->OMSetRenderTargets(1, &rtv, m_dsv.Get());
		D3D11_VIEWPORT vp = { 0.0f, 0.0f, static_cast<float>(m_width), static_cast<float>(m_height), 0.0f, 1.0f };
		m_context->RSSetViewports(1, &vp);
		m_context->RSSetState(m_rasterizer.Get());

		Render2D(hoverButton, pressedButton, maximized);
		RenderLogo();

		m_swapChain->Present(1, 0);
	}
}
