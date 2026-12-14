//=============================================================================
//
//	エフェクトウォールクラス [effect_wall.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "effect/effect_wall.h"
#include "core/manager.h"
#include "core/renderer.h"
#include "core/texture.h"
#include "object/object.h"

//=============================================================================
// 生成
//=============================================================================
CEffectWall* CEffectWall::Create(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot, 
	const D3DXCOLOR col,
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
	CEffectWall* pEffectWall = NULL;		// ポインタ保存用

	// エフェクトウォールのインスタンス生成
	pEffectWall = new CEffectWall;

	// 初期化処理
	pEffectWall->Init(pos, rot, col, fWidth, fHeight, pFileName);

	// 生成したオブジェクトのポインタを返す
	return pEffectWall;
}

//=============================================================================
// コンストラクタ
//=============================================================================
CEffectWall::CEffectWall(int nPriority) : CObject3D(nPriority)
{
	// メンバ変数クリア
	m_tex = D3DXVECTOR2(0.0f, 0.0f);
	m_col = D3DXCOLOR(0.0f, 0.0f, 0.0f, 0.0f);
}

//=============================================================================
// デストラクタ
//=============================================================================
CEffectWall::~CEffectWall()
{

}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CEffectWall::Init(void)
{
	return S_OK;
}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CEffectWall::Init(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const D3DXCOLOR col,
	const float fWidth,
	const float fHeight,
	const char* pTexFile)
{
	// 各種値設定
	m_col = col;
	CObject3D::Init(pos, rot, fWidth, fHeight, 0.0f, pTexFile);

	SetType(TYPE::TYPE_WALL);
	SetColor(m_col);

	return S_OK;
}

//=============================================================================
// 終了
//=============================================================================
void CEffectWall::Uninit(void)
{
	// 終了処理
	CObject3D::Uninit();
}

//=============================================================================
// 更新
//=============================================================================
void CEffectWall::Update(void)
{
	m_tex.y += 0.0025f;

	SetUV(m_tex, D3DXVECTOR2(m_tex.x + 1.0f, m_tex.y + 1.0f));

	// 更新処理
	CObject3D::Update();
}

//=============================================================================
// 描画
//=============================================================================
void CEffectWall::Draw(void)
{
	// 必要リソース取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// カリングなし
	pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	//pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);		// ライトを無効にする

	// αブレンディングを加算合成して設定
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);

	// 描画処理
	CObject3D::Draw();

	// αブレンディングを戻す
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	//pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);		// ライトを有効にする

	// カリングあり
	pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
}