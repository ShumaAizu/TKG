//=============================================================================
//
//	紅白玉入れ [main.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "core/main.h"
#include "core/manager.h"
#include "core/debugproc.h"
#include "core/window.h"
#include "core/frame_timer.h"

//*****************************************************************************
// 定数定義
//*****************************************************************************
namespace
{
	const char* WINDOW_NAME = "紅白玉入れ";		// ウインドウの名前
	constexpr int TARGET_FPS = 60;				// 目標のフレームレート
}
//=============================================================================
// メイン関数
//=============================================================================
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hInstancePrev, LPSTR lpCmdLine, int nCmdShow)
{
#ifdef _DEBUG
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF | _CRTDBG_CHECK_ALWAYS_DF);			// メモリリーク検知用のフラグ
#endif // _DEBUG

	// PhysXのDLLをexeと同じ場所の「data\bin」フォルダから読み込めるようにする
	// (PhysXのDLLは遅延読み込みなので、PhysXを初めて使うまでに設定すればよい)
	{
		char szDllDir[MAX_PATH] = {};
		if (GetModuleFileNameA(NULL, szDllDir, MAX_PATH) > 0)
		{
			char* pSep = strrchr(szDllDir, '\\');
			if (pSep != NULL)
			{
				strcpy_s(pSep + 1, MAX_PATH - (pSep + 1 - szDllDir), "data\\bin");
				SetDllDirectoryA(szDllDir);			// data\binが無い場合はexeと同じ場所のDLLが使われる
			}
		}
	}

	// ウインドウの生成
	CWindow window;
	if (FAILED(window.Init(hInstance, WINDOW_NAME, SCREEN_WIDTH, SCREEN_HEIGHT)))
	{// 失敗した場合
		return -1;
	}

	// マネージャへのポインタ
	CManager* pManager = CManager::GetInstance();

	// 初期化処理
	if (FAILED(pManager->Init(hInstance, window.GetHandle(), TRUE)))
	{// 初期化処理が失敗した場合
		pManager->Uninit();
		window.Uninit();
		return -1;
	}

	// timeGetTime の分解能を1msにする (タイマーや乱数の種で使っている)
	timeBeginPeriod(1);

	// フレームタイマーの初期化
	CFrameTimer frameTimer;
	frameTimer.Init(TARGET_FPS);

	// ウインドウを表示
	window.Show(nCmdShow);

	// メインループ
	while (window.ProcessMessages())
	{
		float fDeltaTime = 0.0f;

		if (frameTimer.Tick(&fDeltaTime))
		{// 次のフレームの時間になった
			// 更新処理
			pManager->Update(fDeltaTime);

			// 描画処理
			pManager->Draw();
			CDebugProc::Print("FPS : %d\n", frameTimer.GetFps());
		}
	}

	// 終了処理
	pManager->Uninit();
	timeEndPeriod(1);
	window.Uninit();

	return window.GetExitCode();
}
//==================================================================================
//	角度の正規化
//==================================================================================
float AngleNormalize(float fAngle)
{
	if (fAngle < -D3DX_PI)
	{
		fAngle += D3DX_PI * 2;
	}
	else if (fAngle > D3DX_PI)
	{
		fAngle -= D3DX_PI * 2;
	}

	return fAngle;
}

//==================================================================================
//	度数法から弧度法への変換
//==================================================================================
float DegreeToRadian(float fDegree)
{
	return fDegree * D3DX_PI / 180;
}

//==================================================================================
//	弧度法から度数法への変換
//==================================================================================
int RadianToDegree(float fRadian)
{
	return fRadian * 180 / D3DX_PI;
}

//==================================================================================
// 数値の最小値と最大値の間を循環させる
//==================================================================================
float NumCirculation(float fNum, float fMin, float fMax)
{
	if (fNum < fMin)
	{// 数値が最小値より小さい
		return fMax + (fNum - fMin);
	}

	if (fNum > fMax)
	{// 数値が最大値より大きい
		return fMin + (fNum - fMax);
	}

	// どちらでもなければそのままを返す
	return fNum;
}