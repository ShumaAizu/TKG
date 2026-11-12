//=============================================================================
//
//	障害物クラス [obstacle.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _OBSTACLE_H_
#define _OBSTACLE_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object.h"

//*****************************************************************************
// 前方宣言
//*****************************************************************************
class CModel;			// モデルクラス

//*****************************************************************************
// 障害物クラス
//*****************************************************************************
class CObstacle : public CObject
{
public:
	static CObstacle* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, D3DXMATRIX* pMtxParent, const char* pModelFile);

	CObstacle(int nPriority = 3);
	virtual ~CObstacle() override;

	virtual HRESULT Init(void) override;
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, D3DXMATRIX* pMtxParent, const char* pModelFile);
	virtual void Uninit(void) override;
	virtual void Update(void) override;
	virtual void Draw(void) override;

	D3DXVECTOR3 GetRotation(void) const { return m_rot; }
	void SetRotation(const D3DXVECTOR3 rot) { m_rot = rot; }

private:
	physx::PxRigidDynamic* m_pRigid_Dynamic;	// 動的剛体
	physx::PxShape* m_pBox_Shape;				// 形状 (四角)

	CModel* m_pModel;							// モデルへのポインタ
	D3DXMATRIX m_mtxWorld;						// ワールドマトリックス
	D3DXMATRIX* m_pMtxParent;					// 親マトリックス

	D3DXVECTOR3 m_offset;						// 位置
	D3DXVECTOR3 m_rot;							// 向き
};

#endif	// !_OBSTACLE_H_