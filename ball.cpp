//=============================================================================
//
//	ボールクラス [ball.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "main.h"
#include "manager.h"
#include "physics_util.h"
#include "object.h"
#include "ball.h"
#include "renderer.h"
#include "input.h"
#include "sound.h"
#include "camera.h"
#include "texture.h"
#include "model.h"
#include "motion.h"

#include "debugproc.h"

#include "object3D.h"

#include "field.h"
#include "wall.h"
#include "item.h"
#include "batchingeffect.h"

#include "gimmick.h"
#include "rotationgimmick.h"
#include "rotation_field.h"
#include "ringeffect.h"

#include "model_particle.h"
#include "fade.h"
#include "meshorbit.h"
#include "sortingbox.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define SPEED				(0.025f)		// 速度
#define ROTATTENUATION		(0.08f)			// 回転減衰
#define GRAVITY				(-0.25f)		// 重力
#define LINEAR_DAMPING		(2.4f)			// 移動の減衰 (空気抵抗)。以前の 0.05(1ステップ0.8秒) を 1/60秒ステップに換算した値
#define ANGULAR_DAMPING		(0.5f)			// 回転の減衰。慣性を正しく計算するようにしたので転がり具合を見て調整する
#define MAX_ANGULAR_VELOCITY	(1000.0f)	// 回転速度の上限(rad/s)。標準の100だと速く転がるボールが頭打ちになる

//=============================================================================
// 生成処理
//=============================================================================
CBall* CBall::Create(void)
{
#ifndef ENABLE_LINKLIST_OBJECT
	// 最大チェック
	if (GetNumAll() >= MAX_OBJECT)
	{// これ以上生成できなければ
		// NULLを返し終了
		return NULL;
	}
#endif // !ENABLE_LINKLIST_OBJECT

	// ローカル変数宣言
	CBall* pBall = nullptr;		// ポインタ保存用

	// ボールのインスタンス生成
	pBall = new CBall;

	// 初期化処理
	pBall->Init(D3DXVECTOR3(0.0f, 0.0f, 0.0f), 10.0f);

	// 生成したオブジェクトのポインタを返す
	return pBall;
}

//=============================================================================
// 生成処理
//=============================================================================
CBall* CBall::Create(const D3DXVECTOR3 pos, const float fRadius)
{
#ifndef ENABLE_LINKLIST_OBJECT
	// 最大チェック
	if (GetNumAll() >= MAX_OBJECT)
	{// これ以上生成できなければ
		// NULLを返し終了
		return NULL;
	}
#endif // !ENABLE_LINKLIST_OBJECT

	// ローカル変数宣言
	CBall* pBall = NULL;		// ポインタ保存用

	// プレイヤーのインスタンス生成
	pBall = new CBall;

	// 初期化処理
	pBall->Init(pos, fRadius);

	// 生成したオブジェクトのポインタを返す
	return pBall;
}

//=============================================================================
// コンストラクタ
//=============================================================================
CBall::CBall(int nPriority) : CObject(nPriority)
{
	// 各メンバ変数クリア
	m_pRigid_Dynamic = nullptr;
	m_pSphere_Shape = nullptr;
	m_pModel = nullptr;
	m_pMotion = nullptr;
	m_pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_move = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_moveDest = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_scl = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	D3DXQuaternionIdentity(&m_quat);
	m_vecAxis = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_vecAxisOld = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_fRadius = 0.0f;
	m_fBaseRadius = 0.0f;
	m_fCircle = 0.0f;
	m_fScl = 0.0f;
	m_fMove = 0.0f;
	m_fSpeed = 0.0f;
	m_fValueRot = 0.0f;
	m_fRotAttenuation = 0.0f;
	m_isShoot = false;
	m_coltype = COLOR_TYPE_RED;
}

//=============================================================================
// デストラクタ
//=============================================================================
CBall::~CBall()
{

}

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT CBall::Init(void)
{
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// 変数初期化
	m_pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_posOld = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_vecAxis = D3DXVECTOR3(1.0f, 1.0f, 1.0f);
	m_scl = D3DXVECTOR3(1.0f, 1.0f, 1.0f);
	m_fRadius = 10.0f;
	m_fCircle = (D3DX_PI * 2.0f) * m_fRadius;
	m_fMove = 0.0f;
	m_fValueRot = 0.0f;
	m_fRotAttenuation = ROTATTENUATION;
	m_fSpeed = SPEED;
	D3DXQuaternionIdentity(&m_quat);
	D3DXMatrixIdentity(&m_mtxRot);

	return S_OK;
}

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT CBall::Init(const D3DXVECTOR3 pos, const float fRadius)
{
	// レンダラーの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();

	// デバイスの取得
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// 変数初期化
	m_pos = pos;
	m_posOld = pos;
	m_rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_vecAxis = D3DXVECTOR3(1.0f, 1.0f, 1.0f);
	m_fMove = 0.0f;
	m_fValueRot = 0.0f;
	D3DXQuaternionIdentity(&m_quat);
	D3DXMatrixIdentity(&m_mtxRot);
	m_isShoot = false;

	m_fScl = (float)(rand() % 3) + 1.0f;
	m_fBaseRadius = fRadius;
	m_fRadius = fRadius * m_fScl;
	m_fCircle = (D3DX_PI * 2.0f) * m_fRadius;
	m_scl = D3DXVECTOR3(m_fScl, m_fScl, m_fScl);

	SetType(CObject::TYPE_PLAYER);

	m_coltype = (COLOR_TYPE)(rand() % COLOR_TYPE_MAX);

	if (m_coltype == COLOR_TYPE_RED)
	{
		// モデルの生成
		m_pModel = CModel::Create(D3DXVECTOR3(0.0f, 0.0f, 0.0f),
			D3DXVECTOR3(0.0f, 0.0f, 0.0f),
			"data//MODEL//ball003.x");
	}
	else if (m_coltype == COLOR_TYPE_WHITE)
	{
		// モデルの生成
		m_pModel = CModel::Create(D3DXVECTOR3(0.0f, 0.0f, 0.0f),
			D3DXVECTOR3(0.0f, 0.0f, 0.0f),
			"data//MODEL//ball002.x");
	}

	// 物理で動く剛体を、最初から正しい位置で生成
	m_pRigid_Dynamic = PhysicsUtil::CreateDynamic(physx::PxTransform(PhysicsUtil::ToPxVec3(pos), PhysicsUtil::ToPxQuat(m_quat)));
	if (m_pRigid_Dynamic != nullptr)
	{
		// 形状(球)を追加
		m_pSphere_Shape = PhysicsUtil::AttachSphere(*m_pRigid_Dynamic, m_fRadius);

		// 減衰と回転速度の上限
		m_pRigid_Dynamic->setLinearDamping(LINEAR_DAMPING);
		m_pRigid_Dynamic->setAngularDamping(ANGULAR_DAMPING);
		m_pRigid_Dynamic->setMaxAngularVelocity(MAX_ANGULAR_VELOCITY);

		// 速いボールが薄い床をすり抜けないように連続衝突判定(CCD)を有効にする
		m_pRigid_Dynamic->setRigidBodyFlag(physx::PxRigidBodyFlag::eENABLE_CCD, true);

		// 質量と慣性
		UpdateMass();
	}

	SetType(CObject::TYPE_BALL);

	D3DXMATRIX mtxRot, mtxTrans, mtxScale;		// 計算用マトリックス

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// スケールを反映
	D3DXMatrixScaling(&mtxScale, m_scl.x, m_scl.y, m_scl.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxScale);

	// クォータニオンから回転マトリックスを作成
	D3DXMatrixRotationQuaternion(&mtxRot, &m_quat);

	// 向きを反映
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	//CMeshOrbit::Create(&m_mtxWorld, "data//TEXTURE//gradation102.jpg");

	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void CBall::Uninit(void)
{
	// モデルの破棄
	if (m_pModel != nullptr)
	{
		m_pModel->Uninit();
		delete m_pModel;
		m_pModel = nullptr;
	}

	// モーションインスタンスの破棄
	if (m_pMotion != nullptr)
	{
		delete m_pMotion;
		m_pMotion = nullptr;
	}

	// 剛体の解放 (空間から外れ、形状も一緒に解放される)
	PhysicsUtil::ReleaseActor(m_pRigid_Dynamic);
	m_pSphere_Shape = nullptr;

	// 開放
	Release();
}

//=============================================================================
// 更新処理
//=============================================================================
void CBall::Update(void)
{
	// デバイス取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	CInputKeyboard* pInputKeyboard = pManager->GetInputKeyboard();
	CInputJoypad* pInputJoypad = pManager->GetInputJoypad();
	CCamera* pCamera = pManager->GetCamera();
	CBatchingEffect* pBatchiEffect = pManager->GetBatchingEffect();

	D3DXVECTOR3 KeyboardMove = { 0.0f, 0.0f, 0.0f };
	static D3DXVECTOR3 KeyboardMoveOld = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_posOld = m_pos;
	m_vecAxisOld = m_vecAxis;

	if (pInputKeyboard->GetTrigger(DIK_TAB) == true)
	{
		Resize();

		//D3DXVECTOR3 impulse = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		//float fVertical = 0.0f, fHorizontal = 0.0f, fPower = 0.0f;

		//fVertical = ((float)(rand() % 629 - 314) / 100);
		//fHorizontal = ((float)(rand() % 629 - 314) / 100);
		//fPower = (float)(rand() % 15 + 13);

		//impulse.x = cosf(fHorizontal) * fPower;
		//impulse.y = cosf(fVertical) * (fPower * 2.0f);
		//impulse.z = -sinf(fHorizontal) * fPower + sinf(fVertical) * fPower;

		//m_pRigid_Dynamic->addForce(physx::PxVec3(impulse.x, impulse.y, impulse.z), physx::PxForceMode::eIMPULSE);
	}

	// 物理の結果を位置と向きに反映
	if (m_pRigid_Dynamic != nullptr)
	{
		physx::PxTransform transform = m_pRigid_Dynamic->getGlobalPose();
		m_pos = PhysicsUtil::ToD3DXVec3(transform.p);
		m_quat = PhysicsUtil::ToD3DXQuat(transform.q);
	}

	if (CollisionItem() == true)
	{
		//pManager->GetFade()->Set(CScene::MODE_RESULT, COLOR_BLACK);
	}

	if (m_isShoot == false)
	{
		CollisionSortingbox();
	}

	if (m_pos.y < -2500.0f)
	{
		m_isShoot = true;
	}

	if (m_pos.y < -15000.0f)
	{
		Uninit();
	}

	//// 移動量
	//m_fValueRot += m_fMoveKeyboard * m_fSpeed;
	//m_fMove = (m_fValueRot / (D3DX_PI * 2.0f)) * m_fCircle;
}

//=============================================================================
// 描画処理
//=============================================================================
void CBall::Draw(void)
{
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();
	CTexture* pTexture = pManager->GetTextrue();

	D3DXMATRIX mtxRot, mtxTrans, mtxScale;		// 計算用マトリックス
	D3DMATERIAL9 matDef;						// 現在のマテリアル保存用
	D3DXMATERIAL* pMat;							// マテリアルデータへのポインタ

	D3DXMATERIAL mat;							// マテリアル保持用

	// 頂点法線正規化をオン
	pDevice->SetRenderState(D3DRS_NORMALIZENORMALS, true);

	// ライトをオフにする
	//pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// スケールを反映
	D3DXMatrixScaling(&mtxScale, m_scl.x, m_scl.y, m_scl.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxScale);

	//// 回転軸における指定の回転角からクォータニオンを作成
	//D3DXQuaternionRotationAxis(&m_quat, &m_vecAxis, m_fValueRot);

	// クォータニオンから回転マトリックスを作成
	D3DXMatrixRotationQuaternion(&mtxRot, &m_quat);

	// 向きを反映
	//D3DXMatrixMultiply(&m_mtxRot, &m_mtxRot, &mtxRot);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// 現在のマテリアルを取得
	pDevice->GetMaterial(&matDef);

	// 描画
	m_pModel->Draw();

	// 保存していたマテリアルを戻す
	pDevice->SetMaterial(&matDef);

	// ライトをオンにする
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	// 頂点法線正規化をオフ
	pDevice->SetRenderState(D3DRS_NORMALIZENORMALS, false);

	// 影の描画用変数
	D3DXMATRIX mtxShadow;		// シャドウマトリックス
	D3DLIGHT9 light;			// ライトの情報
	D3DXVECTOR4 posLight;		// ライトの位置
	D3DXVECTOR3 pos, normal;	// 平面の点と法線ベクトル
	D3DXPLANE plane;			// 平面の情報

	// オブジェクト情報取得
	CObject* pObject = nullptr;
	CObject* pObjectNext = nullptr;
	CRotationField* pField = nullptr;

	for (int nCntPriority = 0; nCntPriority < PRIORITY_MAX; nCntPriority++)
	{
		// 先頭オブジェクト取得
		pObject = CObject::GetTop(nCntPriority);

		while (pObject != nullptr)
		{// オブジェクトが消えるまでループ
			pObjectNext = pObject->GetNext();

			if (pObject->GetType() != CObject::TYPE_ROTATIONFIELD)
			{// ギミックじゃなかったらスキップ
				pObject = pObjectNext;
				continue;
			}

			// ギミックだったらキャスト
			pField = static_cast<CRotationField*>(pObject);
			break;
		}
	}

	if (m_isShoot == true || pField == nullptr)
	{// 入った後と、影を落とす床が無いときは影を描かない
		return;
	}

	// ライトの位置を設定
	pDevice->GetLight(0, &light);
	posLight = D3DXVECTOR4(-light.Direction.x, -light.Direction.y, -light.Direction.z, 0.0f);

	// 平面情報を生成
	pos = pField->GetPosition();		// 高さが0ならなんでもいい
	normal = pField->GetNor();
	D3DXPlaneFromPointNormal(&plane, &pos, &normal);

	// 現在のマテリアルを取得
	pDevice->GetMaterial(&matDef);

	// 描画
	D3DXMATRIX mtxRotOffSetModel, mtxTransOffSetModel;	// 計算用マトリックス
	D3DXMATRIX mtxParent;								// 親のマトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&mtxShadow);

	// シャドウマトリックスの生成
	D3DXMatrixShadow(&mtxShadow, &posLight, &plane);
	D3DXMatrixMultiply(&mtxShadow, &m_mtxWorld, &mtxShadow);

	// パーツのワールドマトリックスを設定
	pDevice->SetTransform(D3DTS_WORLD, &mtxShadow);

	// 色を保存&影色である黒に設定
	D3DXCOLOR colDef = m_pModel->GetColor();
	m_pModel->SetColor(COLOR_BLACK);

	// 描画
	m_pModel->Draw();

	// 保存しておいた色を戻し元通り
	m_pModel->SetColor(colDef);

	// 保存していたマテリアルを戻す
	pDevice->SetMaterial(&matDef);
}

//=============================================================================
// 位置指定処理
//=============================================================================
void CBall::SetPosition(const D3DXVECTOR3 pos)
{
	// 位置変更
	m_pos = pos;
}

//=============================================================================
// 位置取得処理
//=============================================================================
D3DXVECTOR3 CBall::GetPosition(void) const
{
	return m_pos;
}

//=============================================================================
// 向き指定処理
//=============================================================================
void CBall::SetRotation(const D3DXVECTOR3 rot)
{
	// 向き変更
	m_rot = rot;

	// 向きの範囲制限
	m_rot.z = AngleNormalize(m_rot.z);
}

//=============================================================================
// 向き取得処理
//=============================================================================
D3DXVECTOR3 CBall::GetRotation(void) const
{
	return m_rot;
}

//=============================================================================
// アイテム取得処理
//=============================================================================
bool CBall::CollisionItem(void)
{
	// 情報取得
	CManager* pManager = CManager::GetInstance();
	CSound* pSound = pManager->GetSound();

	// ローカル変数
	bool isCollision = false;

	// オブジェクト探索
	CObject* pObject = nullptr;
	CObject* pObjectNext = nullptr;
	CItem* pItem = nullptr;

	for (int nCntPriority = 0; nCntPriority < PRIORITY_MAX; nCntPriority++)
	{
		// 先頭オブジェクト取得
		pObject = CObject::GetTop(nCntPriority);

		while (pObject != nullptr)
		{// オブジェクトが消えるまでループ
			pObjectNext = pObject->GetNext();

			if (pObject->GetType() != CObject::TYPE_ITEM)
			{// アイテムじゃなかったらスキップ
				pObject = pObjectNext;
				continue;
			}

			// アイテムだったらキャスト
			pItem = static_cast<CItem*>(pObject);

			// 両方の位置を取得
			D3DXVECTOR3 posPlanet = pItem->GetPosition();
			float fRadius = pItem->GetRadius();

			// 距離と長さ
			float fDiff = powf(m_pos.x - posPlanet.x, 2) + powf(m_pos.y - posPlanet.y, 2) + powf(m_pos.z - posPlanet.z, 2);
			fRadius = powf(fRadius, 2);						// アイテムの半径

			if (fDiff <= fRadius)
			{// 衝突していたら
				isCollision = true;
				pItem->Get();
			}

			// 次のオブジェクトへ
			pObject = pObjectNext;
		}
	}

	return isCollision;
}

//=============================================================================
// 仕分け箱との当たり判定
//=============================================================================
bool CBall::CollisionSortingbox(void)
{
	// 情報取得
	CManager* pManager = CManager::GetInstance();
	CSound* pSound = pManager->GetSound();

	// ローカル変数
	bool isCollision = false;

	// オブジェクト探索
	CObject* pObject = nullptr;
	CObject* pObjectNext = nullptr;
	CRotationField* pField = nullptr;
	CSortingBox* pSortingBox = nullptr;

	for (int nCntPriority = 0; nCntPriority < PRIORITY_MAX; nCntPriority++)
	{
		// 先頭オブジェクト取得
		pObject = CObject::GetTop(nCntPriority);

		while (pObject != nullptr)
		{// オブジェクトが消えるまでループ
			pObjectNext = pObject->GetNext();

			if (pObject->GetType() != CObject::TYPE_ROTATIONFIELD)
			{// ギミックじゃなかったらスキップ
				pObject = pObjectNext;
				continue;
			}

			// ギミックだったらキャスト
			pField = static_cast<CRotationField*>(pObject);
			break;
		}
	}

	for (int nCntPriority = 0; nCntPriority < PRIORITY_MAX; nCntPriority++)
	{
		// 先頭オブジェクト取得
		pObject = CObject::GetTop(nCntPriority);

		while (pObject != nullptr)
		{// オブジェクトが消えるまでループ
			pObjectNext = pObject->GetNext();

			if (pObject->GetType() != CObject::TYPE_SORTINGBOX)
			{// 仕分け箱じゃなかったらスキップ
				pObject = pObjectNext;
				continue;
			}

			// 仕分け箱だったらキャスト
			pSortingBox = static_cast<CSortingBox*>(pObject);

			// ローカル変数
			D3DXVECTOR3 myPos = pSortingBox->GetPosition();
			myPos = myPos + pSortingBox->GetCollisionOffSet();
			D3DXVECTOR3 myRot = GetRotation();
			D3DXVECTOR3 mySize = pSortingBox->GetCollisionSize();
			bool isCollision = false;

			// 計算用マトリックス
			D3DXMATRIX TargetmtxRot;

			// マトリックスの初期化
			D3DXMatrixIdentity(&TargetmtxRot);

			// 向きを算出
			D3DXMatrixRotationYawPitchRoll(&TargetmtxRot, myRot.y, myRot.x, myRot.z);

			// 対象の矩形の各軸ベクトル
			D3DXVECTOR3 TargetAxisXNor = { TargetmtxRot._11, TargetmtxRot._12, TargetmtxRot._13 },	// X軸
				TargetAxisX = TargetAxisXNor * mySize.x;
			D3DXVECTOR3 TargetAxisYNor = { TargetmtxRot._21, TargetmtxRot._22, TargetmtxRot._23 },	// Y軸
				TargetAxisY = TargetAxisYNor * mySize.y;
			D3DXVECTOR3 TargetAxisZNor = { TargetmtxRot._31, TargetmtxRot._32, TargetmtxRot._33 },	// Z軸
				TargetAxisZ = TargetAxisZNor * mySize.z;

			// 自分と対象の中心点とのベクトル
			D3DXVECTOR3 Distance = m_pos - myPos;

			// ローカル座標
			D3DXVECTOR3 MyCenter = D3DXVECTOR3(D3DXVec3Dot(&Distance, &TargetAxisXNor),
				D3DXVec3Dot(&Distance, &TargetAxisYNor),
				D3DXVec3Dot(&Distance, &TargetAxisZNor));

			// 交点
			D3DXVECTOR3 Intersection;

			// クランプ処理
			Intersection.x = max(-mySize.x, min(mySize.x, MyCenter.x));
			Intersection.y = max(-mySize.y, min(mySize.y, MyCenter.y));
			Intersection.z = max(-mySize.z, min(mySize.z, MyCenter.z));

			// 距離
			D3DXVECTOR3 diff = MyCenter - Intersection;
			float fDiff = D3DXVec3LengthSq(&diff);

			if (fDiff <= 0.0f)
			{// セーフティ
				fDiff += 0.0001f;
			}

			if (fDiff < (m_fRadius * m_fRadius))
			{
				m_isShoot = true;
				COLOR_TYPE type = pSortingBox->GetColorType();

				pSound->Play(CSound::SOUND_LABEL_SHOOT_SE_000);
				if (type == m_coltype)
				{
					pManager->AddNumScore(10 * m_fScl);
					pField->SetState(CRotationField::STATE_HAPPY, 30);
				}
				else
				{
					pManager->AddNumScore(-(10 * m_fScl) * 0.5f);
					pField->SetState(CRotationField::STATE_SAD, 30);
				}

				return true;
			}

			// 次のオブジェクトへ
			pObject = pObjectNext;
		}
	}

	// 衝突判定情報を返す
	return isCollision;
}

//=============================================================================
// サイズ変更処理
//=============================================================================
void CBall::Resize(void)
{
	m_fScl = m_fScl + 1.0f;
	m_scl = D3DXVECTOR3(m_fScl, m_fScl, m_fScl);
	m_fRadius = m_fBaseRadius * m_fScl;
	m_fCircle = (D3DX_PI * 2.0f) * m_fRadius;

	if (m_pSphere_Shape != nullptr)
	{
		// 形状の大きさを更新し、質量と慣性も合わせる
		m_pSphere_Shape->setGeometry(physx::PxSphereGeometry(m_fRadius));
		UpdateMass();
	}
}

//=============================================================================
// 質量と慣性の更新
//=============================================================================
void CBall::UpdateMass(void)
{
	if (m_pRigid_Dynamic == nullptr)
	{
		return;
	}

	// 質量は半径に比例させる。setMass だけだと慣性が (1,1,1) のまま残るので、形状から慣性も計算し直す
	physx::PxRigidBodyExt::setMassAndUpdateInertia(*m_pRigid_Dynamic, m_fRadius);
}