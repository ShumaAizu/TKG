//=============================================================================
//
//	PhysX 補助関数 [physics_util.h]
//	Author : SHUMA AIZU
//
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _PHYSICS_UTIL_H_
#define _PHYSICS_UTIL_H_

//*****************************************************************************
// PhysX 補助関数
//*****************************************************************************
namespace PhysicsUtil
{
	//*************************************************************************
	// 型変換
	//*************************************************************************
	inline physx::PxVec3 ToPxVec3(const D3DXVECTOR3& vec) { return physx::PxVec3(vec.x, vec.y, vec.z); }
	inline D3DXVECTOR3 ToD3DXVec3(const physx::PxVec3& vec) { return D3DXVECTOR3(vec.x, vec.y, vec.z); }
	inline physx::PxQuat ToPxQuat(const D3DXQUATERNION& quat) { return physx::PxQuat(quat.x, quat.y, quat.z, quat.w); }
	inline D3DXQUATERNION ToD3DXQuat(const physx::PxQuat& quat) { return D3DXQUATERNION(quat.x, quat.y, quat.z, quat.w); }

	// 位置と向き(ヨー・ピッチ・ロール)から姿勢を作る
	physx::PxTransform MakePose(const D3DXVECTOR3& pos, const D3DXVECTOR3& rot);

	//*************************************************************************
	// 剛体の生成 (いずれも空間への登録まで行う)
	//*************************************************************************
	// 動かない剛体
	physx::PxRigidStatic* CreateStatic(const physx::PxTransform& pose);

	// プログラムから動かす剛体 (キネマティック)
	physx::PxRigidDynamic* CreateKinematic(const physx::PxTransform& pose);

	// 物理で動く剛体
	physx::PxRigidDynamic* CreateDynamic(const physx::PxTransform& pose);

	// 剛体に箱の形状を追加する (halfExtents は各辺の半分の長さ)
	physx::PxShape* AttachBox(physx::PxRigidActor& actor, const physx::PxVec3& halfExtents,
		const physx::PxTransform& localPose = physx::PxTransform(physx::PxIdentity));

	// 剛体に球の形状を追加する
	physx::PxShape* AttachSphere(physx::PxRigidActor& actor, const float fRadius,
		const physx::PxTransform& localPose = physx::PxTransform(physx::PxIdentity));

	//*************************************************************************
	// 剛体の解放 (空間から外して形状ごと解放し、ポインタを nullptr にする)
	//*************************************************************************
	template<class T>
	void ReleaseActor(T*& pActor)
	{
		if (pActor != nullptr)
		{
			pActor->release();
			pActor = nullptr;
		}
	}
}

#endif	// !_PHYSICS_UTIL_H_
