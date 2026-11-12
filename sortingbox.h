//=============================================================================
//
//	仕分け箱クラス [sortingbox.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _SORTINGBOX_H_
#define _SORTINGBOX_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object.h"
#include "color_type.h"
#include <vector>

//*****************************************************************************
// 前方宣言
//*****************************************************************************
class CModel;			// モデルクラス

//*****************************************************************************
// 仕分け箱クラス
//*****************************************************************************
class CSortingBox : public CObject
{
public:
	static CSortingBox* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const COLOR_TYPE type);

	CSortingBox(int nPriority = 3);
	virtual ~CSortingBox() override;

	virtual HRESULT Init(void) override;
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const COLOR_TYPE type);
	virtual void Uninit(void) override;
	virtual void Update(void) override;
	virtual void Draw(void) override;

	void CreateRigidBox(D3DXVECTOR3 offsetPos, D3DXVECTOR3 offsetRot, D3DXVECTOR3 size);

	D3DXVECTOR3 GetPosition(void) const { return m_pos; }
	void SetPosition(const D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetRotation(void) const { return m_rot; }
	void SetRotation(const D3DXVECTOR3 rot) { m_rot = rot; }
	D3DXVECTOR3 GetCollisionOffSet(void) const { return m_collisionOffset; }
	D3DXVECTOR3 GetCollisionSize(void) const { return m_collisionSize; }
	COLOR_TYPE GetColorType(void) const { return m_coltype; }

private:
	std::vector<physx::PxRigidDynamic*> m_vpRigid_Dynamic;	// 動的剛体
	std::vector<physx::PxShape*> m_vpBox_Shape;				// 形状 (四角)

	CModel* m_pModel;										// モデルへのポインタ
	D3DXMATRIX m_mtxWorld;									// ワールドマトリックス

	D3DXVECTOR3 m_pos;										// 位置
	D3DXVECTOR3 m_rot;										// 向き
	D3DXVECTOR3 m_collisionOffset;							// 当たり判定のオフセット
	D3DXVECTOR3 m_collisionSize;							// 当たり判定の大きさ

	COLOR_TYPE m_coltype;									// 色の種類
};

#endif	// !_SORTINGBOX_H_