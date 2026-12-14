//=============================================================================
//
//	PhysX 補助関数 [physics_util.cpp]
//	Author : SHUMA AIZU
//
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "physics/physics_util.h"
#include "physics/physics_world.h"
#include "core/manager.h"

namespace
{
	//=========================================================================
	// 物理ワールドの取得
	//=========================================================================
	CPhysicsWorld* GetWorld(void)
	{
		return CManager::GetInstance()->GetPhysicsWorld();
	}
}

//=============================================================================
// 位置と向きから姿勢を作る
//=============================================================================
physx::PxTransform PhysicsUtil::MakePose(const D3DXVECTOR3& pos, const D3DXVECTOR3& rot)
{
	D3DXQUATERNION quat;
	D3DXQuaternionRotationYawPitchRoll(&quat, rot.y, rot.x, rot.z);

	return physx::PxTransform(ToPxVec3(pos), ToPxQuat(quat));
}

//=============================================================================
// 動かない剛体の生成
//=============================================================================
physx::PxRigidStatic* PhysicsUtil::CreateStatic(const physx::PxTransform& pose)
{
	CPhysicsWorld* pWorld = GetWorld();

	physx::PxRigidStatic* pActor = pWorld->GetPhysics()->createRigidStatic(pose);
	if (pActor != nullptr)
	{
		pWorld->GetScene()->addActor(*pActor);
	}

	return pActor;
}

//=============================================================================
// プログラムから動かす剛体の生成
//=============================================================================
physx::PxRigidDynamic* PhysicsUtil::CreateKinematic(const physx::PxTransform& pose)
{
	CPhysicsWorld* pWorld = GetWorld();

	// 最初から正しい姿勢で生成する (原点から目標まで一気に動いて周りを弾かないように)
	physx::PxRigidDynamic* pActor = pWorld->GetPhysics()->createRigidDynamic(pose);
	if (pActor != nullptr)
	{
		pActor->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, true);
		pWorld->GetScene()->addActor(*pActor);
	}

	return pActor;
}

//=============================================================================
// 物理で動く剛体の生成
//=============================================================================
physx::PxRigidDynamic* PhysicsUtil::CreateDynamic(const physx::PxTransform& pose)
{
	CPhysicsWorld* pWorld = GetWorld();

	physx::PxRigidDynamic* pActor = pWorld->GetPhysics()->createRigidDynamic(pose);
	if (pActor != nullptr)
	{
		pWorld->GetScene()->addActor(*pActor);
	}

	return pActor;
}

//=============================================================================
// 箱の形状を追加
//=============================================================================
physx::PxShape* PhysicsUtil::AttachBox(physx::PxRigidActor& actor, const physx::PxVec3& halfExtents, const physx::PxTransform& localPose)
{
	// 剛体専用の形状として生成する (剛体を解放すると一緒に解放される)
	physx::PxShape* pShape = physx::PxRigidActorExt::createExclusiveShape(
		actor,
		physx::PxBoxGeometry(halfExtents),
		*GetWorld()->GetDefaultMaterial());

	if (pShape != nullptr)
	{
		pShape->setLocalPose(localPose);
	}

	return pShape;
}

//=============================================================================
// 球の形状を追加
//=============================================================================
physx::PxShape* PhysicsUtil::AttachSphere(physx::PxRigidActor& actor, const float fRadius, const physx::PxTransform& localPose)
{
	physx::PxShape* pShape = physx::PxRigidActorExt::createExclusiveShape(
		actor,
		physx::PxSphereGeometry(fRadius),
		*GetWorld()->GetDefaultMaterial());

	if (pShape != nullptr)
	{
		pShape->setLocalPose(localPose);
	}

	return pShape;
}
