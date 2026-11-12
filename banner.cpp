//=============================================================================
//
//	バナークラス [banner.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "banner.h"
#include "manager.h"
#include "texture.h"
#include "object.h"

//=============================================================================
// 生成
//=============================================================================
CBanner* CBanner::Create(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const float fWidth,
	const float fHeight,
	const char* pFileName)
{
	// 最大チェック
	if (GetNumAll() >= MAX_OBJECT)
	{// これ以上生成できなければ
		// NULLを返し終了
		return NULL;
	}

	// ローカル変数宣言
	CBanner* pField = NULL;		// ポインタ保存用

	// 惑星のインスタンス生成
	pField = new CBanner;

	// 初期化処理
	pField->Init(pos, rot, fWidth, fHeight, pFileName);

	// 生成したオブジェクトのポインタを返す
	return pField;
}

//=============================================================================
// コンストラクタ
//=============================================================================
CBanner::CBanner(int nPriority) : CObject3D(nPriority)
{
	// メンバ変数クリア
	m_pRigid_Dynamic = nullptr;
	m_pBox_Shape = nullptr;
}

//=============================================================================
// デストラクタ
//=============================================================================
CBanner::~CBanner()
{

}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CBanner::Init(void)
{
	return S_OK;
}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CBanner::Init(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const float fWidth,
	const float fHeight,
	const char* pTexFile)
{
	// マネージャーの取得
	CManager* pManager = CManager::GetInstance();

	// 物理エンジン取得
	physx::PxPhysics* pPhysics = pManager->GetPhysics();
	physx::PxScene* pPxScene = pManager->GetPxScene();

	m_pRigid_Dynamic = pPhysics->createRigidDynamic(physx::PxTransform(physx::PxIdentity));
	m_pBox_Shape = pPhysics->createShape(physx::PxBoxGeometry(fWidth, fHeight, 250.0f),
		*pPhysics->createMaterial(0.5f, 0.5f, 0.5f));

	physx::PxTransform Localpose = physx::PxTransform(physx::PxIdentity);
	Localpose.p.z = 250.0f;

	// 形状を紐づけ
	m_pBox_Shape->setLocalPose(Localpose);
	m_pRigid_Dynamic->attachShape(*m_pBox_Shape);

	physx::PxVec3 Position = physx::PxVec3(pos.x, pos.y, pos.z);

	D3DXQUATERNION quat;
	D3DXQuaternionRotationYawPitchRoll(&quat, rot.y, rot.x, rot.z);

	physx::PxQuat Quat = physx::PxQuat(quat.x, quat.y, quat.z, quat.w);
	physx::PxTransform pose = physx::PxTransform(Position, Quat);

	// キネマティック化
	m_pRigid_Dynamic->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, true);

	// 剛体を空間に追加
	pPxScene->addActor(*m_pRigid_Dynamic);
	m_pRigid_Dynamic->setKinematicTarget(pose);
	m_pRigid_Dynamic->setGlobalPose(pose);

	// 各種値設定
	CObject3D::Init(pos, rot, fWidth, fHeight, 0.0f, pTexFile);

	SetType(TYPE::TYPE_WALL);

	return S_OK;
}

//=============================================================================
// 終了
//=============================================================================
void CBanner::Uninit(void)
{
	// 剛体の終了処理
	m_pBox_Shape->release();
	m_pRigid_Dynamic->release();

	// 終了処理
	CObject3D::Uninit();
}

//=============================================================================
// 更新
//=============================================================================
void CBanner::Update(void)
{
	// 更新処理
	CObject3D::Update();
}

//=============================================================================
// 描画
//=============================================================================
void CBanner::Draw(void)
{
	// 描画処理
	CObject3D::Draw();
}