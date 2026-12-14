//=============================================================================
//
//	フィールドクラス [field.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _FIELD_H_
#define _FIELD_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object/object3D.h"

//*****************************************************************************
// フィールドクラス
//*****************************************************************************
class CField : public CObject3D
{
public:
	static CField* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const float fWidth, const float fDepth, const char* pTexFile);

	CField(int nPriority = 3);
	virtual ~CField() override;

	virtual HRESULT Init(void) override;
	virtual HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const float fWidth, const float fDepth, const char* pTexFile);
	virtual void Uninit(void) override;
	virtual void Update(void) override;
	virtual void Draw(void) override;

	void SetGeometry(const D3DXVECTOR3 size);
	float GetHeight(const D3DXVECTOR3 pos, const D3DXVECTOR3 posOld);

protected:
	physx::PxRigidDynamic* m_pRigid_Dynamic;	// キネマティック剛体
	physx::PxShape* m_pBox_Shape;				// 形状 (四角)。剛体が持っているので解放はしない
};

#endif	// !_FIELD_H_