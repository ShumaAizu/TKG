//=============================================================================
//
//	ウインドウクラス [window.h]
//	Author : SHUMA AIZU
//
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _WINDOW_H_
#define _WINDOW_H_

//*****************************************************************************
// ウインドウクラス
// ウインドウの生成・メッセージ処理・フルスクリーン切り替えを受け持つ
//*****************************************************************************
class CWindow
{
public:
	CWindow();
	~CWindow();

	HRESULT Init(HINSTANCE hInstance, const char* pTitle, const int nWidth, const int nHeight);
	void Uninit(void);
	void Show(const int nCmdShow);

	bool ProcessMessages(void);		// たまっているメッセージを処理する。終了要求が来たら false
	void ToggleFullscreen(void);

	HWND GetHandle(void) const { return m_hWnd; }
	HINSTANCE GetInstance(void) const { return m_hInstance; }
	int GetExitCode(void) const { return m_nExitCode; }

private:
	static LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
	void ConfirmClose(void);

	HINSTANCE m_hInstance;			// インスタンスハンドル
	HWND m_hWnd;					// ウインドウハンドル
	RECT m_windowRect;				// フルスクリーン前のウインドウの位置と大きさ
	bool m_isFullScreen;			// フルスクリーンかどうか
	int m_nExitCode;				// 終了コード
};

#endif	// !_WINDOW_H_
