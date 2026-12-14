//=============================================================================
//
//	エフェクトウォールクラス [effect_wall.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

#ifndef _EFFECT_WALL_H_
#define _EFFECT_WALL_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object/object3D.h"

//*****************************************************************************
// エフェクトウォールクラス
//*****************************************************************************
class CEffectWall : public CObject3D
{
public:
	static CEffectWall* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXCOLOR col, const float fWidth, const float fHeight, const char* pTexFile);

	CEffectWall(int nPriority = 5);
	~CEffectWall() override;

	HRESULT Init(void) override;
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXCOLOR col, const float fWidth, const float fHeight, const char* pTexFile);
	void Uninit(void) override;
	void Update(void) override;
	void Draw(void) override;

private:
	D3DXVECTOR2 m_tex;			// テクスチャ
	D3DXCOLOR m_col;			// 色
};

#endif	// !_EFFECT_WALL_H_