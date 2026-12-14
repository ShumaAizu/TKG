//=============================================================================
//
//	ゲーム画面クラス [game.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "scene/game.h"
#include "core/manager.h"
#include "core/renderer.h"
#include "core/input.h"
#include "core/sound.h"
#include "core/debugproc.h"

#include "game/actor/player.h"
#include "resource/objectloader.h"

#include "object/object3D.h"
#include "object/objectX.h"
#include "effect/batchingeffect.h"
#include "ui/ui.h"
#include "ui/fade.h"

#include "effect/meshcylinder.h"

#include "ui/number.h"
#include "ui/score.h"
#include "ui/timer.h"
#include "game/gimmick/gimmick.h"
#include "game/gimmick/rotationgimmick.h"

#include "game/stage/rotation_field.h"

#include "game/actor/ball.h"
#include "effect/effect_cylinder.h"
#include "game/stage/cylinder_wall.h"

#include "game/stage/sortingbox.h"
#include "ui/color_type.h"

#include <vector>
#include <string>

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define SAVE_COOLTIME		(5000)			// 保存クールタイム
#define VIEW_TUTORIAL_TIME	(600)			// チュートリアル表示時間
#define TIME_LIMIT			(60)			// 制限時間
#define MIDDLETIME			(45)			// 真ん中ライン
#define LASTSPURT			(15)			// ラストスパートライン

//=============================================================================
// コンストラクタ (オーバーロード)
//=============================================================================
CGame::CGame(int nPriority) : CScene(MODE::MODE_GAME, nPriority)
{
	// メンバ変数クリア
	m_pPlayer = nullptr;
	m_pObjectLoader = nullptr;
	m_pTutorial = nullptr;
	m_pScore = nullptr;
	m_nCntTutorial = 0;
	m_nSelect = 0;
}

//=============================================================================
// デストラクタ
//=============================================================================
CGame::~CGame()
{

}

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT CGame::Init(void)
{
	// マネージャー取得
	CManager* pManager = CManager::GetInstance();
	CSound* pSound = pManager->GetSound();

	// オブジェクトローダーのインスタンスを生成
	if (m_pObjectLoader == nullptr)
	{
		m_pObjectLoader = new CObjectLoader;
	}

	if (m_pObjectLoader == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	CSortingBox::Create(D3DXVECTOR3(0.0f, -1675.0f, 5350.0f), INIT_D3DXVEC3, COLOR_TYPE_WHITE);
	CSortingBox::Create(D3DXVECTOR3(0.0f, -1675.0f, -5350.0f), D3DXVECTOR3(0.0f, D3DX_PI, 0.0f), COLOR_TYPE_WHITE);
	CSortingBox::Create(D3DXVECTOR3(5350.0f, -1675.0f, 0.0f), D3DXVECTOR3(0.0f, D3DX_PI * 0.5f, 0.0f), COLOR_TYPE_RED);
	CSortingBox::Create(D3DXVECTOR3(-5350.0f, -1675.0f, 0.0f), D3DXVECTOR3(0.0f, D3DX_PI * -0.5f, 0.0f), COLOR_TYPE_RED);

	//m_pScore = CScore::Create(D3DXVECTOR3(17.5f, 650.0f, 0.0f), COLOR_WHITE, 35.0f, 70.0f, 75);

	// CUI::Create(D3DXVECTOR3(1152.0f, 64.0f, 0.0f), D3DXVECTOR3(0.0f, 0.0f, D3DX_PI), 128.0f, 64.0f, "data//TEXTURE//title000.png");

	m_pTimer = CTimer::Create(D3DXVECTOR3(500.0f, 64.0f, 0.0f), D3DXCOLOR(0.75f, 0.0f, 0.0f, 1.0f), 70.0f, 140.0f);
	m_pTimer->SetTimer(TIME_LIMIT);

	CRotationField::Create(D3DXVECTOR3(0.0f, 500.0f, 0.0f), INIT_D3DXVEC3, 2500.0f, 2500.0f, "data//TEXTURE//field002x.jpg");

	CCylinderWall::Create(D3DXVECTOR3(0.0f, 15000.0f, 0.0f), INIT_D3DXVEC3, D3DXCOLOR(1.0f, 1.0f, 1.0f, 0.25f),
		15000.0f, 50000.0f, 16, 2, "data//TEXTURE//wall000.jpg");

	for (int nCnt = 0; nCnt < 10; nCnt++)
	{
		D3DXVECTOR3 posBall = INIT_D3DXVEC3;
		posBall.x = (float)(rand() % 4500 - 2250);
		posBall.y = 2500.0f;
		posBall.z = (float)(rand() % 4500 - 2250);

		CBall::Create(posBall, 100.0f);
	}

	m_pObjectLoader->Load("data//SCRIPTS//Test000.txt");
	m_pObjectLoader->Load("data//SCRIPTS//Stage000.txt");

	// オブジェクト探索
	CObject* pObject = nullptr;
	CObject* pObjectNext = nullptr;
	CRotationGimmick* pRotGimmick = nullptr;

	for (int nCntPriority = 0; nCntPriority < PRIORITY_MAX; nCntPriority++)
	{
		// 先頭オブジェクト取得
		pObject = CObject::GetTop(nCntPriority);

		while (pObject != nullptr)
		{// オブジェクトが消えるまでループ
			pObjectNext = pObject->GetNext();

			if (pObject->GetType() != CObject::TYPE_GIMMICK)
			{// 回転ギミックじゃなかったらスキップ
				pObject = pObjectNext;
				continue;
			}

			// ギミックだったらキャスト
			pRotGimmick = static_cast<CRotationGimmick*>(pObject);

			// 登録
			m_vpRotGimmick.push_back(pRotGimmick);

			// 次のオブジェクトへ
			pObject = pObjectNext;
		}
	}

	//// フィードバックエフェクト
	//CManager* pManager = CManager::GetInstance();
	//pManager->GetRenderer()->SetEnableFeedback(true);

	pManager->SetNumScore(0);
	pSound->Play(CSound::SOUND_LABEL_GAME_BGM_000);

	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void CGame::Uninit(void)
{
	// フィードバックエフェクト解除
	CManager* pManager = CManager::GetInstance();
	pManager->GetRenderer()->ResetEnableFeedback();

	if (m_pObjectLoader != nullptr)
	{// オブジェクトローダーを生成していたなら
		// 開放
		m_pObjectLoader->Uninit();
		delete m_pObjectLoader;
		m_pObjectLoader = nullptr;
	}

	// 配列開放
	m_vpRotGimmick.clear();

	// エフェクトリセット
	pManager->GetBatchingEffect()->Reset();

	// 開放
	Release();
}

//=============================================================================
// 更新処理
//=============================================================================
void CGame::Update(void)
{
	// 入力デバイス取得
	CManager* pManager = CManager::GetInstance();
	CInputKeyboard* pInputKeyboard = pManager->GetInputKeyboard();
	CInputJoypad* pInputJoypad = pManager->GetInputJoypad();
	CSound* pSound = pManager->GetSound();

	static int nRandCounter = rand() % 60 + 60;

	nRandCounter--;
	if (nRandCounter < 0)
	{
		int nNumTimer = m_pTimer->GetTimer();

		if (nNumTimer < LASTSPURT)
		{
			nRandCounter = rand() % 30 + 30;
		}
		else if (nNumTimer < MIDDLETIME)
		{
			nRandCounter = rand() % 45 + 45;
		}
		else
		{
			nRandCounter = rand() % 60 + 60;
		}

		D3DXVECTOR3 posBall = INIT_D3DXVEC3;
		posBall.x = (float)(rand() % 4500 - 2250);
		posBall.y = 2500.0f;
		posBall.z = (float)(rand() % 4500 - 2250);

		CBall::Create(posBall, 100.0f);
		pSound->Play(CSound::SOUND_LABEL_SPAWN_SE_000);
	}

	//if (pInputKeyboard->GetRepeat(DIK_TAB) == true)
	//{
	//	m_vpRotGimmick.at(m_nSelect)->SetColor(COLOR_WHITE);

	//	if (m_nSelect > 0)
	//	{
	//		m_nSelect--;
	//	}
	//}

	//if (pInputKeyboard->GetRepeat(DIK_SPACE) == true)
	//{
	//	m_vpRotGimmick.at(m_nSelect)->SetColor(COLOR_WHITE);

	//	if (m_nSelect < m_vpRotGimmick.size() - 1)
	//	{
	//		m_nSelect++;
	//	}
	//}

	//if (m_vpRotGimmick.at(m_nSelect) != nullptr)
	//{
	//	m_vpRotGimmick.at(m_nSelect)->SetColor(D3DXCOLOR(1.0f, 1.0f, 0.0f, 1.0f));
	//	m_vpRotGimmick.at(m_nSelect)->Move();
	//}

	//if (pInputKeyboard->GetRepeat(DIK_F1) == true)
	//{
	//	m_pScore->Add(-1);
	//}

	//if (pInputKeyboard->GetRepeat(DIK_F2) == true)
	//{
	//	m_pScore->Add(1);
	//}

	if (m_pTimer->GetTimer() <= 0 && m_pTimer->GetTimerMs() <= 0)
	{
		pManager->GetFade()->Set(MODE_RESULT, COLOR_BLACK);
	}
	
	// 終了条件
	switch (GetEndFlag())
	{
		// クリアしていれば
	case ENDFLAG::ENDFLAG_CLEAR:
		pManager->GetFade()->Set(MODE_RESULT, COLOR_BLACK);
		break;
	}

	//if ((pInputKeyboard->GetTrigger(DIK_RETURN) == true ||
	//	pInputJoypad->GetTrigger(CInputJoypad::KEY_START) == true) &&
	//	pManager->GetFade()->Get() == CFade::STATE::STATE_NONE)
	//{
	//	pManager->GetFade()->Set(MODE_RESULT, COLOR_BLACK);
	//}

	CDebugProc::Print("GAME\n");

#ifdef _DEBUG
	if (pInputKeyboard->GetTrigger(DIK_BACK) == true)
	{// バックスペースでリセット
		pManager->SetMode(MODE_GAME);
	}
#endif
}

//=============================================================================
// 描画処理
//=============================================================================
void CGame::Draw(void)
{
	
}