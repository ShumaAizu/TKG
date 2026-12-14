//=============================================================================
//
//	物理ワールドクラス [physics_world.h]
//	Author : SHUMA AIZU
//
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _PHYSICS_WORLD_H_
#define _PHYSICS_WORLD_H_

//*****************************************************************************
// 物理ワールドクラス
// PhysX の初期化・終了・固定ステップでのシミュレーションをまとめて受け持つ
//*****************************************************************************
class CPhysicsWorld
{
public:
	CPhysicsWorld();
	~CPhysicsWorld();

	HRESULT Init(void);
	void Uninit(void);
	void Update(const float fDeltaTime);

	physx::PxPhysics* GetPhysics(void) const { return m_pPhysics; }
	physx::PxScene* GetScene(void) const { return m_pScene; }
	physx::PxMaterial* GetDefaultMaterial(void) const { return m_pDefaultMaterial; }

	static constexpr float FIXED_STEP = 1.0f / 60.0f;	// 1回のシミュレーションで進める時間(秒)

private:
	physx::PxDefaultAllocator m_allocator;				// PhysX内で利用するアロケーター
	physx::PxDefaultErrorCallback m_errorCallback;		// エラー時に内容を出力するコールバック

	physx::PxFoundation* m_pFoundation;					// 上位レベルのSDKを生成する土台
	physx::PxPhysics* m_pPhysics;						// 剛体や形状を生成する本体
	physx::PxDefaultCpuDispatcher* m_pDispatcher;		// シミュレーションに使うワーカースレッド
	physx::PxScene* m_pScene;							// 剛体を登録してシミュレーションする空間
	physx::PxPvd* m_pPvd;								// PVD(PhysX Visual Debugger)との通信
	physx::PxMaterial* m_pDefaultMaterial;				// 共有の標準マテリアル

	bool m_isExtensionsInit;							// 拡張機能を初期化したか
	float m_fAccumulator;								// まだシミュレーションしていない経過時間
};

#endif	// !_PHYSICS_WORLD_H_
