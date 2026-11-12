//=============================================================================
//
//	タイトル画面クラス [title.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "title.h"
#include "input.h"
#include "ui.h"
#include "sound.h"
#include "debugproc.h"

#include "object3D.h"
#include "objectX.h"
#include "fade.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************

//=============================================================================
// コンストラクタ (オーバーロード)
//=============================================================================
CTitle::CTitle(int nPriority) : CScene(MODE::MODE_TITLE, nPriority)
{
	// メンバ変数クリア
	m_pButtonUI = nullptr;
	m_isPressNutton = false;
	m_fSin = 0.0f;
}

//=============================================================================
// デストラクタ
//=============================================================================
CTitle::~CTitle()
{

}

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT CTitle::Init(void)
{
	// サウンドのインスタンス取得
	CManager* pManager = CManager::GetInstance();
	CSound* pSound = pManager->GetSound();

	CUI::Create(D3DXVECTOR3(256.0f, 128.0f, 0.0f), D3DXVECTOR3(0.0f, 0.0f, D3DX_PI), 768.0f / 2, 256.0f / 2, "data//TEXTURE//title000.png");

	CUI::Create(D3DXVECTOR3(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f, 0.0f), D3DXVECTOR3(0.0f, 0.0f, D3DX_PI), 
		SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f, "data//TEXTURE//tutorial000.jpg", 0);

	CUI::Create(D3DXVECTOR3(640.0f, 660.0f, 0.0f), D3DXVECTOR3(0.0f, 0.0f, D3DX_PI), 768.0f / 2, 256.0f / 2, "data//TEXTURE//PressEnter000.png");

	pSound->Play(CSound::SOUND_LABEL_RANKING_BGM_000);

	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void CTitle::Uninit(void)
{
	// 開放
	Release();
}

//=============================================================================
// 更新処理
//=============================================================================
void CTitle::Update(void)
{
	// 入力デバイス取得
	CManager* pManager = CManager::GetInstance();
	CInputKeyboard* pInputKeyboard = pManager->GetInputKeyboard();
	CInputJoypad* pInputJoypad = pManager->GetInputJoypad();

	// サウンドのインスタンス取得
	CSound* pSound = pManager->GetSound();

	if ((pInputKeyboard->GetTrigger(DIK_RETURN) == true ||
		pInputJoypad->GetTrigger(CInputJoypad::KEY_A) == true) &&
		pManager->GetFade()->Get() == CFade::STATE::STATE_NONE)
	{
		pManager->GetFade()->Set(MODE_GAME, COLOR_BLACK);
		pSound->Play(CSound::SOUND_LABEL_START_SE_000);
	}

	CDebugProc::Print("TITLE\n");
}

//=============================================================================
// 描画処理
//=============================================================================
void CTitle::Draw(void)
{
	
}