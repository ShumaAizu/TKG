//=============================================================================
//
//	メッシュオービット処理 [meshorbit.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _MESHORBIT_H_
#define _MESHORBIT_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object/object.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define MAX_VERTEX	(64)			// 頂点数の最大

//*****************************************************************************
// メッシュオービットクラス
//*****************************************************************************
class CMeshOrbit : public CObject
{
public:
	static CMeshOrbit* Create(D3DXMATRIX* pMtxParent, const char* pTexFile);

	CMeshOrbit(int nPriority = 6);
	virtual ~CMeshOrbit() override;

	virtual HRESULT Init(void);
	virtual HRESULT Init(D3DXMATRIX* pMtxParent, const char* pTexFile);
	virtual void Uninit(void) override;
	virtual void Update(void) override;
	virtual void Draw(void) override;

private:
	int m_nIdxTexture;						// テクスチャのインデックス
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff;		// 頂点バッファへのポインタ
	D3DXMATRIX* m_pMtxParent;				// 親マトリックスへのポインタ
	D3DXVECTOR3 m_aOffSet[2];				// 両端のオフセット
	D3DXCOLOR m_aCol[2];					// 両端の基準の色
	D3DXVECTOR3 m_aPosPoint[MAX_VERTEX];	// 計算後の頂点座標
	D3DXCOLOR m_aColPoint[MAX_VERTEX];		// 各頂点カラー
	LPDIRECT3DINDEXBUFFER9 m_pIdxBuff;		// インデックスバッファへのポインタ
	D3DXMATRIX m_mtxWorld;					// ワールドマトリックス
};

#endif