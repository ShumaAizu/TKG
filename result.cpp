//=============================================================================
//
//	リザルト画面クラス [result.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "result.h"
#include "input.h"
#include "ui.h"
#include "fade.h"
#include "batchingeffect.h"
#include "sound.h"
#include "debugproc.h"
#include "tcp_client.h"
#include "protocol_ranking.h"
#include "score.h"
#include "number.h"
#include <algorithm>
#include <vector>

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define PORTID				(22333)		// 接続を受け付けるポート番号
#define MAX_RECVDATA		(5)			// 送るデータの最大
#define MAX_RANK			(10)		// 最大ランク数

#define TEXT_COLOR			(D3DXCOLOR(0.75f, 0.15f, 0.0f, 1.0f))		// テキストカラー

//=============================================================================
// コンストラクタ (オーバーロード)
//=============================================================================
CResult::CResult(int nPriority) : CScene(MODE::MODE_RESULT, nPriority)
{
	// メンバ変数クリア
	m_nFadeCounter = 0;
	m_pScore = nullptr;
}

//=============================================================================
// デストラクタ
//=============================================================================
CResult::~CResult()
{

}

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT CResult::Init(void)
{
	// サウンドのインスタンス取得
	CManager* pManager = CManager::GetInstance();
	CSound* pSound = pManager->GetSound();

	// フラグを元に戻す
	SetEndFlag(CScene::ENDFLAG::ENDFLAG_NONE);

	CUI::Create(D3DXVECTOR3(320.0f, 128.0f, 0.0f), D3DXVECTOR3(0.0f, 0.0f, D3DX_PI),
		256.0f, 64.0f, "data//TEXTURE//ranking000.png");

	CUI::Create(D3DXVECTOR3(320.0f, 256.0f, 0.0f), D3DXVECTOR3(0.0f, 0.0f, D3DX_PI),
		256.0f, 64.0f, "data//TEXTURE//ranking001.png");

	CUI::Create(D3DXVECTOR3(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f, 0.0f), D3DXVECTOR3(0.0f, 0.0f, D3DX_PI),
		SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f, "data//TEXTURE//bg000.jpg", 0);

	// ランキング設定
	SetRanking();
	GetRanking();

	m_nFadeCounter = 0;

	pSound->Play(CSound::SOUND_LABEL_RANKING_BGM_000);

	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void CResult::Uninit(void)
{
	// エフェクトリセット
	CManager::GetInstance()->GetBatchingEffect()->Reset();

	// 終了処理
	for (int nCntNum = 0; nCntNum < m_vpNumber.size(); nCntNum++)
	{
		if (m_vpNumber.at(nCntNum) == nullptr)
		{// 使っていなければスキップ
			continue;
		}

		// ナンバーの終了処理
		m_vpNumber.at(nCntNum)->Uninit();

		// 開放
		delete m_vpNumber.at(nCntNum);
		m_vpNumber.at(nCntNum) = nullptr;
	}

	m_vpNumber.clear();

	// 開放
	Release();
}

//=============================================================================
// 更新処理
//=============================================================================
void CResult::Update(void)
{
	// 入力デバイス取得
	CManager* pManager = CManager::GetInstance();
	CInputKeyboard* pInputKeyboard = pManager->GetInputKeyboard();
	CInputJoypad* pInputJoypad = pManager->GetInputJoypad();

	// サウンドのインスタンス取得
	CSound* pSound = pManager->GetSound();

	static int nCounter = 30;

	// 更新処理
	for (int nCntNum = 0; nCntNum < m_vpNumber.size(); nCntNum++)
	{
		if (m_vpNumber.at(nCntNum) == NULL)
		{// 使っていなければスキップ
			continue;
		}

		// ナンバーの更新処理
		m_vpNumber.at(nCntNum)->Update();
	}

	if ((pInputKeyboard->GetTrigger(DIK_RETURN) == true ||
		pInputJoypad->GetTrigger(CInputJoypad::KEY_A) == true) &&
		pManager->GetFade()->Get() == CFade::STATE::STATE_NONE)
	{
		pManager->GetFade()->Set(MODE_TITLE, COLOR_BLACK);
		pSound->Play(CSound::SOUND_LABEL_START_SE_000);
	}

	nCounter--;

	if (m_pScore != nullptr)
	{
		D3DXCOLOR col = m_pScore->GetColor();
		if (nCounter < 0)
		{
			nCounter = 30;
			m_pScore->SetColor(D3DXCOLOR(col.r, col.g, col.b, 0.5f));
		}
		else
		{
			m_pScore->SetColor(D3DXCOLOR(col.r, col.g, col.b, 1.0f));
		}
	}

	CDebugProc::Print("RESULT\n");
}

//=============================================================================
// 描画処理
//=============================================================================
void CResult::Draw(void)
{
	// 描画処理
	for (int nCntNum = 0; nCntNum < m_vpNumber.size(); nCntNum++)
	{
		if (m_vpNumber.at(nCntNum) == nullptr)
		{// 使っていなければスキップ
			continue;
		}

		// ナンバーの描画処理
		m_vpNumber.at(nCntNum)->Draw();
	}
}

//=============================================================================
// ランキング取得
//=============================================================================
void CResult::GetRanking(void)
{
	// デバイス取得
	CManager* pManager = CManager::GetInstance();
	CTcpClient* pTcpClient = nullptr;
	int nRecvByte = 0;
	int aRankingData[MAX_RANK];

	// クライアントのインスタンスを生成
	if (pTcpClient == nullptr)
	{
		pTcpClient = new CTcpClient;
	}

	if (pTcpClient == nullptr)
	{// 生成に失敗していたら
		return;
	}

	pTcpClient->Init();

	CScore* pScore = nullptr;

	// サーバーへの接続
	if (pTcpClient->Connect("127.0.0.1", PORTID) == false)
	{
		std::vector<int> vRankingData;
		for (int nCntRank = 0; nCntRank < MAX_RANK; nCntRank++)
		{
			vRankingData.push_back(1000 - (nCntRank * 100));
		}

		vRankingData.push_back(pManager->GetNumScore());

		// 降順ソート
		std::sort(vRankingData.begin(), vRankingData.end(), std::greater<int>{});

		for (int nCntRank = 0; nCntRank < MAX_RANK; nCntRank++)
		{
			pScore = CScore::Create(D3DXVECTOR3(920.0f, 65.0f * (nCntRank + 1), 0.0f), TEXT_COLOR, 60.0f, 120.0f, vRankingData.at(nCntRank));
			m_vpNumber.push_back(CNumber::Create(D3DXVECTOR3(460.0f, 60.0f * (nCntRank + 1), 0.0f), TEXT_COLOR, 60.0f, 120.0f));
			m_vpNumber.at(nCntRank)->SetNum(nCntRank + 1);

			if (vRankingData.at(nCntRank) == pManager->GetNumScore())
			{
				m_pScore = pScore;
			}
		}

		CScore::Create(D3DXVECTOR3(256.0f, 392.0f, 0.0f), TEXT_COLOR, 140.0f, 280.0f, pManager->GetNumScore());

		return;
	}

	unsigned char cRecvData = COMMAND_TYPE_GET_RANKING;

	// データ送信
	nRecvByte = pTcpClient->Send(&cRecvData);

	// データ受信
	pTcpClient->Recv(&aRankingData);

	for (int nCntRank = 0; nCntRank < MAX_RANK; nCntRank++)
	{
		aRankingData[nCntRank] = ntohl(aRankingData[nCntRank]);

		pScore = CScore::Create(D3DXVECTOR3(920.0f, 65.0f * (nCntRank + 1), 0.0f), TEXT_COLOR, 60.0f, 120.0f, aRankingData[nCntRank]);
		m_vpNumber.push_back(CNumber::Create(D3DXVECTOR3(460.0f, 60.0f * (nCntRank + 1), 0.0f), TEXT_COLOR, 60.0f, 120.0f));
		m_vpNumber.at(nCntRank)->SetNum(nCntRank + 1);

		if (aRankingData[nCntRank] == pManager->GetNumScore())
		{
			m_pScore = pScore;
		}
	}

	CScore::Create(D3DXVECTOR3(256.0f, 392.0f, 0.0f), TEXT_COLOR, 140.0f, 280.0f, pManager->GetNumScore());

	if (pTcpClient != nullptr)
	{// クライアントを生成していたなら
		// 開放
		pTcpClient->Uninit();
		delete pTcpClient;
		pTcpClient = nullptr;
	}
}

//=============================================================================
// ランキング更新
//=============================================================================
void CResult::SetRanking(void)
{
	// デバイス取得
	CManager* pManager = CManager::GetInstance();
	CTcpClient* pTcpClient = nullptr;

	// クライアントのインスタンスを生成
	if (pTcpClient == nullptr)
	{
		pTcpClient = new CTcpClient;
	}

	if (pTcpClient == nullptr)
	{// 生成に失敗していたら
		return;
	}

	int nRecvByte = 0;

	pTcpClient->Init();

	// サーバーへの接続
	if (pTcpClient->Connect("127.0.0.1", PORTID) == false)
	{
		return;
	}

	unsigned char* pRecvData = nullptr;
	pRecvData = new unsigned char[MAX_RECVDATA];
	int nRank = -1;

	int nScore = pManager->GetNumScore();

	nScore = htonl(nScore);

	memset(pRecvData, (unsigned char)COMMAND_TYPE_SET_RANKING, sizeof(char));
	memcpy(&pRecvData[sizeof(char)], &nScore, sizeof(int));

	// データ送信
	nRecvByte = pTcpClient->Send(pRecvData, MAX_RECVDATA);

	// データ受信
	pTcpClient->Recv(&nRank);

	nRank = ntohl(nRank);

	if (pRecvData != nullptr)
	{// 送信用変数を使用していたら開放
		delete[] pRecvData;
		pRecvData = nullptr;
	}

	if (pTcpClient != nullptr)
	{// クライアントを生成していたなら
		// 開放
		pTcpClient->Uninit();
		delete pTcpClient;
		pTcpClient = nullptr;
	}
}