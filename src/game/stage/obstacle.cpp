//=============================================================================
//
//	障害物クラス [obstacle.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "game/stage/obstacle.h"
#include "core/manager.h"
#include "physics/physics_util.h"
#include "core/renderer.h"
#include "core/texture.h"
#include "object/object.h"
#include "resource/model.h"

//=============================================================================
// 生成
//=============================================================================
CObstacle* CObstacle::Create(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	D3DXMATRIX* pMtxParent,
	const char* pModelFile)
{
	// 最大チェック
	if (GetNumAll() >= MAX_OBJECT)
	{// これ以上生成できなければ
		// nullptrを返し終了
		return nullptr;
	}

	// ローカル変数宣言
	CObstacle* pObstacle = nullptr;		// ポインタ保存用

	// ギミックのインスタンス生成
	pObstacle = new CObstacle;

	// 初期化処理
	pObstacle->Init(pos, rot, pMtxParent, pModelFile);

	// 生成したオブジェクトのポインタを返す
	return pObstacle;
}

//=============================================================================
// コンストラクタ
//=============================================================================
CObstacle::CObstacle(int nPriority) : CObject(nPriority)
{
	// 各メンバ変数クリア
	m_pRigid_Dynamic = nullptr;
	m_pModel = nullptr;
	m_pMtxParent = nullptr;
	m_offset = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
}

//=============================================================================
// デストラクタ
//=============================================================================
CObstacle::~CObstacle()
{

}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CObstacle::Init(void)
{
	return S_OK;
}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CObstacle::Init(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	D3DXMATRIX* pMtxParent,
	const char* pModelFile)
{
	// 各変数初期化
	m_offset = pos;
	m_rot = rot;
	m_pMtxParent = pMtxParent;

	// モデルの生成
	m_pModel = CModel::Create(D3DXVECTOR3(0.0f, 0.0f, 0.0f),
		D3DXVECTOR3(0.0f, 0.0f, 0.0f),
		pModelFile);

	// プログラムから動かす剛体を生成
	m_pRigid_Dynamic = PhysicsUtil::CreateKinematic(PhysicsUtil::MakePose(pos, rot));
	if (m_pRigid_Dynamic != nullptr)
	{
		PhysicsUtil::AttachBox(*m_pRigid_Dynamic, physx::PxVec3(150.0f, 150.0f, 150.0f), physx::PxTransform(physx::PxVec3(0.0f, -25.0f, 0.0f)));
	}

	SetType(TYPE_GIMMICK);

	return S_OK;
}

//=============================================================================
// 終了
//=============================================================================
void CObstacle::Uninit(void)
{
	// モデルの破棄
	if (m_pModel != nullptr)
	{
		m_pModel->Uninit();
		delete m_pModel;
		m_pModel = nullptr;
	}

	// 剛体の終了処理
	PhysicsUtil::ReleaseActor(m_pRigid_Dynamic);

	// 開放
	Release();
}

//=============================================================================
// 更新
//=============================================================================
void CObstacle::Update(void)
{
	// ローカル変数
	D3DXQUATERNION quat;
	D3DXVECTOR3 pos = INIT_D3DXVEC3, rot = INIT_D3DXVEC3;

	D3DXMATRIX mtxRot, mtxTrans;		// 計算用マトリックス

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_offset.x, m_offset.y, m_offset.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// 親マトリックスと掛け合わせる
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, m_pMtxParent);

	// 位置を合わせる
	D3DXVec3TransformCoord(&pos, &pos, &m_mtxWorld);

	// 回転行列からからクォータニオンを生成
	D3DXMatrixMultiply(&mtxRot, &mtxRot, m_pMtxParent);	// すでに計算した回転行列と親マトリックスを
	D3DXQuaternionRotationMatrix(&quat, &mtxRot);		// かけ合わせて、行列からクォータニオンへの変換

	// 剛体の姿勢を更新
	if (m_pRigid_Dynamic != nullptr)
	{
		m_pRigid_Dynamic->setKinematicTarget(physx::PxTransform(PhysicsUtil::ToPxVec3(pos), PhysicsUtil::ToPxQuat(quat)));
	}
}

//=============================================================================
// 描画
//=============================================================================
void CObstacle::Draw(void)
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
	D3DXMatrixTranslation(&mtxTrans, m_offset.x, m_offset.y, m_offset.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// 親マトリックスと掛け合わせる
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, m_pMtxParent);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	if (m_pModel != nullptr)
	{
		// 描画処理
		m_pModel->Draw();
	}
}