//=============================================================================
//
//	ウォールクラス [wall.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

#ifndef _WALL_H_
#define _WALL_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object3D.h"

//*****************************************************************************
// ウォールクラス
//*****************************************************************************
class CWall : public CObject3D
{
public:
	static CWall* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const float fWidth, const float fHeight, const char* pTexFile);

	CWall(int nPriority = 3);
	virtual ~CWall() override;

	virtual HRESULT Init(void) override;
	virtual HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const float fWidth, const float fHeight, const char* pTexFile);
	virtual void Uninit(void) override;
	virtual void Update(void) override;
	virtual void Draw(void) override;

	bool Collision(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, float fRadius, bool bRetrun, bool bIn);

private:
	physx::PxRigidDynamic* m_pRigid_Dynamic;	// 動的剛体
	physx::PxShape* m_pBox_Shape;				// 形状 (四角)
};

#endif	// !_WALL_H_