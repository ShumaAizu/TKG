//=============================================================================
//
//	エフェクトシリンダークラス [effect_cylinder.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "effect/effect_cylinder.h"
#include "core/manager.h"
#include "core/renderer.h"
#include "core/texture.h"
#include "core/debugproc.h"
#include "scene/game.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define	NUM_LID				(2)			// 蓋の数
#define SPLIT				(16)		// 分割数
#define TEXTURE_MOVE		(0.001f)	// テクスチャの移動速度

//=============================================================================
// 生成
//=============================================================================
CEffectCylinder* CEffectCylinder::Create(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const D3DXCOLOR col,
	const float fRadius,
	const float fHeight,
	const int nSplitWidth,
	const int nSplitHeight,
	const char* pTexFile)
{
	// 最大チェック
	if (GetNumAll() >= MAX_OBJECT)
	{// これ以上生成できなければ
		// NULLを返し終了
		return NULL;
	}

	// ローカル変数宣言
	CEffectCylinder* pEffectCylinder = NULL;		// ポインタ保存用

	// 惑星のインスタンス生成
	pEffectCylinder = new CEffectCylinder;

	// 初期化処理
	pEffectCylinder->Init(pos, rot, col, fRadius, fHeight, nSplitWidth, nSplitHeight, pTexFile);

	// 生成したオブジェクトのポインタを返す
	return pEffectCylinder;
}

//=============================================================================
// コンストラクタ
//=============================================================================
CEffectCylinder::CEffectCylinder(int nPriority) : CObject(nPriority)
{
	// メンバ変数クリア
	m_nIdxTexture = 0;
	m_pVtxBuff = nullptr;
	m_pIdxBuff = nullptr;
	m_pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_fRadius = 0.0f;
	m_fHeight = 0.0f;
}

//=============================================================================
// デストラクタ
//=============================================================================
CEffectCylinder::~CEffectCylinder()
{

}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CEffectCylinder::Init(void)
{
	return S_OK;
}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CEffectCylinder::Init(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const D3DXCOLOR col,
	const float fRadius,
	const float fHeight,
	const int nSplitWidth,
	const int nSplitHeight,
	const char* pTexFile)
{
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// テクスチャインスタンスへのポインタを取得
	CTexture* pTexture = pManager->GetTextrue();

	m_pVtxBuff = nullptr;
	m_pIdxBuff = nullptr;
	m_pos = pos;
	m_rot = rot;
	m_col = col;
	m_fRadius = fRadius;
	m_fHeight = fHeight;
	m_nSplitWidth = nSplitWidth;
	m_nSplitHeight = nSplitHeight;
	m_fAngle = ((float)(rand() % 629 - 314) / 100);

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * m_nSplitWidth * m_nSplitHeight,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,
		D3DPOOL_MANAGED,
		&m_pVtxBuff,
		NULL);

	float fRotation = D3DX_PI / (m_nSplitWidth - 1);

	// 初期化
	VERTEX_3D* pVtx;			// 頂点情報へのポインタ

	// 頂点バッファをロックし,頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntHeight = 0; nCntHeight < m_nSplitHeight; nCntHeight++)
	{
		float fRot = -D3DX_PI;
		D3DXVECTOR3 vecDir;

		for (int nCntVtxWidht = 0; nCntVtxWidht < m_nSplitWidth; nCntVtxWidht++)
		{
			// 頂点座標の設定
			pVtx[nCntVtxWidht].pos = D3DXVECTOR3(sinf(fRot) * m_fRadius, -m_fHeight * nCntHeight, cosf(fRot) * m_fRadius);

			// 法線ベクトルの設定
			vecDir = D3DXVECTOR3(pVtx[nCntVtxWidht].pos.x, 0.0f, pVtx[nCntVtxWidht].pos.z);
			D3DXVec3Normalize(&vecDir, &vecDir);
			pVtx[nCntVtxWidht].nor = vecDir;

			// 頂点カラーの設定
			pVtx[nCntVtxWidht].col = m_col;

			// テクスチャ座標の設定
			pVtx[nCntVtxWidht].tex = D3DXVECTOR2(0.25f * nCntVtxWidht, -0.49f * nCntHeight);

			// 角度を加算
			fRot -= fRotation * 2;
		}

		// ポインタを進める
		pVtx += m_nSplitWidth;
	}

	// 頂点バッファをアンロックする
	m_pVtxBuff->Unlock();

	// インデックスバッファの設定
	pDevice->CreateIndexBuffer(sizeof(WORD) * (m_nSplitWidth * 2 * (m_nSplitHeight - 1) + ((m_nSplitHeight - 2) * 2)),
		D3DUSAGE_WRITEONLY,
		D3DFMT_INDEX16,
		D3DPOOL_MANAGED,
		&m_pIdxBuff,
		nullptr);

	WORD* pIdx;		// インデックス情報へのポインタ

	// インデックスバッファをロックし、頂点情報へのポインタを取得
	m_pIdxBuff->Lock(0, 0, (void**)&pIdx, 0);

	for (int nCntIdxHeigth = 0; nCntIdxHeigth < m_nSplitHeight - 1; nCntIdxHeigth++)
	{
		for (int nCntIdxWidht = 0; nCntIdxWidht < m_nSplitWidth; nCntIdxWidht++)
		{
			if (nCntIdxHeigth != 0 && nCntIdxWidht == 0)
			{// 高さが最初の行以外かつ幅が最初の行
				pIdx[0] = (m_nSplitWidth * (nCntIdxHeigth + 1)) + nCntIdxWidht;

				pIdx++;
			}

			pIdx[0] = (m_nSplitWidth * (nCntIdxHeigth + 1)) + nCntIdxWidht;
			pIdx[1] = m_nSplitWidth * nCntIdxHeigth + nCntIdxWidht;

			pIdx += 2;

			if (nCntIdxHeigth != m_nSplitHeight - 2 && nCntIdxWidht == m_nSplitWidth - 1)
			{// 高さが最後の行以外かつ幅が最後の行
				pIdx[0] = m_nSplitWidth * nCntIdxHeigth + nCntIdxWidht;

				pIdx++;
			}
		}
	}

	// インデックスバッファをアンロックする
	m_pIdxBuff->Unlock();

	m_nIdxTexture = pTexture->Register(pTexFile);

	return S_OK;
}

//=============================================================================
// 終了
//=============================================================================
void CEffectCylinder::Uninit(void)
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

	// 開放
	Release();
}

//=============================================================================
// 更新
//=============================================================================
void CEffectCylinder::Update(void)
{
	VERTEX_3D* pVtx;			// 頂点情報へのポインタ

	m_fAngle += 0.025f;
	m_rot.y += -0.0005f;
	m_fAngle = AngleNormalize(m_fAngle);
	m_rot.y = AngleNormalize(m_rot.y);

	float fRotation = D3DX_PI / (m_nSplitWidth - 1);

	// 頂点バッファをロックし,頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntHeight = 0; nCntHeight < m_nSplitHeight; nCntHeight++)
	{
		float fRot = -D3DX_PI;
		D3DXVECTOR3 vecDir;

		for (int nCntVtxWidht = 0; nCntVtxWidht < m_nSplitWidth; nCntVtxWidht++)
		{
			// 頂点座標の設定
			pVtx[nCntVtxWidht].pos = D3DXVECTOR3(sinf(fRot) * (m_fRadius - (50.0f * nCntHeight)), -m_fHeight * nCntHeight, cosf(fRot) * (m_fRadius - (50.0f * nCntHeight)));

			if (nCntHeight == 0)
			{
				pVtx[nCntVtxWidht].pos.y = pVtx[nCntVtxWidht].pos.y + sinf(AngleNormalize(m_fAngle + (nCntVtxWidht * (fRotation * 8)))) * 50.0f;
			}

			// 法線ベクトルの設定
			vecDir = D3DXVECTOR3(pVtx[nCntVtxWidht].pos.x, 0.0f, pVtx[nCntVtxWidht].pos.z);
			D3DXVec3Normalize(&vecDir, &vecDir);
			pVtx[nCntVtxWidht].nor = vecDir;

			// 頂点カラーの設定
			pVtx[nCntVtxWidht].col = m_col;

			// テクスチャ座標の設定
			pVtx[nCntVtxWidht].tex = D3DXVECTOR2(0.25f * nCntVtxWidht, 0.5f * nCntHeight);

			// 角度を加算
			fRot += fRotation * 2;
		}

		// ポインタを進める
		pVtx += m_nSplitWidth;
	}

	// 頂点バッファをアンロックする
	m_pVtxBuff->Unlock();
}

//=============================================================================
// 描画
//=============================================================================
void CEffectCylinder::Draw(void)
{
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();
	CTexture* pTexture = pManager->GetTextrue();

	D3DXMATRIX mtxRot, mtxTrans;				// 計算用マトリックス

	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);		// ライトを無効にする

	// αブレンディングを加算合成して設定
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);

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

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuff, 0, sizeof(VERTEX_3D));

	// インデックスバッファをデータストリームに設定
	pDevice->SetIndices(m_pIdxBuff);

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_3D);

	// テクスチャの設定
	pDevice->SetTexture(0, pTexture->GetAddress(m_nIdxTexture));
	
	// オーラの描画
	pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP,
		0,
		0,
		m_nSplitWidth * m_nSplitHeight,
		0,
		((m_nSplitWidth - 1) * (m_nSplitHeight - 1) * 2) + ((m_nSplitHeight - 2) * 4));

	// αブレンディングを戻す
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);		// ライトを有効にする
}