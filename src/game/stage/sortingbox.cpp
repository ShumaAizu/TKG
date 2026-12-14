//=============================================================================
//
//	仕分け箱クラス [sortingbox.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "game/stage/sortingbox.h"
#include "core/manager.h"
#include "physics/physics_util.h"
#include "core/renderer.h"
#include "core/texture.h"
#include "object/object.h"
#include "resource/model.h"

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
	m_pRigid_Dynamic = nullptr;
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

	// プログラムから動かす剛体を、最初から正しい姿勢で生成
	m_pRigid_Dynamic = PhysicsUtil::CreateKinematic(PhysicsUtil::MakePose(m_pos, m_rot));

	// 箱の各面の当たり判定を追加
	AddCollisionBox(D3DXVECTOR3(0.0f, 50.0f, -925.0f), INIT_D3DXVEC3, D3DXVECTOR3(2500.0f, 50.0f, 1925.0f));
	AddCollisionBox(D3DXVECTOR3(0.0f, 495.0f, -2150.0f), D3DXVECTOR3(D3DX_PI * 0.15f, 0.0f, 0.0f), D3DXVECTOR3(2500.0f, 50.0f, 750.0f));
	AddCollisionBox(D3DXVECTOR3(0.0f, 1350.0f, 950.0f), INIT_D3DXVEC3, D3DXVECTOR3(2500.0f, 1250.0f, 50.0f));
	AddCollisionBox(D3DXVECTOR3(0.0f, 465.0f, -2800.0f), INIT_D3DXVEC3, D3DXVECTOR3(2500.0f, 350.0f, 50.0f));
	AddCollisionBox(D3DXVECTOR3(2550.0f, 1350.0f, -925.0f), INIT_D3DXVEC3, D3DXVECTOR3(50.0f, 1250.0f, 1925.0f));
	AddCollisionBox(D3DXVECTOR3(-2550.0f, 1350.0f, -925.0f), INIT_D3DXVEC3, D3DXVECTOR3(50.0f, 1250.0f, 1925.0f));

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

	// 剛体の終了処理 (形状も一緒に解放される)
	PhysicsUtil::ReleaseActor(m_pRigid_Dynamic);

	// 開放
	Release();
}

//=============================================================================
// 更新
//=============================================================================
void CSortingBox::Update(void)
{
	// 剛体の姿勢を更新
	if (m_pRigid_Dynamic != nullptr)
	{
		m_pRigid_Dynamic->setKinematicTarget(PhysicsUtil::MakePose(m_pos, m_rot));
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
// 当たり判定の箱を追加
//=============================================================================
void CSortingBox::AddCollisionBox(const D3DXVECTOR3 offsetPos, const D3DXVECTOR3 offsetRot, const D3DXVECTOR3 size)
{
	if (m_pRigid_Dynamic == nullptr)
	{
		return;
	}

	// 箱の中心からのずれを形状のローカル姿勢にする
	PhysicsUtil::AttachBox(*m_pRigid_Dynamic, PhysicsUtil::ToPxVec3(size), PhysicsUtil::MakePose(offsetPos, offsetRot));
}