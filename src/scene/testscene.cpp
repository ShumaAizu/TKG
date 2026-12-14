//=============================================================================
//
//	テスト画面クラス [testscene.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "scene/testscene.h"
#include "core/manager.h"
#include "core/renderer.h"
#include "core/input.h"
#include "core/sound.h"
#include "core/debugproc.h"

#include "game/actor/player.h"
#include "resource/objectloader.h"

#include "object/object3D.h"
#include "effect/batchingeffect.h"
#include "ui/ui.h"
#include "ui/fade.h"

#include "effect/meshcylinder.h"

#include "ui/number.h"
#include "ui/score.h"
#include "ui/timer.h"
#include "game/gimmick/gimmick.h"
#include "game/gimmick/rotationgimmick.h"
#include "resource/model.h"

#include "game/actor/ball.h"
#include "game/stage/grass.h"

#include <vector>
#include <string>

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define SAVE_COOLTIME		(5000)			// 保存クールタイム
#define FIELD_RADIUSIN		(3750.0f)		// フィールドの広さ (内径)
#define FIELD_RADIUSOUT		(4500.0f)		// フィールドの広さ (外径)
#define STARRANGE_RADIUS	(750000.0f)		// 星と中心との距離の半径
#define VIEW_TUTORIAL_TIME	(600)			// チュートリアル表示時間

//=============================================================================
// コンストラクタ (オーバーロード)
//=============================================================================
CTestScene::CTestScene(int nPriority) : CScene(MODE::MODE_TESTSCENE, nPriority)
{
	// メンバ変数クリア
	m_pPlayer = nullptr;
	m_pObjectLoader = nullptr;
	m_pTutorial = nullptr;
	m_pScore = nullptr;
	m_nCntTutorial = 0;
}

//=============================================================================
// デストラクタ
//=============================================================================
CTestScene::~CTestScene()
{

}

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT CTestScene::Init(void)
{
	// オブジェクトローダーのインスタンスを生成
	if (m_pObjectLoader == nullptr)
	{
		m_pObjectLoader = new CObjectLoader;
	}

	if (m_pObjectLoader == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	//CGimmick::Create(INIT_D3DXVEC3, INIT_D3DXVEC3, "data//MODEL//building000.x");

	//CRotationGimmick::Create(D3DXVECTOR3(0.0f, -50.0f, 0.0f), D3DXVECTOR3(0.0f, 0.0f, D3DX_PI * 0.5f), 75.0f, 250.0f, 75.0f, "data//MODEL//TestBox000.x");

	//m_vpRotGimmick.push_back(CRotationGimmick::Create(D3DXVECTOR3(0.0f, 500.0f, -550.0f), D3DXVECTOR3(-0.75f, 0.0f, 0.0f), 150.0f, 12.5f, 50.0f, "data//MODEL//TestBox001.x"));

	//m_vpRotGimmick.push_back(CRotationGimmick::Create(D3DXVECTOR3(175.0f, 300.0f, -250.0f), D3DXVECTOR3(-0.75f, 0.0f, 0.0f), 150.0f, 12.5f, 50.0f, "data//MODEL//TestBox001.x"));

	//m_vpRotGimmick.push_back(CRotationGimmick::Create(D3DXVECTOR3(-175.0f, 100.0f, -50.0f), D3DXVECTOR3(-0.75f, 0.0f, 0.0f), 150.0f, 12.5f, 50.0f, "data//MODEL//TestBox001.x"));


	//CRotationGimmick::Create(D3DXVECTOR3(0.0f, -50.0f, -0.0f), D3DXVECTOR3(0.0f, D3DX_PI * 0.5f, 0.0f), 75.0f, 250.0f, 75.0f, "data//MODEL//TestBox000.x");

	//CBall::Create(D3DXVECTOR3(0.0f, 1500.0f, -1250.0f), 10.0f);

	CGrass::Create(D3DXVECTOR3(0.0f, 0.0f, 0.0f), 50.0f, "data//TEXTURE//grass000.png");

	m_pObjectLoader->Load("data//SCRIPTS//Test000.txt");
	m_pObjectLoader->Load("data//SCRIPTS//Stage000.txt");

	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void CTestScene::Uninit(void)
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

	m_vpRotGimmick.clear();

	// エフェクトリセット
	pManager->GetBatchingEffect()->Reset();

	// 開放
	Release();
}

//=============================================================================
// 更新処理
//=============================================================================
void CTestScene::Update(void)
{
	// 入力デバイス取得
	CManager* pManager = CManager::GetInstance();
	CInputKeyboard* pInputKeyboard = pManager->GetInputKeyboard();
	CInputJoypad* pInputJoypad = pManager->GetInputJoypad();

	static int nSelect = 0;

	if (pInputKeyboard->GetTrigger(DIK_F8) == true)
	{
		m_vpRotGimmick.at(nSelect)->SetColor(COLOR_WHITE);

		if (nSelect > 0)
		{
			nSelect--;
		}
	}

	if (pInputKeyboard->GetTrigger(DIK_F9) == true)
	{
		m_vpRotGimmick.at(nSelect)->SetColor(COLOR_WHITE);

		if (nSelect < m_vpRotGimmick.size() - 1)
		{
			nSelect++;
		}
	}

	//m_vpRotGimmick.at(nSelect)->Move();
	//m_vpRotGimmick.at(nSelect)->SetColor(D3DXCOLOR(1.0f, 0.0f, 0.0f, 1.0f));

	// 終了条件
	switch (GetEndFlag())
	{
		// クリアしていれば
	case ENDFLAG::ENDFLAG_CLEAR:
		pManager->GetFade()->Set(MODE_RESULT, COLOR_BLACK);
		break;

		// 失敗していたら
	case ENDFLAG::ENDFLAG_FAILURE:
		pManager->GetFade()->Set(MODE_RESULT, COLOR_BLACK);
		break;
	}

	if ((pInputKeyboard->GetTrigger(DIK_RETURN) == true ||
		pInputJoypad->GetTrigger(CInputJoypad::KEY_START) == true) &&
		pManager->GetFade()->Get() == CFade::STATE::STATE_NONE)
	{
		pManager->GetFade()->Set(MODE_RESULT, COLOR_BLACK);
	}

	if (pInputKeyboard->GetTrigger(DIK_BACK) == true)
	{// バックスペースでリセット
		pManager->SetMode(MODE_TESTSCENE);
	}

	if (pInputKeyboard->GetTrigger(DIK_F5) == true)
	{// F5で戻る
		pManager->GetFade()->Set(MODE_TITLE, COLOR_BLACK);
	}

	if (pInputKeyboard->GetTrigger(DIK_S) == true && pInputKeyboard->GetPress(DIK_LCONTROL) == true)
	{// F5で戻る
		SaveFile("data//SCRIPTS//Stage000.txt");
	}

	CDebugProc::Print("TEST\n");
}

//=============================================================================
// 描画処理
//=============================================================================
void CTestScene::Draw(void)
{
	
}

//=============================================================================
//	外部ファイル書き出し処理
//=============================================================================
void CTestScene::SaveFile(const char* pSaveFileName)
{
	DWORD dwCurrentTime = timeGetTime();							// 入った時の時間

	static DWORD dwSaveTime;										// セーブした時の時間

	if (dwCurrentTime - dwSaveTime <= SAVE_COOLTIME)
	{// 時間がたっていなければ返す
		return;
	}

	CObject* pObject = NULL;
	CObject* pObjectNext = NULL;

	struct INFO
	{
		std::string modelFileName;
		D3DXVECTOR3 pos;
		D3DXVECTOR3 rot;
		float fWidth;
		float fHeight;
		float fDepth;
	};

	struct BALL_INFO
	{
		std::string modelFileName;
		D3DXVECTOR3 pos;
		float fRadius;
	};

	std::vector<INFO> vInfo;
	std::vector <std::string> aModelFileName;
	int nCntModelType = 0;
	INFO Info;
	D3DXVECTOR3 size;

	BALL_INFO ballInfo;

	CRotationGimmick* pRotationGimmick = nullptr;
	CBall* pBall = nullptr;

	for (int nCntPriority = 0; nCntPriority < PRIORITY_MAX; nCntPriority++)
	{
		pObject = CObject::GetTop(nCntPriority);

		while (pObject != NULL)
		{
			pObjectNext = pObject->GetNext();

			if (pObject->GetType() != CObject::TYPE_GIMMICK && pObject->GetType() != CObject::TYPE_BALL)
			{
				pObject = pObjectNext;
				continue;
			}

			switch (pObject->GetType())
			{
			case CObject::TYPE_GIMMICK:
				pRotationGimmick = static_cast<CRotationGimmick*>(pObject);

				Info.modelFileName = pRotationGimmick->GetModel()->GetFileName();
				Info.pos = pRotationGimmick->GetPosition();
				Info.rot = pRotationGimmick->GetRotation();

				size = pRotationGimmick->GetSize();
				Info.fWidth = size.x;
				Info.fHeight = size.y;
				Info.fDepth = size.z;

				vInfo.push_back(Info);
				break;

			case CObject::TYPE_BALL:
				pBall = static_cast<CBall*>(pObject);

				ballInfo.modelFileName = pBall->GetModel()->GetFileName();
				ballInfo.pos = pBall->GetPosition();
				ballInfo.fRadius = pBall->GetRadius();
				break;
			}

			//bool isNew = true;

			//for (unsigned int nCnt = 0; nCnt < aModelFileName.size(); nCnt++)
			//{
			//	if (aModelFileName[nCnt] == modelFileName)
			//	{
			//		modelInfo.nIdx = nCnt;
			//		isNew = false;
			//		break;
			//	}
			//}

			//if (isNew == true)
			//{
			//	aModelFileName.push_back(modelFileName);
			//	modelInfo.nIdx = nCntModelType;
			//	nCntModelType++;
			//}

			pObject = pObjectNext;
		}
	}

	FILE* pFile = fopen(pSaveFileName, "w");						// ファイルを開く

	if (pFile == NULL)
	{// ファイルが開けなかったら
		MessageBox(NULL, TEXT("テキストデータの保存に失敗"), TEXT("Error"), MB_ICONHAND);
		return;
	}

	// ヘッダー
	fprintf(pFile, "#==============================================\n");
	fprintf(pFile, "#\n");
	fprintf(pFile, "# StageFile [%s]\n", strrchr(pSaveFileName, '//') + 1);
	fprintf(pFile, "# Author : SHUMA AIZU\n");
	fprintf(pFile, "#\n");
	fprintf(pFile, "#==============================================\n\n");

	fprintf(pFile, "SCRIPT\t\t# この行は消さないでね！\n\n");		// 開始の合図

	fprintf(pFile, "\n");		// 改行

	// ボールの配置情報書き出し
	fprintf(pFile, "#------------------------------------------------------------------------------\n");
	fprintf(pFile, "# ボール情報\n");
	fprintf(pFile, "#------------------------------------------------------------------------------\n");

	fprintf(pFile, "\n");		// 改行

	fprintf(pFile, "BALLSET\n");
	fprintf(pFile, "\tMODEL_FILENAME = %s\n", ballInfo.modelFileName.c_str());
	fprintf(pFile, "\tPOS = %.1f %.1f %.1f\n", ballInfo.pos.x, ballInfo.pos.y, ballInfo.pos.z);
	fprintf(pFile, "\tRADIUS = %.1f\n", ballInfo.fRadius);
	fprintf(pFile, "END_BALLSET\n");
	fprintf(pFile, "\n");

	// ギミックの配置情報書き出し
	fprintf(pFile, "#------------------------------------------------------------------------------\n");
	fprintf(pFile, "# ギミック情報\n");
	fprintf(pFile, "#------------------------------------------------------------------------------\n");

	fprintf(pFile, "\n");		// 改行

	// 配置ギミック数分だけ
	for (unsigned int nCntModel = 0; nCntModel < vInfo.size(); nCntModel++)
	{
		fprintf(pFile, "GIMMICKSET\n");
		fprintf(pFile, "\tMODEL_FILENAME = %s\n", vInfo[nCntModel].modelFileName.c_str());
		fprintf(pFile, "\tPOS = %.1f %.1f %.1f\n", vInfo[nCntModel].pos.x, vInfo[nCntModel].pos.y, vInfo[nCntModel].pos.z);
		fprintf(pFile, "\tROT = %.1f %.1f %.1f\n", vInfo[nCntModel].rot.x, vInfo[nCntModel].rot.y, vInfo[nCntModel].rot.z);
		fprintf(pFile, "\tWIDTH = %.1f\n", vInfo[nCntModel].fWidth);
		fprintf(pFile, "\tHEIGHT = %.1f\n", vInfo[nCntModel].fHeight);
		fprintf(pFile, "\tDEPTH = %.1f\n", vInfo[nCntModel].fDepth);
		fprintf(pFile, "END_GIMMICKSET\n");
		fprintf(pFile, "\n");
	}

	fprintf(pFile, "END_SCRIPT\t\t# この行は消さないでね！");		// 終わりの合図

	fclose(pFile);					// ファイルを閉じる

	dwSaveTime = dwCurrentTime;		// 時間を記録
}