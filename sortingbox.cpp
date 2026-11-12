//=============================================================================
//
//	仕分け箱クラス [sortingbox.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "sortingbox.h"
#include "manager.h"
#include "renderer.h"
#include "texture.h"
#include "object.h"
#include "model.h"

//=============================================================================
// 生成
//=============================================================================
CSortingBox* CSortingBox::Create(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const COLOR_TYPE type)
{
	// 最大チェック
	if (GetNumAll() >= MAX_OBJECT)
	{// これ以上生成できなければ
		// nullptrを返し終了
		return nullptr;
	}

	// ローカル変数宣言
	CSortingBox* pSortingBox = nullptr;		// ポインタ保存用

	// ギミックのインスタンス生成
	pSortingBox = new CSortingBox;

	// 初期化処理
	pSortingBox->Init(pos, rot, type);

	// 生成したオブジェクトのポインタを返す
	return pSortingBox;
}

//=============================================================================
// コンストラクタ
//=============================================================================
CSortingBox::CSortingBox(int nPriority) : CObject(nPriority)
{
	// 各メンバ変数クリア
	m_pModel = nullptr;
	m_pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
}

//=============================================================================
// デストラクタ
//=============================================================================
CSortingBox::~CSortingBox()
{

}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CSortingBox::Init(void)
{
	return S_OK;
}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CSortingBox::Init(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const COLOR_TYPE type)
{
	// 各変数初期化
	m_pos = pos;
	m_rot = rot;
	m_coltype = type;
	m_collisionOffset = D3DXVECTOR3(0.0f, 1250.0f, 0.0f);
	m_collisionSize = D3DXVECTOR3(2600.0f, 1500.0f, 2600.0f);

	// モデルの生成
	m_pModel = CModel::Create(D3DXVECTOR3(0.0f, 0.0f, 0.0f),
		D3DXVECTOR3(0.0f, 0.0f, 0.0f),
		"data//MODEL//sortingbox000.x");

	CreateRigidBox(D3DXVECTOR3(0.0f, 50.0f, -925.0f), INIT_D3DXVEC3, D3DXVECTOR3(2500.0f, 50.0f, 1925.0f));
	CreateRigidBox(D3DXVECTOR3(0.0f, 495.0f, -2150.0f), D3DXVECTOR3(D3DX_PI * 0.15f, 0.0f, 0.0f), D3DXVECTOR3(2500.0f, 50.0f, 750.0f));
	CreateRigidBox(D3DXVECTOR3(0.0f, 1350.0f, 950.0f), INIT_D3DXVEC3, D3DXVECTOR3(2500.0f, 1250.0f, 50.0f));
	CreateRigidBox(D3DXVECTOR3(0.0f, 465.0f, -2800.0f), INIT_D3DXVEC3, D3DXVECTOR3(2500.0f, 350.0f, 50.0f));
	CreateRigidBox(D3DXVECTOR3(2550.0f, 1350.0f, -925.0f), INIT_D3DXVEC3, D3DXVECTOR3(50.0f, 1250.0f, 1925.0f));
	CreateRigidBox(D3DXVECTOR3(-2550.0f, 1350.0f, -925.0f), INIT_D3DXVEC3, D3DXVECTOR3(50.0f, 1250.0f, 1925.0f));

	if (m_coltype == COLOR_TYPE_WHITE)
	{
		m_pModel->SetColor(COLOR_WHITE);
	}
	else if (m_coltype == COLOR_TYPE_RED)
	{
		m_pModel->SetColor(D3DXCOLOR(1.0f, 0.0f, 0.0f, 1.0f));
	}

	SetType(TYPE_SORTINGBOX);

	return S_OK;
}

//=============================================================================
// 終了
//=============================================================================
void CSortingBox::Uninit(void)
{
	// モデルの破棄
	if (m_pModel != nullptr)
	{
		m_pModel->Uninit();
		delete m_pModel;
		m_pModel = nullptr;
	}

	// 剛体の終了処理
	for (int nCntRigid = 0; nCntRigid < m_vpRigid_Dynamic.size(); nCntRigid++)
	{
		m_vpBox_Shape.at(nCntRigid)->release();
		m_vpRigid_Dynamic.at(nCntRigid)->release();
	}

	// 開放
	Release();
}

//=============================================================================
// 更新
//=============================================================================
void CSortingBox::Update(void)
{
	// 向きからクォータニオン生成
	D3DXQUATERNION quat;
	D3DXQuaternionRotationYawPitchRoll(&quat, m_rot.y, m_rot.x, m_rot.z);

	// 姿勢作成
	physx::PxVec3 Position = physx::PxVec3(m_pos.x, m_pos.y, m_pos.z);
	physx::PxQuat Quat = physx::PxQuat(quat.x, quat.y, quat.z, quat.w);
	physx::PxTransform pose = physx::PxTransform(Position, Quat);

	// 剛体の姿勢を更新
	for (int nCntRigid = 0; nCntRigid < m_vpRigid_Dynamic.size(); nCntRigid++)
	{
		m_vpRigid_Dynamic.at(nCntRigid)->setKinematicTarget(pose);
	}
}

//=============================================================================
// 描画
//=============================================================================
void CSortingBox::Draw(void)
{
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	D3DXMATRIX mtxRot, mtxTrans;		// 計算用マトリックス

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	if (m_pModel != nullptr)
	{
		// 描画処理
		m_pModel->Draw();
	}
}

//=============================================================================
// 剛体生成
//=============================================================================
void CSortingBox::CreateRigidBox(D3DXVECTOR3 offsetPos, D3DXVECTOR3 offsetRot, D3DXVECTOR3 size)
{
	// マネージャーの取得
	CManager* pManager = CManager::GetInstance();

	// 物理エンジン取得
	physx::PxPhysics* pPhysics = pManager->GetPhysics();
	physx::PxScene* pPxScene = pManager->GetPxScene();

	m_vpRigid_Dynamic.push_back(pPhysics->createRigidDynamic(physx::PxTransform(physx::PxIdentity)));
	m_vpBox_Shape.push_back(pPhysics->createShape(physx::PxBoxGeometry(size.x, size.y, size.z),
		*pPhysics->createMaterial(0.5f, 0.5f, 0.5f)));

	physx::PxVec3 Position = physx::PxVec3(offsetPos.x, offsetPos.y, offsetPos.z);

	D3DXQUATERNION quat;
	D3DXQuaternionRotationYawPitchRoll(&quat, offsetRot.y, offsetRot.x, offsetRot.z);

	physx::PxQuat Quat = physx::PxQuat(quat.x, quat.y, quat.z, quat.w);
	physx::PxTransform pose = physx::PxTransform(Position, Quat);

	//physx::PxTransform Localpose = physx::PxTransform(physx::PxIdentity);
	//Localpose.p = physx::PxVec3(offsetPos.x, offsetPos.y, offsetPos.z);

	// 形状を紐づけ
	m_vpBox_Shape.at(m_vpBox_Shape.size() - 1)->setLocalPose(pose);
	m_vpRigid_Dynamic.at(m_vpBox_Shape.size() - 1)->attachShape(*m_vpBox_Shape.at(m_vpBox_Shape.size() - 1));

	// キネマティック化
	m_vpRigid_Dynamic.at(m_vpBox_Shape.size() - 1)->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, true);

	// 剛体を空間に追加
	pPxScene->addActor(*m_vpRigid_Dynamic.at(m_vpBox_Shape.size() - 1));
	m_vpRigid_Dynamic.at(m_vpBox_Shape.size() - 1)->setGlobalPose(physx::PxTransform(physx::PxIdentity));
	m_vpRigid_Dynamic.at(m_vpBox_Shape.size() - 1)->setKinematicTarget(physx::PxTransform(physx::PxIdentity));
}