//=============================================================================
//
//	バナークラス [banner.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "game/stage/banner.h"
#include "core/manager.h"
#include "physics/physics_util.h"
#include "core/texture.h"
#include "object/object.h"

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
	m_pRigid_Static = nullptr;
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
	// 動かない剛体を生成し、裏側に厚さ500の箱を付ける
	m_pRigid_Static = PhysicsUtil::CreateStatic(PhysicsUtil::MakePose(pos, rot));
	if (m_pRigid_Static != nullptr)
	{
		PhysicsUtil::AttachBox(*m_pRigid_Static, physx::PxVec3(fWidth, fHeight, 250.0f), physx::PxTransform(physx::PxVec3(0.0f, 0.0f, 250.0f)));
	}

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
	PhysicsUtil::ReleaseActor(m_pRigid_Static);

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