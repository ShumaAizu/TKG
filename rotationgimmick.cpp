//=============================================================================
//
//	回転ギミッククラス [rotationgimmick.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "rotationgimmick.h"
#include "manager.h"
#include "texture.h"
#include "object.h"
#include "input.h"
#include "model.h"
#include "game.h"

//=============================================================================
// 生成
//=============================================================================
CRotationGimmick* CRotationGimmick::Create(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const float fWidth,
	const float fHeight,
	const float fDepth,
	const char* pModelFile)
{
	// 最大チェック
	if (GetNumAll() >= MAX_OBJECT)
	{// これ以上生成できなければ
		// nullptrを返し終了
		return nullptr;
	}

	// ローカル変数宣言
	CRotationGimmick* pRotationGimmick = nullptr;		// ポインタ保存用

	// アイテムのインスタンス生成
	pRotationGimmick = new CRotationGimmick;

	// 初期化処理
	pRotationGimmick->Init(pos, rot, fWidth, fHeight, fDepth, pModelFile);

	// 生成したオブジェクトのポインタを返す
	return pRotationGimmick;
}

//=============================================================================
// コンストラクタ
//=============================================================================
CRotationGimmick::CRotationGimmick(int nPriority) : CGimmick(nPriority)
{
	// メンバ変数クリア
	m_pRigid_Dynamic = nullptr;
	m_pBox_Shape = nullptr;

	m_fWidth = 0.0f;
	m_fHeight = 0.0f;
	m_fDepth = 0.0f;
}

//=============================================================================
// デストラクタ
//=============================================================================
CRotationGimmick::~CRotationGimmick()
{

}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CRotationGimmick::Init(void)
{
	return S_OK;
}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CRotationGimmick::Init(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const float fWidth,
	const float fHeight,
	const float fDepth,
	const char* pModelFile)
{
	// マネージャーの取得
	CManager* pManager = CManager::GetInstance();

	// 物理エンジン取得
	physx::PxPhysics* pPhysics = pManager->GetPhysics();
	physx::PxScene* pPxScene = pManager->GetPxScene();

	// 各種値初期化
	m_fWidth = fWidth;
	m_fHeight = fHeight;
	m_fDepth = fDepth;

	m_pRigid_Dynamic = pPhysics->createRigidDynamic(physx::PxTransform(physx::PxIdentity));
	m_pBox_Shape = pPhysics->createShape(physx::PxBoxGeometry(fWidth, fHeight, fDepth),
		*pPhysics->createMaterial(0.5f, 0.5f, 0.5f));

	// 形状を紐づけ
	m_pBox_Shape->setLocalPose(physx::PxTransform(physx::PxIdentity));
	m_pRigid_Dynamic->attachShape(*m_pBox_Shape);

	physx::PxVec3 Position = physx::PxVec3(pos.x, pos.y, pos.z);

	D3DXQUATERNION quat;
	D3DXQuaternionRotationYawPitchRoll(&quat, rot.y, rot.x, rot.z);

	physx::PxQuat Quat = physx::PxQuat(quat.x, quat.y, quat.z, quat.w);
	physx::PxTransform pose = physx::PxTransform(Position, Quat);

	// キネマティック化
	m_pRigid_Dynamic->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, true);

	// 剛体を空間に追加
	pPxScene->addActor(*m_pRigid_Dynamic);
	m_pRigid_Dynamic->setKinematicTarget(pose);

	m_type = TYPE_ROTATION;

	CGimmick::Init(pos, rot, pModelFile);

	return S_OK;
}

//=============================================================================
// 終了
//=============================================================================
void CRotationGimmick::Uninit(void)
{
	// 剛体の終了処理
	m_pBox_Shape->release();
	m_pRigid_Dynamic->release();

	// 親クラスの終了処理
	CGimmick::Uninit();
}

//=============================================================================
// 更新
//=============================================================================
void CRotationGimmick::Update(void)
{
	// 親クラスの更新処理
	CGimmick::Update();
}

//=============================================================================
// 描画
//=============================================================================
void CRotationGimmick::Draw(void)
{
	// 親クラスの描画処理
	CGimmick::Draw();
}

//=============================================================================
// 移動
//=============================================================================
void CRotationGimmick::Move(void)
{
	// デバイス取得
	CManager* pManager = CManager::GetInstance();
	CInputKeyboard* pInputKeyboard = pManager->GetInputKeyboard();
	CInputJoypad* pInputJoypad = pManager->GetInputJoypad();

	D3DXVECTOR3 pos = GetPosition();
	D3DXVECTOR3 rot = GetRotation();

	//rot.z += -0.01f;

	if (pInputKeyboard->GetPress(DIK_A) == true || pInputJoypad->GetPress(CInputJoypad::KEY_LEFT_SHOULDER))
	{
		//pos.x += 10.0f;
		rot.z += -0.01f;
	}

	if (pInputKeyboard->GetPress(DIK_D) == true || pInputJoypad->GetPress(CInputJoypad::KEY_RIGHT_SHOULDER))
	{
		//pos.x += -10.0f;
		rot.z += 0.01f;
	}

	if (pInputKeyboard->GetPress(DIK_W) == true || pInputJoypad->GetPress(CInputJoypad::KEY_LEFT_SHOULDER))
	{
		//pos.x += 10.0f;
		rot.x += -0.01f;
	}

	if (pInputKeyboard->GetPress(DIK_S) == true || pInputJoypad->GetPress(CInputJoypad::KEY_RIGHT_SHOULDER))
	{
		//pos.x += -10.0f;
		rot.x += 0.01f;
	}

	rot.z = NumCirculation(rot.z, -D3DX_PI, D3DX_PI);

	D3DXQUATERNION quat;

	D3DXQuaternionRotationYawPitchRoll(&quat, rot.y, rot.x, rot.z);

	physx::PxVec3 Position = physx::PxVec3(pos.x, pos.y, pos.z);
	physx::PxQuat Quat = physx::PxQuat(quat.x, quat.y, quat.z, quat.w);
	physx::PxTransform pose = physx::PxTransform(Position, Quat);

	m_pRigid_Dynamic->setKinematicTarget(pose);

	SetPosition(pos);
	SetRotation(rot);
}

bool CRotationGimmick::Collision(D3DXVECTOR3& pos, float fRadius)
{
	// ローカル変数
	D3DXVECTOR3 myPos = GetPosition();
	D3DXVECTOR3 myRot = GetRotation();
	bool isCollision = false;

	// 計算用マトリックス
	D3DXMATRIX TargetmtxRot;

	// マトリックスの初期化
	D3DXMatrixIdentity(&TargetmtxRot);

	// 向きを算出
	D3DXMatrixRotationYawPitchRoll(&TargetmtxRot, myRot.y, myRot.x, myRot.z);

	// 対象の矩形の各軸ベクトル
	D3DXVECTOR3 TargetAxisXNor = { TargetmtxRot._11, TargetmtxRot._12, TargetmtxRot._13 },	// X軸
		TargetAxisX = TargetAxisXNor * m_fWidth;
	D3DXVECTOR3 TargetAxisYNor = { TargetmtxRot._21, TargetmtxRot._22, TargetmtxRot._23 },	// Y軸
		TargetAxisY = TargetAxisYNor * m_fHeight;
	D3DXVECTOR3 TargetAxisZNor = { TargetmtxRot._31, TargetmtxRot._32, TargetmtxRot._33 },	// Z軸
		TargetAxisZ = TargetAxisZNor * m_fDepth;

	// 自分と対象の中心点とのベクトル
	D3DXVECTOR3 Distance = pos - myPos;

	// ローカル座標
	D3DXVECTOR3 MyCenter = D3DXVECTOR3(D3DXVec3Dot(&Distance, &TargetAxisXNor),
		D3DXVec3Dot(&Distance, &TargetAxisYNor),
		D3DXVec3Dot(&Distance, &TargetAxisZNor));

	// 交点
	D3DXVECTOR3 Intersection;

	// クランプ処理
	Intersection.x = max(-m_fWidth, min(m_fWidth, MyCenter.x));
	Intersection.y = max(-m_fHeight, min(m_fHeight, MyCenter.y));
	Intersection.z = max(-m_fDepth, min(m_fDepth, MyCenter.z));

	// 距離
	D3DXVECTOR3 diff = MyCenter - Intersection;
	float fDiff = D3DXVec3LengthSq(&diff);

	if (fDiff <= 0.0f)
	{// セーフティ
		fDiff += 0.0001f;
	}

	if (fDiff < (fRadius * fRadius))
	{
		float fDistance = sqrtf(fDiff);

		// 押し出しベクトル (ローカル)
		D3DXVECTOR3 vecPushNor = diff / fDistance;

		// 押し出し距離	これが深さにあたるはず
		float fPush = fRadius - fDistance;

		// 押し出しベクトル (ワールド)	これが衝突面の法線？
		D3DXVECTOR3 vecPush = (vecPushNor.x * TargetAxisXNor) + (vecPushNor.y * TargetAxisYNor) + (vecPushNor.z * TargetAxisZNor);

		// 距離を含んだ押し出しベクトル
		vecPush = vecPush * fPush;

		// 入り込んだ位置に押し出しベクトルを加算
		pos = pos + vecPush;

		if (vecPush.y > 0.0f)
		{// 上方向への押し出しベクトルがあれば
			// 着地判定
			isCollision = true;
		}
	}

	// 衝突判定情報を返す
	return isCollision;
}

//=============================================================================
// 色変更
//=============================================================================
void CRotationGimmick::SetColor(const D3DXCOLOR col)
{
	m_pModel->SetColor(col);
}