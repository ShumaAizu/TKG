//=============================================================================
//
//	グラスクラス [grass.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

#ifndef _GRASS_H_
#define _GRASS_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object/object.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************

//*****************************************************************************
// グラスクラスの定義
//*****************************************************************************
class CGrass : public CObject
{
public:
	static CGrass* Create(void);
	static CGrass* Create(const char* pFileName);
	static CGrass* Create(const D3DXVECTOR3 pos, const float fRadius, const char* pFileName);

	CGrass(int nPriority = 5);
	~CGrass() override;

	HRESULT Init(void) override;
	HRESULT Init(const char*pFileName);
	HRESULT Init(const D3DXVECTOR3 pos, const float fRadius, const char* pFileName);
	void Uninit(void) override;
	void Update(void) override;
	void Draw(void) override;

	void SetPosition(const D3DXVECTOR3 pos);
	D3DXVECTOR3 GetPosition(void);
	void SetRotation(const D3DXVECTOR3 rot);
	D3DXVECTOR3 GetRotation(void);
	void SetSize(const float fWidth, const float fHeight);
	D3DXVECTOR2 GetSize(void);
	void SetColor(const D3DXCOLOR col);

	float GetRadius(void) const { return m_fRadius; }

private:
	int m_nIdxTexture;					// テクスチャのインデックス
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff;	// 頂点バッファへのポインタ
	D3DXMATRIX m_mtxWorld;				// ワールドマトリックス
	D3DXVECTOR3 m_pos;					// 位置
	D3DXVECTOR3 m_rot;					// 向き
	D3DXVECTOR3 m_move;					// 移動量
	D3DXCOLOR m_col;					// 色
	float m_fRadius;					// 半径
};

#endif