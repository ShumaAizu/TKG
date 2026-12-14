//=============================================================================
//
//	ウインドウクラス [window.cpp]
//	Author : SHUMA AIZU
//
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "core/window.h"
#include "core/input.h"
#include "core/manager.h"

#ifdef new
#undef new
#endif // new

//*****************************************************************************
// ImGui関連インクルードヘッダー
//*****************************************************************************
#include "imgui.h"					// 本体
#include "imgui_impl_win32.h"		// Windows32

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

//*****************************************************************************
// 定数定義
//*****************************************************************************
namespace
{
	const char* CLASS_NAME = "WindowClass";		// ウインドウクラスの名前
}

//=============================================================================
// コンストラクタ
//=============================================================================
CWindow::CWindow()
{
	m_hInstance = nullptr;
	m_hWnd = nullptr;
	m_windowRect = {};
	m_isFullScreen = false;
	m_nExitCode = 0;
}

//=============================================================================
// デストラクタ
//=============================================================================
CWindow::~CWindow()
{

}

//=============================================================================
// 初期化 (ウインドウクラスの登録とウインドウの生成)
//=============================================================================
HRESULT CWindow::Init(HINSTANCE hInstance, const char* pTitle, const int nWidth, const int nHeight)
{
	m_hInstance = hInstance;

	WNDCLASSEX wcex =									// ウインドウクラスの構造体
	{
		sizeof(WNDCLASSEX),								// WNDCLASSEXのメモリサイズ
		CS_CLASSDC,										// ウインドウのスタイル
		WindowProc,										// ウインドウプロシージャ
		0,												// 0にする(通常は使用しない)
		0,												// 0にする(通常は使用しない)
		hInstance,										// インスタンスハンドル
		LoadIcon(NULL, IDI_APPLICATION),				// タスクバーのアイコン
		LoadCursor(NULL, IDC_ARROW),					// マウスカーソル
		(HBRUSH)(COLOR_WINDOW + 1),						// クライアント領域の背景色
		NULL,											// メニューバー
		CLASS_NAME,										// ウインドウクラスの名前
		LoadIcon(NULL, IDI_APPLICATION)					// ファイルのアイコン
	};

	// ウインドウクラスの登録
	if (RegisterClassEx(&wcex) == 0)
	{
		return E_FAIL;
	}

	// クライアント領域を指定のサイズに調整
	RECT rect = { 0, 0, nWidth, nHeight };
	AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

	// ウインドウを生成 (最後の引数で this を渡し、WindowProc から取り出せるようにする)
	m_hWnd = CreateWindowEx(0,							// 拡張ウインドウスタイル
							CLASS_NAME,					// ウインドウクラスの名前
							pTitle,						// ウインドウの名前
							WS_OVERLAPPEDWINDOW,		// ウインドウスタイル
							CW_USEDEFAULT,				// ウインドウの左上X座標
							CW_USEDEFAULT,				// ウインドウの左上Y座標
							(rect.right - rect.left),	// ウインドウの幅
							(rect.bottom - rect.top),	// ウインドウの高さ
							NULL,						// 親ウインドウのハンドル
							NULL,						// メニューハンドルまたは子ウインドウID
							hInstance,					// インスタンスハンドル
							this);						// ウインドウ作成データ

	if (m_hWnd == nullptr)
	{
		return E_FAIL;
	}

	return S_OK;
}

//=============================================================================
// 終了 (ウインドウクラスの登録を解除)
//=============================================================================
void CWindow::Uninit(void)
{
	UnregisterClass(CLASS_NAME, m_hInstance);
}

//=============================================================================
// 表示
//=============================================================================
void CWindow::Show(const int nCmdShow)
{
	ShowWindow(m_hWnd, nCmdShow);		// ウインドウの表示状態を設定
	UpdateWindow(m_hWnd);				// クライアント領域を更新
}

//=============================================================================
// メッセージ処理
//=============================================================================
bool CWindow::ProcessMessages(void)
{
	MSG msg;

	while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) != 0)
	{
		if (msg.message == WM_QUIT)
		{// WM_QUITメッセージを受け取ったら終了
			m_nExitCode = (int)msg.wParam;
			return false;
		}

		TranslateMessage(&msg);			// 仮想メッセージを文字メッセージへ変換
		DispatchMessage(&msg);			// ウインドウプロシージャへメッセージを送出
	}

	return true;
}

//=============================================================================
// フルスクリーン切り替え
//=============================================================================
void CWindow::ToggleFullscreen(void)
{
	// 現在のウインドウスタイルを取得
	DWORD dwStyle = GetWindowLong(m_hWnd, GWL_STYLE);

	if (m_isFullScreen == true)
	{
		// ウインドウモードに切り替え
		SetWindowLong(m_hWnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPos(m_hWnd, HWND_TOP, m_windowRect.left, m_windowRect.top,
			m_windowRect.right - m_windowRect.left, m_windowRect.bottom - m_windowRect.top,
			SWP_FRAMECHANGED | SWP_NOACTIVATE);
		ShowWindow(m_hWnd, SW_NORMAL);
	}
	else
	{
		// フルスクリーンモードに切り替え
		GetWindowRect(m_hWnd, &m_windowRect);
		SetWindowLong(m_hWnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
		SetWindowPos(m_hWnd, HWND_TOP, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN),
			SWP_FRAMECHANGED | SWP_NOACTIVATE);
		ShowWindow(m_hWnd, SW_MAXIMIZE);
	}

	m_isFullScreen = !m_isFullScreen;
}

//=============================================================================
// 終了確認
//=============================================================================
void CWindow::ConfirmClose(void)
{
	int nID = MessageBox(m_hWnd, "終了しますか？", "終了メッセージ", MB_YESNO);
	if (nID == IDYES)
	{
		// ウインドウを破棄する
		DestroyWindow(m_hWnd);
	}
}

//=============================================================================
// ウインドウプロシージャ (Windows から呼ばれる入口)
//=============================================================================
LRESULT CALLBACK CWindow::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	// ImGuiのメッセージ処理
	if (ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam))
	{
		return true;
	}

	if (uMsg == WM_NCCREATE)
	{// 生成時に渡した this をウインドウに覚えさせる
		CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
		SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pCreate->lpCreateParams));
	}

	CWindow* pWindow = reinterpret_cast<CWindow*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
	if (pWindow == nullptr)
	{
		return DefWindowProc(hWnd, uMsg, wParam, lParam);
	}

	if (pWindow->m_hWnd == nullptr)
	{// CreateWindowEx から戻る前に届いたメッセージ用
		pWindow->m_hWnd = hWnd;
	}

	return pWindow->HandleMessage(uMsg, wParam, lParam);
}

//=============================================================================
// メッセージごとの処理
//=============================================================================
LRESULT CWindow::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	// 入力デバイス取得 (マネージャーの初期化前は nullptr)
	CInputMouse* pInputMouse = CManager::GetInstance()->GetInputMouse();

	switch (uMsg)
	{
	case WM_DESTROY:
		// WM_QUITメッセージを送る
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:				// キー押下のメッセージ
		switch (wParam)
		{
		case VK_ESCAPE:				// [ESC]が押された
			ConfirmClose();
			break;

		case VK_F11:				// [F11]でフルスクリーン
			ToggleFullscreen();
			break;
		}
		break;

	case WM_CLOSE:					// 閉じるボタン押下のメッセージ
		ConfirmClose();
		return 0;					// 0を返さないと終了してしまう

	default:
		break;
	}

	if (pInputMouse != nullptr)
	{
		switch (uMsg)
		{
		case WM_MOUSEMOVE:			// マウス移動
			pInputMouse->UpdateCuurentMousePos(lParam);
			pInputMouse->TransisionMousePos(m_hWnd);
			break;

		case WM_LBUTTONDOWN:		// 左クリック
			SetCapture(m_hWnd);
			pInputMouse->AddMouseButtonFlags(BITMASK(CInputMouse::KEY_LEFT));
			break;

		case WM_LBUTTONUP:			// 左クリック解除
			ReleaseCapture();
			pInputMouse->SubMouseButtonFlags(BITMASK(CInputMouse::KEY_LEFT));
			break;

		case WM_RBUTTONDOWN:		// 右クリック
			SetCapture(m_hWnd);
			pInputMouse->AddMouseButtonFlags(BITMASK(CInputMouse::KEY_RIGHT));
			break;

		case WM_RBUTTONUP:			// 右クリック解除
			ReleaseCapture();
			pInputMouse->SubMouseButtonFlags(BITMASK(CInputMouse::KEY_RIGHT));
			break;

		case WM_MBUTTONDOWN:		// 中央クリック
			SetCapture(m_hWnd);
			pInputMouse->AddMouseButtonFlags(BITMASK(CInputMouse::KEY_WHEEL));
			break;

		case WM_MBUTTONUP:			// 中央クリック解除
			ReleaseCapture();
			pInputMouse->SubMouseButtonFlags(BITMASK(CInputMouse::KEY_WHEEL));
			break;

		case WM_MOUSEWHEEL:			// マウスホイール回転
			pInputMouse->UpdateMouseWheel(wParam);
			break;

		default:
			break;
		}
	}

	return DefWindowProc(m_hWnd, uMsg, wParam, lParam);
}
