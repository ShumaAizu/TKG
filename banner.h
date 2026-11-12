//=============================================================================
//
//	バナークラス [banner.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

#ifndef _BANNER_H_
#define _BANNER_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object3D.h"

//*****************************************************************************
// ウォールクラス
//*****************************************************************************
class CBanner : public CObject3D
{
public:
	static CBanner* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const float fWidth, const float fHeight, const char* pTexFile);

	CBanner(int nPriority = 3);
	virtual ~CBanner() override;

	virtual HRESULT Init(void) override;
	virtual HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const float fWidth, const float fHeight, const char* pTexFile);
	virtual void Uninit(void) override;
	virtual void Update(void) override;
	virtual void Draw(void) override;

private:
	physx::PxRigidDynamic* m_pRigid_Dynamic;	// 動的剛体
	physx::PxShape* m_pBox_Shape;				// 形状 (四角)

	D3DXMATRIX m_mtxWorld;						// ワールドマトリックス
	D3DXMATRIX* m_pMtxParent;					// 親マトリックス
};

#endif	// !_BANNER_H_