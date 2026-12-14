//=============================================================================
//
//	エフェクトシリンダークラス [effect_cylinder.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _EFFECT_CYLINDER_H_
#define _EFFECT_CYLINDER_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object/object.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define MESHCYLINDER_RADIUS			(300.0f)			// シリンダーの半径
#define MESHCYLINDER_HEIGHT			(300.0f)			// シリンダーの高さ

//*****************************************************************************
// オーラクラス
//*****************************************************************************
class CEffectCylinder : public CObject
{
public:
	static CEffectCylinder* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXCOLOR col, const float fRadius, const float fHeight, const int nSplitWidth, const int nSplitHeight, const char* pFileName);

	CEffectCylinder(int nPriority = 5);
	~CEffectCylinder() override;

	HRESULT Init(void) override;
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXCOLOR col, const float fRadius, const float fHeight, const int nSplitWidth, const int nSplitHeight, const char* pTexFile);
	void Uninit(void) override;
	void Update(void) override;
	void Draw(void) override;

private:
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff;			// 頂点バッファへのポインタ
	LPDIRECT3DINDEXBUFFER9 m_pIdxBuff;			// インデックスバッファへのポインタ
	D3DXVECTOR3 m_pos;							// 位置
	D3DXVECTOR3 m_rot;							// 向き
	D3DXCOLOR m_col;							// 色
	D3DXMATRIX m_mtxWorld;						// ワールドマトリックス
	int m_nIdxTexture;							// テクスチャへのインデックス
	int m_nSplitWidth;							// 横の分割数
	int m_nSplitHeight;							// 縦の分割数
	float m_fAngle;								// 角度
	float m_fHeight;							// 高さ
	float m_fRadius;							// 半径
	bool bUse;									// 使用状態
};

#endif