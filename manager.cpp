//=============================================================================
//
//	マネージャクラス [manager.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "input.h"
#include "sound.h"
#include "texture.h"
#include "debugproc.h"
#include "object.h"
#include "object3D.h"
#include "objectX.h"
#include "camera.h"
#include "light.h"
#include "ui.h"
#include "fade.h"
#include "myimgui.h"

#include "objectloader.h"
#include "player.h"
#include "field.h"
#include "wall.h"
#include "item.h"
#include "gimmick.h"
#include "rotationgimmick.h"
#include "score.h"
#include "timer.h"

#include "batchingeffect.h"

#include "tcp_client.h"
#include "protocol_ranking.h"

#include "meshring.h"
#include "ringeffect.h"
#include "model_particle.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define PORTID				(22333)		// 接続を受け付けるポート番号
#define MAX_RECVDATA		(5)			// 送るデータの最大
#define MAX_RANK			(10)		// 最大ランク数

//=============================================================================
// コンストラクタ
//=============================================================================
CManager::CManager()
{
	// メンバ変数クリア
	m_pRenderer = nullptr;
	m_pInputKeyboard = nullptr;
	m_pInputMouse = nullptr;
	m_pInputJoypad = nullptr;
	m_pSound = nullptr;
	m_pTexture = nullptr;
	m_pCamera = nullptr;
	m_pLight = nullptr;
	m_pScore = nullptr;
	m_pTimer = nullptr;

	m_pObject3D = nullptr;

	m_pObjectLoader = nullptr;

	m_pScene = nullptr;
	m_pImGui = nullptr;
	m_pCanvas = nullptr;

	m_pBatchingEffect = nullptr;

	m_pFade = nullptr;
	m_pPause = nullptr;

	m_pTcpClient = nullptr;

	m_defaultAllocator;
	m_defaultErrorCallback;
	m_pFoundation = nullptr;
	m_pPhysics = nullptr;
	m_pDispatcher = nullptr;
	m_pPxScene = nullptr;
	m_pPvd = nullptr;
}

//=============================================================================
// デストラクタ
//=============================================================================
CManager::~CManager()
{

}

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT CManager::Init(HINSTANCE hInstance, HWND hWnd, BOOL bWindow)
{
#ifndef _DEBUG
	// マウスカーソルを非表示
	ShowCursor(false);
#endif


	// Winsock初期化
	WSADATA wsaData;
	int nErr = WSAStartup(WINSOCK_VERSION, &wsaData);

	if (nErr != 0)
	{// 初期化に失敗したなら
		return -1;
	}

	// レンダラーのインスタンスを生成
	if (m_pRenderer == nullptr)
	{
		m_pRenderer = new CRenderer;
	}

	if (m_pRenderer == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pRenderer->Init(hWnd, bWindow)))
	{// 失敗した場合
		return -1;
	}

	// Foundationのインスタンス化
	if (m_pFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, m_defaultAllocator, m_defaultErrorCallback); !m_pFoundation)
	{
		return false;
	}

	// PVDと接続する設定
	if (m_pPvd = physx::PxCreatePvd(*m_pFoundation); m_pPvd)
	{
		// PVD側のデフォルトポートは5425
		physx::PxPvdTransport* transport = physx::PxDefaultPvdSocketTransportCreate("127.0.0.1", 5425, 10);
		m_pPvd->connect(*transport, physx::PxPvdInstrumentationFlag::eALL);
	}

	// Physicsのインスタンス化
	if (m_pPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *m_pFoundation, physx::PxTolerancesScale(), true, m_pPvd); !m_pPhysics)
	{
		return false;
	}

	// 拡張機能用
	if (!PxInitExtensions(*m_pPhysics, m_pPvd))
	{
		return false;
	}

	// 処理に使うスレッドを指定する
	m_pDispatcher = physx::PxDefaultCpuDispatcherCreate(8);

	// 空間の設定
	physx::PxSceneDesc scene_desc(m_pPhysics->getTolerancesScale());
	scene_desc.gravity = physx::PxVec3(0, -9, 0);
	scene_desc.filterShader = physx::PxDefaultSimulationFilterShader;
	scene_desc.cpuDispatcher = m_pDispatcher;

	// 空間のインスタンス化
	m_pPxScene = m_pPhysics->createScene(scene_desc);

	// PVDの表示設定
	physx::PxPvdSceneClient* pvd_client;
	if (pvd_client = m_pPxScene->getScenePvdClient(); pvd_client)
	{
		pvd_client->setScenePvdFlag(physx::PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true);
		pvd_client->setScenePvdFlag(physx::PxPvdSceneFlag::eTRANSMIT_CONTACTS, true);
		pvd_client->setScenePvdFlag(physx::PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true);
	}

	// キーボードのインスタンスを生成
	if (m_pInputKeyboard == nullptr)
	{
		m_pInputKeyboard = new CInputKeyboard;
	}

	if (m_pInputKeyboard == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pInputKeyboard->Init(hInstance, hWnd)))
	{// 失敗した場合
		return -1;
	}

	// マウスのインスタンスを生成
	if (m_pInputMouse == nullptr)
	{
		m_pInputMouse = new CInputMouse;
	}

	if (m_pInputMouse == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pInputMouse->Init(hInstance, hWnd)))
	{// 初期化処理が失敗した場合
		return -1;
	}

	// ジョイパッドのインスタンスを生成
	if (m_pInputJoypad == nullptr)
	{
		m_pInputJoypad = new CInputJoypad;
	}

	if (m_pInputJoypad == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pInputJoypad->Init()))
	{// 初期化処理が失敗した場合
		return -1;
	}

	// サウンドのインスタンスを生成
	if (m_pSound == nullptr)
	{
		m_pSound = new CSound;
	}

	if (m_pSound == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pSound->Init(hWnd)))
	{// 失敗した場合
		return -1;
	}

	// テクスチャのインスタンスを生成
	if (m_pTexture == nullptr)
	{
		m_pTexture = new CTexture;
	}

	if (m_pTexture == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pTexture->Load()))
	{// 失敗した場合
		return -1;
	}

	// ライトのインスタンスを生成
	if (m_pLight == nullptr)
	{
		m_pLight = new CLight;
	}

	if (m_pLight == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pLight->Init()))
	{// 失敗した場合
		return -1;
	}

	// カメラのインスタンスを生成
	if (m_pCamera == nullptr)
	{
		m_pCamera = new CCamera;
	}

	if (m_pCamera == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pCamera->Init()))
	{// 失敗した場合
		return -1;
	}

	// オブジェクトローダーのインスタンスを生成
	if (m_pObjectLoader == nullptr)
	{
		m_pObjectLoader = new CObjectLoader;
	}

	if (m_pObjectLoader == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// バッチ描画エフェクトのインスタンスを生成
	if (m_pBatchingEffect == nullptr)
	{
		m_pBatchingEffect = new CBatchingEffect;
	}

	if (m_pBatchingEffect == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pBatchingEffect->Init(10000, "data//TEXTURE//effect000.jpg")))
	{// 失敗した場合
		return -1;
	}

	// フェードのインスタンスを生成
	if (m_pFade == nullptr)
	{
		m_pFade = new CFade;
	}

	if (m_pFade == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// クライアントのインスタンスを生成
	if (m_pTcpClient == nullptr)
	{
		m_pTcpClient = new CTcpClient;
	}

	if (m_pTcpClient == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// フェードのインスタンスを生成
	if (m_pFade == nullptr)
	{
		m_pFade = new CFade;
	}

	if (m_pFade == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

#ifdef _DEBUG
	// 初期化処理
	if (FAILED(m_pFade->Init(CScene::MODE_TESTSCENE, COLOR_WHITE)))
	{// 失敗した場合
		return -1;
	}
#else
	// 初期化処理
	if (FAILED(m_pFade->Init(CScene::MODE_TITLE, COLOR_WHITE)))
	{// 失敗した場合
		return -1;
	}
#endif

	// ImGuiのインスタンスを生成
	if (m_pImGui == nullptr)
	{
		m_pImGui = new CMyImGui;
	}

	if (m_pImGui == nullptr)
	{// 生成に失敗していたら
		return -1;
	}

	// 初期化処理
	if (FAILED(m_pImGui->Init(hWnd)))
	{// 失敗した場合
		return -1;
	}

	// デバッグ表示の初期化
	CDebugProc::Init();

	// 正常終了
	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void CManager::Uninit(void)
{
	// 全てのオブジェクトの開放
	CObject::ReleaseAll();

	// デバッグ表示の終了
	CDebugProc::Uninit();

	// サウンドストップ
	m_pSound->Stop();

	PxCloseExtensions();
	m_pPxScene->release();
	m_pDispatcher->release();
	m_pPhysics->release();
	if (m_pPvd)
	{
		m_pPvd->disconnect();
		physx::PxPvdTransport* transport = m_pPvd->getTransport();
		m_pPvd->release();
		transport->release();
	}
	m_pFoundation->release();

	if (m_pImGui != nullptr)
	{// ImGuiを生成していたなら
		// 終了処理
		m_pImGui->Uninit();

		// 開放
		delete m_pImGui;
		m_pImGui = nullptr;
	}

	if (m_pTcpClient != nullptr)
	{// クライアントを生成していたなら
		// 開放
		m_pTcpClient->Uninit();
		delete m_pTcpClient;
		m_pTcpClient = nullptr;
	}

	if (m_pFade != nullptr)
	{// フェードを生成していたなら
		// 開放
		m_pFade->Uninit();
		delete m_pFade;
		m_pFade = nullptr;
	}

	if (m_pBatchingEffect != nullptr)
	{// オブジェクトローダーを生成していたなら
		// 開放
		m_pBatchingEffect->Uninit();
		delete m_pBatchingEffect;
		m_pBatchingEffect = nullptr;
	}

	if (m_pObjectLoader != nullptr)
	{// オブジェクトローダーを生成していたなら
		// 開放
		m_pObjectLoader->Uninit();
		delete m_pObjectLoader;
		m_pObjectLoader = nullptr;
	}

	if (m_pCamera != nullptr)
	{// カメラを生成していたなら

		// 終了処理
		m_pCamera->Uninit();

		// 開放
		delete m_pCamera;
		m_pCamera = nullptr;
	}

	if (m_pLight != nullptr)
	{// ライトを生成していたなら

		// 終了処理
		m_pLight->Uninit();

		// 開放
		delete m_pLight;
		m_pLight = nullptr;
	}

	if (m_pTexture != nullptr)
	{// テクスチャを生成していたなら

		// 終了処理
		m_pTexture->Unload();

		// 開放
		delete m_pTexture;
		m_pTexture = nullptr;
	}

	if (m_pSound != nullptr)
	{// サウンドを生成していたなら

		// 終了処理
		m_pSound->Uninit();

		// 開放
		delete m_pSound;
		m_pSound = nullptr;
	}

	if (m_pInputKeyboard != nullptr)
	{// キーボードを生成していたなら

		// 終了処理
		m_pInputKeyboard->Uninit();

		// 開放
		delete m_pInputKeyboard;
		m_pInputKeyboard = nullptr;
	}

	if (m_pInputMouse != nullptr)
	{// マウスを生成していたなら

		// 終了処理
		m_pInputMouse->Uninit();

		// 開放
		delete m_pInputMouse;
		m_pInputMouse = nullptr;
	}

	if (m_pInputJoypad != nullptr)
	{// ジョイパッドを生成していたなら

		// 終了処理
		m_pInputJoypad->Uninit();

		// 開放
		delete m_pInputJoypad;
		m_pInputJoypad = nullptr;
	}

	if (m_pRenderer != nullptr)
	{// レンダラーを生成していたなら

		// 終了処理
		m_pRenderer->Uninit();

		// 開放
		delete m_pRenderer;
		m_pRenderer = nullptr;
	}

	// Winsockの終了処理
	WSACleanup();
}

//=============================================================================
// 更新処理
//=============================================================================
void CManager::Update(void)
{
	// シミュレーション速度を指定する
	m_pPxScene->simulate(1.0f / 1.25f);

	// PhysXの処理が終わるまで待つ
	m_pPxScene->fetchResults(true);

	// キーボードの更新処理
	if (m_pInputKeyboard != nullptr)
	{
		m_pInputKeyboard->Update();
	}

	// マウスの更新処理
	if (m_pInputMouse != nullptr)
	{
		m_pInputMouse->Update();
		m_pInputMouse->UpdateMouseState();
	}

	// ジョイパッドの更新処理
	if (m_pInputJoypad != nullptr)
	{
		m_pInputJoypad->Update();
	}

	// フェードの更新処理
	if (m_pFade != nullptr)
	{
		m_pFade->Update();
	}

	// バッチ描画エフェクトの更新処理
	if (m_pBatchingEffect != nullptr)
	{
		m_pBatchingEffect->Update();
	}

	// レンダラーの更新処理
	if (m_pRenderer != nullptr)
	{
		m_pRenderer->Update();
	}

	if (GetMode() == CScene::MODE_TESTSCENE)
	{
		// ImGuiの更新
		if (m_pImGui != nullptr)
		{
			m_pImGui->Update();
		}
	}

	//if (m_pInputKeyboard->GetTrigger(DIK_F5) == true)
	//{
	//	CModelParticle::Create(D3DXVECTOR3(0.0f, 150.0f, 0.0f), CModelParticle::TYPE::TYPE_SNOWFLAKE);
	//}

	//if (m_pInputKeyboard->GetTrigger(DIK_F6) == true)
	//{
	//	CModelParticle::Create(D3DXVECTOR3(0.0f, 150.0f, 0.0f), CModelParticle::TYPE::TYPE_STAR);
	//}

	//if (m_pInputKeyboard->GetTrigger(DIK_F7) == true)
	//{
	//	CRingEffect::Create(INIT_D3DXVEC3, INIT_D3DXVEC3, D3DXCOLOR(1.0f, 0.0f, 1.0f, 1.0f), 50.0f, 150.0f, 16, "data//TEXTURE//gradation100.jpg");
	//	CRingEffect::Create(D3DXVECTOR3(0.0f, 150.0f, 150.0f), D3DXVECTOR3(D3DX_PI * -0.25f, 0.0f, 0.0f), D3DXCOLOR(1.0f, 1.0f, 0.0f, 1.0f), 50.0f, 150.0f, 16, "data//TEXTURE//gradation100.jpg");
	//	//CRingEffect::Create(D3DXVECTOR3(150.0f, 150.0f, 150.0f), D3DXVECTOR3(D3DX_PI * -0.5f, 0.0f, 0.0f), D3DXCOLOR(0.0f, 1.0f, 1.0f, 1.0f), 50.0f, 150.0f, 16, "data//TEXTURE//gradation100.jpg");
	//}

#ifdef _DEBUG
	if (m_pInputKeyboard->GetTrigger(DIK_F5) == true && GetMode() != CScene::MODE_TESTSCENE)
	{
		m_pFade->Set(CScene::MODE_TESTSCENE, COLOR_BLACK);
	}
#endif

	if (m_nScore < 0)
	{
		m_nScore = 0;
	}

	CDebugProc::Print("Score : %d\n", m_nScore);

	// ランキング機能の仮置き
	RankingTest();
}

//=============================================================================
// 描画処理
//=============================================================================
void CManager::Draw(void)
{
	// レンダラーの描画処理
	if (m_pRenderer != nullptr)
	{
		m_pRenderer->Draw();
	}
}

//=============================================================================
// マネージャーの取得
//=============================================================================
CManager* CManager::GetInstance(void)
{
	// 最初に呼び出されたら実体が生まれる
	static CManager manager;
	return &manager;
}

//=============================================================================
// モードの設定
//=============================================================================
void CManager::SetMode(CScene::MODE mode)
{
	// サウンドの停止
	m_pSound->Stop();

	// 現在のモードの破棄
	if (m_pScene != nullptr)
	{
		// 終了処理
		m_pScene->Uninit();
		m_pScene = nullptr;
	}

	// すべてのオブジェクトの破棄
	CObject::ReleaseAll();

	// 新しいモードの生成
	m_pScene = CScene::Create(mode);
}

//=============================================================================
// モードの取得
//=============================================================================
CScene::MODE CManager::GetMode(void)
{
	CScene::MODE mode = m_pScene->GetMode();

	return mode;
}

//=============================================================================
// ランキング実験用
//=============================================================================
void CManager::RankingTest(void)
{
	int nRecvByte = 0;

	if (m_pInputKeyboard->GetTrigger(DIK_RETURN) == true && m_pInputKeyboard->GetPress(DIK_LCONTROL) == true)
	{// 登録
		m_pTcpClient->Init();

		// サーバーへの接続
		if (m_pTcpClient->Connect("127.0.0.1", PORTID) == false)
		{
			return;
		}

		unsigned char* pRecvData = nullptr;
		pRecvData = new unsigned char[MAX_RECVDATA];
		int nRank = -1;

		int nScore = m_pScore->Get();

		nScore = htonl(nScore);

		memset(pRecvData, (unsigned char)COMMAND_TYPE_SET_RANKING, sizeof(char));
		memcpy(&pRecvData[sizeof(char)], &nScore, sizeof(int));

		// データ送信
		nRecvByte = m_pTcpClient->Send(pRecvData, MAX_RECVDATA);

		// データ受信
		m_pTcpClient->Recv(&nRank);

		nRank = ntohl(nRank);

		if (pRecvData != nullptr)
		{// 送信用変数を使用していたら開放
			delete[] pRecvData;
			pRecvData = nullptr;
		}

		m_pTcpClient->Uninit();
	}

	if (m_pInputKeyboard->GetTrigger(DIK_RETURN) == true && m_pInputKeyboard->GetPress(DIK_LSHIFT) == true)
	{// 取得
		m_pTcpClient->Init();

		// サーバーへの接続
		if (m_pTcpClient->Connect("127.0.0.1", PORTID) == false)
		{
			return;
		}

		unsigned char cRecvData = COMMAND_TYPE_GET_RANKING;

		// データ送信
		nRecvByte = m_pTcpClient->Send(&cRecvData);

		int aRankingData[MAX_RANK];

		// データ受信
		m_pTcpClient->Recv(&aRankingData);

		for (int nCntRank = 0; nCntRank < MAX_RANK; nCntRank++)
		{
			aRankingData[nCntRank] = ntohl(aRankingData[nCntRank]);
			CScore::Create(D3DXVECTOR3(1180.0f, 35.0f * (nCntRank + 1), 0.0f), COLOR_WHITE, 35.0f, 70.0f, aRankingData[nCntRank]);
		}

		m_pTcpClient->Uninit();
	}
}