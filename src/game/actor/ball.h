//=============================================================================
//
//	ボールクラス [ball.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

#ifndef _BALL_H_
#define _BALL_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object/object.h"
#include "ui/color_type.h"

//*****************************************************************************
// 前方宣言
//*****************************************************************************
class CModel;			// モデルクラス
class CMotion;			// モーションクラス

//*****************************************************************************
// マクロ定義
//*****************************************************************************

//*****************************************************************************
// ボールクラスの定義
//*****************************************************************************
class CBall : public CObject
{
public:
	//*************************************************************************
	// 種類
	//*************************************************************************
	typedef enum TYPE
	{
		TYPE_NONE = 0,		// なにもなし
		TYPE_RED,			// 紅
		TYPE_WHITE,			// 白
		TYPE_MAX			// 総数
	}TYPE;

	static CBall* Create(void);
	static CBall* Create(const D3DXVECTOR3 pos, const float fRadius);

	CBall(int nPriority = 3);
	virtual ~CBall();

	virtual HRESULT Init(void);
	virtual HRESULT Init(const D3DXVECTOR3 pos, const float fRadius);
	virtual void Uninit(void);
	virtual void Update(void);
	virtual void Draw(void);

	void SetPosition(const D3DXVECTOR3 pos);
	D3DXVECTOR3 GetPosition(void) const;
	void SetRotation(const D3DXVECTOR3 rot);
	D3DXVECTOR3 GetRotation(void) const;
	float GetRadius(void) const { return m_fRadius; }
	float GetSpeed(void) const { return m_fSpeed; }
	void SetSpeed(float fSpeed) { m_fSpeed = fSpeed; }

	CModel* GetModel(void) const { return m_pModel; }

	bool CollisionSortingbox(void);

private:
	bool CollisionItem(void);
	void Resize(void);
	void UpdateMass(void);

	physx::PxRigidDynamic* m_pRigid_Dynamic;	// 動的剛体
	physx::PxShape* m_pSphere_Shape;			// 形状 (球)。剛体が持っているので解放はしない

	CModel* m_pModel;							// モデルへのポインタ
	CMotion* m_pMotion;							// モーションへのポインタ

	D3DXVECTOR3 m_pos;							// 位置
	D3DXVECTOR3 m_posOld;						// 過去の位置
	D3DXVECTOR3 m_rot;							// 向き
	D3DXVECTOR3 m_move;							// 移動量
	D3DXVECTOR3 m_moveDest;						// 移動量
	D3DXVECTOR3 m_scl;							// 大きさ
	D3DXMATRIX m_mtxWorld;						// ワールドマトリックス
	D3DXMATRIX m_mtxRot;						// 回転マトリックス
	D3DXQUATERNION m_quat;						// クォータニオン
	D3DXVECTOR3 m_vecAxis;						// 回転軸
	D3DXVECTOR3 m_vecAxisOld;					// 保存用回転軸
	D3DXVECTOR3 m_vecAxisDest;					// 目的の回転軸
	D3DXVECTOR3 m_moveAxis;						// 移動ベクトル
	D3DXVECTOR3 m_moveAxisDest;					// 目的移動ベクトル
	float m_fRadius;							// 半径
	float m_fBaseRadius;						// 大きさ倍率をかける前の半径
	float m_fCircle;							// 円周
	float m_fScl;								// 大きさ倍率
	float m_fMove;								// 移動量
	float m_fSpeed;								// 移動速度
	float m_fValueRot;							// 回転角(回転量)
	float m_fRotAttenuation;					// 回転減衰
	bool m_isShoot;								// 入ったかどうか

	TYPE m_type;								// 種類
	COLOR_TYPE m_coltype;						// 色の種類
};

#endif