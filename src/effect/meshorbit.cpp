//=============================================================================
//
//	メッシュオービット処理 [meshorbit.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "core/main.h"
#include "core/manager.h"
#include "core/renderer.h"
#include "core/texture.h"
#include "effect/meshorbit.h"
#include "core/input.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************

//=============================================================================
// 生成
//=============================================================================
CMeshOrbit* CMeshOrbit::Create(D3DXMATRIX* pMtxParent, const char* pTexFile)
{
	// 最大チェック
	if (GetNumAll() >= MAX_OBJECT)
	{// これ以上生成できなければ
		// NULLを返し終了
		return NULL;
	}

	// ローカル変数宣言
	CMeshOrbit* pMeshRing = NULL;		// ポインタ保存用

	// 惑星のインスタンス生成
	pMeshRing = new CMeshOrbit;

	// 初期化処理
	pMeshRing->Init(pMtxParent, pTexFile);

	// 生成したオブジェクトのポインタを返す
	return pMeshRing;
}

//=============================================================================
// コンストラクタ
//=============================================================================
CMeshOrbit::CMeshOrbit(int nPriority) : CObject(nPriority)
{
	// メンバ変数クリア
	m_nIdxTexture = 0;
	m_pVtxBuff = nullptr;
	m_pIdxBuff = nullptr;
	m_pMtxParent = nullptr;
}

//=============================================================================
// デストラクタ
//=============================================================================
CMeshOrbit::~CMeshOrbit()
{

}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CMeshOrbit::Init(void)
{
	return S_OK;
}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CMeshOrbit::Init(D3DXMATRIX* pMtxParent, const char* pTexFile)
{
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// テクスチャインスタンスへのポインタを取得
	CTexture* pTexture = pManager->GetTextrue();

	m_pMtxParent = pMtxParent;

	m_aOffSet[0] = INIT_D3DXVEC3;
	m_aOffSet[1] = D3DXVECTOR3(m_aOffSet[0].x, m_aOffSet[0].y + 100.0f, m_aOffSet[0].z);

	D3DXVec3TransformCoord(&m_aPosPoint[0], &m_aOffSet[0], m_pMtxParent);
	D3DXVec3TransformCoord(&m_aPosPoint[1], &m_aOffSet[1], m_pMtxParent);

	for (int nCntVtx = 0; nCntVtx < MAX_VERTEX; nCntVtx += 2)
	{
		m_aPosPoint[nCntVtx] = m_aPosPoint[0];
		m_aPosPoint[nCntVtx + 1] = m_aPosPoint[1];
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * MAX_VERTEX,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,
		D3DPOOL_MANAGED,
		&m_pVtxBuff,
		nullptr);

	// 初期化
	VERTEX_3D* pVtx;			// 頂点情報へのポインタ

	// 頂点バッファをロックし,頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntVtx = 0; nCntVtx < MAX_VERTEX; nCntVtx += 2)
	{
		pVtx[0].pos = m_aPosPoint[nCntVtx];
		pVtx[1].pos = m_aPosPoint[nCntVtx + 1];

		pVtx[0].nor = D3DXVECTOR3(0.0f, 1.0f, 0.0f);
		pVtx[1].nor = D3DXVECTOR3(0.0f, 1.0f, 0.0f);

		pVtx[0].col = D3DXCOLOR(1.0f, 0.0f, 1.0f, 1.0f);
		pVtx[1].col = D3DXCOLOR(1.0f, 0.0f, 1.0f, 1.0f);

		pVtx[0].tex = D3DXVECTOR2(0.0f + (1.0f * nCntVtx), 0.0f);
		pVtx[1].tex = D3DXVECTOR2(0.0f + (1.0f * nCntVtx), 1.0f);

		pVtx += 2;
	}

	// 頂点バッファをアンロックする
	m_pVtxBuff->Unlock();

	// テクスチャの登録
	m_nIdxTexture = pTexture->Register(pTexFile);

	return S_OK;
}

//=============================================================================
// 終了
//=============================================================================
void CMeshOrbit::Uninit(void)
{
	// 頂点バッファの破棄
	if (m_pVtxBuff != nullptr)
	{
		m_pVtxBuff->Release();
		m_pVtxBuff = nullptr;
	}

	// インデックスバッファの破棄
	if (m_pIdxBuff != nullptr)
	{
		m_pIdxBuff->Release();
		m_pIdxBuff = nullptr;
	}

	// 解放
	Release();
}

//=============================================================================
// 更新
//=============================================================================
void CMeshOrbit::Update(void)
{

}

//=============================================================================
// 描画処理
//=============================================================================
void CMeshOrbit::Draw(void)
{
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// テクスチャインスタンスへのポインタを取得
	CTexture* pTexture = pManager->GetTextrue();

	for (int nCntVtx = 0; nCntVtx < MAX_VERTEX; nCntVtx += 2)
	{
		m_aPosPoint[MAX_VERTEX - nCntVtx - 1] = m_aPosPoint[MAX_VERTEX - nCntVtx - 3];
		m_aPosPoint[MAX_VERTEX - nCntVtx] = m_aPosPoint[MAX_VERTEX - nCntVtx - 2];
	}

	D3DXVec3TransformCoord(&m_aPosPoint[0], &m_aOffSet[0], m_pMtxParent);
	D3DXVec3TransformCoord(&m_aPosPoint[1], &m_aOffSet[1], m_pMtxParent);

	VERTEX_3D* pVtx;			// 頂点情報へのポインタ

	// 頂点バッファをロックし,頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点情報設定
	for (int nCntVtx = 0; nCntVtx < MAX_VERTEX; nCntVtx++)
	{
		pVtx[nCntVtx].pos = m_aPosPoint[nCntVtx];
	}

	// 頂点バッファをアンロックする
	m_pVtxBuff->Unlock();

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuff, 0, sizeof(VERTEX_3D));

	// インデックスバッファをデータストリームに設定
	pDevice->SetIndices(m_pIdxBuff);

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_3D);

	// テクスチャの設定
	pDevice->SetTexture(0, pTexture->GetAddress(m_nIdxTexture));

	// ワイヤーフレーム化
	//pDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);

	// カリングの無効
	pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	// αブレンディングを加算合成して設定
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);

	// ポリゴンの描画
	pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, MAX_VERTEX - 2);

	// αブレンディングを戻す
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	// ワイヤーフレーム解除
	pDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);

	// カリングの有効
	pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
}