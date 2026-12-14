//=============================================================================
//
//	回転フィールドクラス [rotation_field.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _ROTATION_FIELD_H_
#define _ROTATION_FIELD_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "game/stage/field.h"

//*****************************************************************************
// フィールドクラス
//*****************************************************************************
class CRotationField : public CField
{
public:
	//*************************************************************************
	// 状態
	//*************************************************************************
	typedef enum STATE
	{
		STATE_NORMAL = 0,		// 通常
		STATE_BLINK,			// 瞬き
		STATE_HAPPY,			// 喜ぶ
		STATE_SAD,				// 悲しむ
		STATE_MAX				// 最大数
	}STATE;

	static CRotationField* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const float fWidth, const float fDepth, const char* pTexFile);

	CRotationField(int nPriority = 3);
	~CRotationField() override;

	HRESULT Init(void) override;
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const float fWidth, const float fDepth, const char* pTexFile);
	void Uninit(void) override;
	void Update(void) override;
	void Draw(void) override;

	void SetState(const STATE state, const int nCounter);

private:
	D3DXVECTOR3 m_move;			// 移動量
	STATE m_state;				// 状態
	int m_nStateCounter;		// 状態変化カウンター
};

#endif	// !_FIELD_H_