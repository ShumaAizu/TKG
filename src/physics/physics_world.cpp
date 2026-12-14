//=============================================================================
//
//	物理ワールドクラス [physics_world.cpp]
//	Author : SHUMA AIZU
//
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "physics/physics_world.h"

//*****************************************************************************
// 定数定義
//*****************************************************************************
namespace
{
	// 世界の大きさの目安 (1単位 = 1cm として扱う)
	constexpr float TOLERANCE_LENGTH = 100.0f;		// 一般的な物体の大きさ
	constexpr float TOLERANCE_SPEED = 1000.0f;		// 一般的な物体の速さ

	// 重力
	// 以前は「重力 -9 を1フレームあたり0.8秒ぶん進める」設定だったため、
	// 実時間に直すと 9 * (0.8 * 60)^2 = 20736 の重力で落ちていた。落ち方を変えないよう同じ値にしている
	constexpr float GRAVITY = -20736.0f;

	constexpr int MAX_SUBSTEPS = 4;					// 1フレームで追いつく最大ステップ数 (処理落ち時の暴走防止)
	constexpr unsigned int NUM_WORKER_THREADS = 2;	// シミュレーションに使うスレッド数

	constexpr float DEFAULT_STATIC_FRICTION = 0.5f;		// 標準マテリアルの静止摩擦係数
	constexpr float DEFAULT_DYNAMIC_FRICTION = 0.5f;	// 標準マテリアルの動摩擦係数
	constexpr float DEFAULT_RESTITUTION = 0.5f;			// 標準マテリアルの反発係数

	//=========================================================================
	// 衝突フィルター
	// 標準の衝突に加えて CCD(連続衝突判定) の接触を有効にする
	//=========================================================================
	physx::PxFilterFlags SimulationFilterShader(
		physx::PxFilterObjectAttributes attributes0, physx::PxFilterData filterData0,
		physx::PxFilterObjectAttributes attributes1, physx::PxFilterData filterData1,
		physx::PxPairFlags& pairFlags, const void* constantBlock, physx::PxU32 constantBlockSize)
	{
		PX_UNUSED(filterData0);
		PX_UNUSED(filterData1);
		PX_UNUSED(constantBlock);
		PX_UNUSED(constantBlockSize);

		if (physx::PxFilterObjectIsTrigger(attributes0) || physx::PxFilterObjectIsTrigger(attributes1))
		{// トリガー同士・トリガーとの組み合わせ
			pairFlags = physx::PxPairFlag::eTRIGGER_DEFAULT;
			return physx::PxFilterFlag::eDEFAULT;
		}

		pairFlags = physx::PxPairFlag::eCONTACT_DEFAULT | physx::PxPairFlag::eDETECT_CCD_CONTACT;
		return physx::PxFilterFlag::eDEFAULT;
	}
}

//=============================================================================
// コンストラクタ
//=============================================================================
CPhysicsWorld::CPhysicsWorld()
{
	m_pFoundation = nullptr;
	m_pPhysics = nullptr;
	m_pDispatcher = nullptr;
	m_pScene = nullptr;
	m_pPvd = nullptr;
	m_pDefaultMaterial = nullptr;
	m_isExtensionsInit = false;
	m_fAccumulator = 0.0f;
}

//=============================================================================
// デストラクタ
//=============================================================================
CPhysicsWorld::~CPhysicsWorld()
{

}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CPhysicsWorld::Init(void)
{
	// Foundationのインスタンス化
	m_pFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, m_allocator, m_errorCallback);
	if (m_pFoundation == nullptr)
	{
		return E_FAIL;
	}

#ifdef _DEBUG
	// PVDと接続する (PVDのデフォルトポートは5425)
	m_pPvd = physx::PxCreatePvd(*m_pFoundation);
	if (m_pPvd != nullptr)
	{
		physx::PxPvdTransport* pTransport = physx::PxDefaultPvdSocketTransportCreate("127.0.0.1", 5425, 10);
		if (pTransport != nullptr)
		{
			m_pPvd->connect(*pTransport, physx::PxPvdInstrumentationFlag::eALL);
		}
	}
#endif

	// 世界の大きさの目安を設定
	physx::PxTolerancesScale scale;
	scale.length = TOLERANCE_LENGTH;
	scale.speed = TOLERANCE_SPEED;

	// Physicsのインスタンス化
	m_pPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *m_pFoundation, scale, true, m_pPvd);
	if (m_pPhysics == nullptr)
	{
		return E_FAIL;
	}

	// 拡張機能の初期化
	if (!PxInitExtensions(*m_pPhysics, m_pPvd))
	{
		return E_FAIL;
	}
	m_isExtensionsInit = true;

	// 処理に使うスレッドを生成
	m_pDispatcher = physx::PxDefaultCpuDispatcherCreate(NUM_WORKER_THREADS);
	if (m_pDispatcher == nullptr)
	{
		return E_FAIL;
	}

	// 空間の設定
	physx::PxSceneDesc sceneDesc(m_pPhysics->getTolerancesScale());
	sceneDesc.gravity = physx::PxVec3(0.0f, GRAVITY, 0.0f);
	sceneDesc.filterShader = SimulationFilterShader;
	sceneDesc.cpuDispatcher = m_pDispatcher;
	sceneDesc.flags |= physx::PxSceneFlag::eENABLE_CCD;

	// 空間のインスタンス化
	m_pScene = m_pPhysics->createScene(sceneDesc);
	if (m_pScene == nullptr)
	{
		return E_FAIL;
	}

	// PVDの表示設定
	physx::PxPvdSceneClient* pPvdClient = m_pScene->getScenePvdClient();
	if (pPvdClient != nullptr)
	{
		pPvdClient->setScenePvdFlag(physx::PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true);
		pPvdClient->setScenePvdFlag(physx::PxPvdSceneFlag::eTRANSMIT_CONTACTS, true);
		pPvdClient->setScenePvdFlag(physx::PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true);
	}

	// 共有マテリアルの生成
	m_pDefaultMaterial = m_pPhysics->createMaterial(DEFAULT_STATIC_FRICTION, DEFAULT_DYNAMIC_FRICTION, DEFAULT_RESTITUTION);
	if (m_pDefaultMaterial == nullptr)
	{
		return E_FAIL;
	}

	return S_OK;
}

//=============================================================================
// 終了 (公式サンプルと同じ順で解放する)
//=============================================================================
void CPhysicsWorld::Uninit(void)
{
	if (m_pScene != nullptr)
	{
		m_pScene->release();
		m_pScene = nullptr;
	}

	if (m_pDispatcher != nullptr)
	{
		m_pDispatcher->release();
		m_pDispatcher = nullptr;
	}

	if (m_pDefaultMaterial != nullptr)
	{
		m_pDefaultMaterial->release();
		m_pDefaultMaterial = nullptr;
	}

	if (m_isExtensionsInit)
	{
		PxCloseExtensions();
		m_isExtensionsInit = false;
	}

	if (m_pPhysics != nullptr)
	{
		m_pPhysics->release();
		m_pPhysics = nullptr;
	}

	if (m_pPvd != nullptr)
	{
		physx::PxPvdTransport* pTransport = m_pPvd->getTransport();
		m_pPvd->disconnect();
		m_pPvd->release();
		m_pPvd = nullptr;

		if (pTransport != nullptr)
		{
			pTransport->release();
		}
	}

	if (m_pFoundation != nullptr)
	{
		m_pFoundation->release();
		m_pFoundation = nullptr;
	}
}

//=============================================================================
// 更新 (経過時間を固定ステップに分けてシミュレーションする)
//=============================================================================
void CPhysicsWorld::Update(const float fDeltaTime)
{
	if (m_pScene == nullptr)
	{
		return;
	}

	m_fAccumulator += fDeltaTime;

	int nNumSteps = 0;
	while (m_fAccumulator >= FIXED_STEP && nNumSteps < MAX_SUBSTEPS)
	{
		m_pScene->simulate(FIXED_STEP);
		m_pScene->fetchResults(true);

		m_fAccumulator -= FIXED_STEP;
		nNumSteps++;
	}

	if (nNumSteps >= MAX_SUBSTEPS)
	{// 追いつけなかった分は捨てる (処理落ちが続いても固まらないように)
		m_fAccumulator = 0.0f;
	}
}
