/*@file
*************************************************************************
模块:  CodeEditTest
文件:  DxRenderer.h
功能:  D3D11 主窗口渲染器（标题栏 2D 绘制、标题文字贴图、3D 旋转 Logo）
作者:  tangweichao, 2026.12.15
************************************************************************/

#pragma once

#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <string>
#include <vector>

namespace nsCodeEditTest
{
	// 主窗口 D3D11 布局常量（逻辑像素）
	namespace DxLayout
	{
		constexpr int TitleBarHeight = 46;
		constexpr int ButtonWidth = 46;
		constexpr int LogoLeft = 8;
		constexpr int LogoTop = 6;
		constexpr int LogoSize = 34;
		constexpr int TitleLeft = 54;
		constexpr float ResizeBorder = 6.0f;
	}

	// 标题栏按钮
	enum class DxTitleButton
	{
		None = 0,
		Minimize,
		Maximize,
		Close,
	};

	/*@class
	*******************************************************************
	类名:  CDxRenderer
	功能:  封装 D3D11 设备、交换链、2D/3D 着色器及标题栏绘制
	备注:  仅负责渲染，不处理窗口消息
	作者:  tangweichao, 2026.12.15
	******************************************************************/
	class CDxRenderer
	{
	public:
		CDxRenderer();
		~CDxRenderer();

	public:
		// 初始化 D3D11 设备与交换链，失败返回 false
		bool Initialize(HWND hwnd, int width, int height);

		// 释放全部 D3D11 资源
		void Shutdown();

		// 窗口大小变化时重建渲染目标
		void Resize(int width, int height);

		// 设置窗口标题文本
		void SetTitle(const std::wstring& title);

		// 设置标题文本允许显示的最大像素宽度
		void SetTitleMaxWidth(int maxWidth);

		// 渲染一帧并 Present
		void Render(DxTitleButton hoverButton, DxTitleButton pressedButton, bool maximized);

		// D3D11 是否已初始化成功
		bool IsReady() const { return m_device.Get() != nullptr && m_swapChain.Get() != nullptr; }

	private:
		struct Vertex2D
		{
			float x, y;
			float r, g, b, a;
		};

		struct VertexText
		{
			float x, y;
			float u, v;
			float r, g, b, a;
		};

		struct Vertex3D
		{
			float x, y, z;
			float r, g, b, a;
		};

	private:
		// 创建 D3D11 设备、交换链
		bool CreateDevice(HWND hwnd, int width, int height);

		// 创建渲染目标视图与深度模板视图
		bool CreateRenderTargets();

		// 编译着色器并创建输入布局、状态对象、常量缓冲
		bool CreateResources();

		// 创建立方体顶点缓冲与索引缓冲
		bool CreateGeometryBuffers();

		// 创建标题文字贴图
		bool CreateTitleTexture();

		// 用 GDI 把标题文本画到 DIB 并更新贴图
		void UpdateTitleTexture();

		// 追加一个 2D 实心矩形
		void AddRect(float x, float y, float w, float h, const DirectX::XMFLOAT4& color);

		// 追加一个带上下渐变色的 2D 矩形
		void AddGradientRect(float x, float y, float w, float h, const DirectX::XMFLOAT4& topColor, const DirectX::XMFLOAT4& bottomColor);

		// 追加一条指定粗细的线段
		void AddLine(float x1, float y1, float x2, float y2, float thickness, const DirectX::XMFLOAT4& color);

		// 构造标题栏、按钮、边框等 2D 几何
		void BuildUiGeometry(DxTitleButton hoverButton, DxTitleButton pressedButton, bool maximized);

		// 绘制 2D 几何与标题文本
		void Render2D(DxTitleButton hoverButton, DxTitleButton pressedButton, bool maximized);

		// 绘制标题栏左侧 3D 旋转立方体
		void RenderLogo();

		// 把当前 2D 顶点上传到动态缓冲并绘制
		void Draw2DVertices();

	private:
		Microsoft::WRL::ComPtr<ID3D11Device>				m_device;
		Microsoft::WRL::ComPtr<ID3D11DeviceContext>		m_context;
		Microsoft::WRL::ComPtr<IDXGISwapChain>			m_swapChain;
		Microsoft::WRL::ComPtr<ID3D11RenderTargetView>	m_rtv;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilView>	m_dsv;
		Microsoft::WRL::ComPtr<ID3D11Texture2D>			m_depthTexture;

		Microsoft::WRL::ComPtr<ID3D11VertexShader>		m_vs2D;
		Microsoft::WRL::ComPtr<ID3D11PixelShader>		m_ps2D;
		Microsoft::WRL::ComPtr<ID3D11VertexShader>		m_vsText;
		Microsoft::WRL::ComPtr<ID3D11PixelShader>		m_psText;
		Microsoft::WRL::ComPtr<ID3D11VertexShader>		m_vsCube;
		Microsoft::WRL::ComPtr<ID3D11PixelShader>		m_psCube;
		Microsoft::WRL::ComPtr<ID3D11InputLayout>		m_layout2D;
		Microsoft::WRL::ComPtr<ID3D11InputLayout>		m_layoutText;
		Microsoft::WRL::ComPtr<ID3D11InputLayout>		m_layoutCube;

		Microsoft::WRL::ComPtr<ID3D11Buffer>			m_vb2D;
		Microsoft::WRL::ComPtr<ID3D11Buffer>			m_vbText;
		Microsoft::WRL::ComPtr<ID3D11Buffer>			m_vbCube;
		Microsoft::WRL::ComPtr<ID3D11Buffer>			m_ibCube;
		Microsoft::WRL::ComPtr<ID3D11Buffer>			m_cbViewport;
		Microsoft::WRL::ComPtr<ID3D11Buffer>			m_cbCube;

		Microsoft::WRL::ComPtr<ID3D11RasterizerState>	m_rasterizer;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilState>	m_depthEnabled;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilState>	m_depthDisabled;
		Microsoft::WRL::ComPtr<ID3D11BlendState>		m_blendText;
		Microsoft::WRL::ComPtr<ID3D11SamplerState>		m_sampler;
		Microsoft::WRL::ComPtr<ID3D11Texture2D>			m_titleTexture;
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_titleSrv;

		std::vector<Vertex2D>		m_vertices2D;
		std::wstring				m_title;
		bool						m_titleDirty = true;
		int							m_titleMaxWidth = 512;
		int							m_width = 0;
		int							m_height = 0;
		ULONGLONG					m_startTick = 0;
	};
}
