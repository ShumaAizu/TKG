//=============================================================================
//
//	フィールドクラス [rotation_field.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "rotation_field.h"
#include "manager.h"
#include "renderer.h"
#include "texture.h"
#include "object.h"
#include "input.h"

#include "obstacle.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define SPEED				(0.0015f)			// 回転速度
#define ROT_RESTRICTIONS	(D3DX_PI * 0.15f)	// 角度制限

//=============================================================================
// 生成
//=============================================================================
CRotationField* CRotationField::Create(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const float fWidth,
	const float fDepth,
	const char* pFileName)
{
	// 最大チェック
	if (GetNumAll() >= MAX_OBJECT)
	{// これ以上生成できなければ
		// NULLを返し終了
		return NULL;
	}

	// ローカル変数宣言
	CRotationField* pField = NULL;		// ポインタ保存用

	// 回転フィールドのインスタンス生成
	pField = new CRotationField;

	// 初期化処理
	pField->Init(pos, rot, fWidth, fDepth, pFileName);

	// 生成したオブジェクトのポインタを返す
	return pField;
}

//=============================================================================
// コンストラクタ
//=============================================================================
CRotationField::CRotationField(int nPriority) : CField(nPriority)
{
	// メンバ変数の初期化
	m_move = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_state = STATE_NORMAL;
	m_nStateCounter = 0;
}

//=============================================================================
// デストラクタ
//=============================================================================
CRotationField::~CRotationField()
{

}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CRotationField::Init(void)
{
	return S_OK;
}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CRotationField::Init(const D3DXVECTOR3 pos,
	const D3DXVECTOR3 rot,
	const float fWidth,
	const float fDepth,
	const char* pTexFile)
{
	// 各種値設定
	m_move = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_state = STATE_NORMAL;
	m_nStateCounter = 90;
	CField::Init(pos, rot, fWidth, fDepth, pTexFile);
	//CObstacle::Create(D3DXVECTOR3(0.0f, 150.0f, 0.0f), INIT_D3DXVEC3, &m_mtxWorld, "data//MODEL//testbox000.x");

	SetUV(D3DXVECTOR2(0.0f, 0.0f), D3DXVECTOR2(0.25f, 1.0f));

	SetType(TYPE_ROTATIONFIELD);

	return S_OK;
}

//=============================================================================
// 終了
//=============================================================================
void CRotationField::Uninit(void)
{
	// 終了処理
	CField::Uninit();
}

//=============================================================================
// 更新
//=============================================================================
void CRotationField::Update(void)
{
	// デバイス取得
	CManager* pManager = CManager::GetInstance();
	CInputKeyboard* pInputKeyboard = pManager->GetInputKeyboard();
	CInputJoypad* pInputJoypad = pManager->GetInputJoypad();

	m_nStateCounter--;
	if (m_nStateCounter < 0)
	{
		switch (m_state)
		{
		case STATE_NORMAL:
			SetState(STATE_BLINK, 15);
			break;

		case STATE_BLINK:
			SetState(STATE_NORMAL, 150);
			break;

		case STATE_HAPPY:
			SetState(STATE_NORMAL, 150);
			break;

		case STATE_SAD:
			SetState(STATE_NORMAL, 150);
			break;
		}
	}

	// ローカル変数
	D3DXVECTOR3 pos = GetPosition();
	D3DXVECTOR3 rot = GetRotation();

	// 入力
	D3DXVECTOR3 KeyboardMove = { 0.0f, 0.0f, 0.0f };

	if (pInputKeyboard->GetPress(DIK_A) == true || pInputJoypad->GetPress(CInputJoypad::KEY::KEY_LEFT) == true)
	{// Aキーが押された
		KeyboardMove.z += 1.0f;
	}

	if (pInputKeyboard->GetPress(DIK_D) == true || pInputJoypad->GetPress(CInputJoypad::KEY::KEY_RIGHT) == true)
	{// Dキーが押された
		KeyboardMove.z += -1.0f;
	}

	if (pInputKeyboard->GetPress(DIK_W) == true || pInputJoypad->GetPress(CInputJoypad::KEY::KEY_UP) == true)
	{// Wキーが押された
		KeyboardMove.x += 1.0f;
	}

	if (pInputKeyboard->GetPress(DIK_S) == true || pInputJoypad->GetPress(CInputJoypad::KEY::KEY_DOWN) == true)
	{// Sキーが押された
		KeyboardMove.x += -1.0f;
	}

	// スティックの値をもらう(使っていたら優先)
	if (pInputJoypad->GetStickLeft(&KeyboardMove.z, &KeyboardMove.x))
	{// 反転させる
		KeyboardMove.z = -KeyboardMove.z;
	}

	// 移動ベクトルを正規化
	D3DXVec3Normalize(&KeyboardMove, &KeyboardMove);

	// 移動総量
	float fMoveKeyboard = D3DXVec3Length(&KeyboardMove);

	if (fMoveKeyboard != 0.0f)
	{// 移動していたら
		// 移動量の更新
		m_move.x += KeyboardMove.x * SPEED;
		m_move.z += KeyboardMove.z * SPEED;
	}

	// 慣性
	m_move.x += (0.0f - m_move.x) * 0.075f;
	m_move.z += (0.0f - m_move.z) * 0.075f;

	// 向きに加算
	rot += m_move;

	if (rot.x > ROT_RESTRICTIONS)
	{
		rot.x = ROT_RESTRICTIONS;
	}

	if (rot.x < -ROT_RESTRICTIONS)
	{
		rot.x = -ROT_RESTRICTIONS;
	}

	if (rot.z > ROT_RESTRICTIONS)
	{
		rot.z = ROT_RESTRICTIONS;
	}

	if (rot.z < -ROT_RESTRICTIONS)
	{
		rot.z = -ROT_RESTRICTIONS;
	}

	// 向き補正
	rot.x = NumCirculation(rot.x, -D3DX_PI, D3DX_PI);
	rot.z = NumCirculation(rot.z, -D3DX_PI, D3DX_PI);

	// 向きからクォータニオンを生成
	D3DXQUATERNION quat;
	D3DXQuaternionRotationYawPitchRoll(&quat, rot.y, rot.x, rot.z);

	// 姿勢を作成
	physx::PxVec3 Position = physx::PxVec3(pos.x, pos.y, pos.z);
	physx::PxQuat Quat = physx::PxQuat(quat.x, quat.y, quat.z, quat.w);
	physx::PxTransform pose = physx::PxTransform(Position, Quat);

	// 姿勢を更新
	m_pRigid_Dynamic->setKinematicTarget(pose);

	// 位置と向きの再設定
	SetPosition(pos);
	SetRotation(rot);

	// 更新処理
	CField::Update();
}

//=============================================================================
// 描画
//=============================================================================
void CRotationField::Draw(void)
{
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);		// ライトを無効にする

	// 描画処理
	CField::Draw();

	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);		// ライトを有効にする
}

//=============================================================================
// 状態変更
//=============================================================================
void CRotationField::SetState(const STATE state, const int nCounter)
{
	m_state = state;
	m_nStateCounter = nCounter;

	switch (m_state)
	{
	case STATE_NORMAL:
		SetUV(D3DXVECTOR2(0.0f, 0.0f), D3DXVECTOR2(0.25f, 1.0f));
		break;

	case STATE_BLINK:
		SetUV(D3DXVECTOR2(0.25f, 0.0f), D3DXVECTOR2(0.5f, 1.0f));
		break;

	case STATE_HAPPY:
		SetUV(D3DXVECTOR2(0.5f, 0.0f), D3DXVECTOR2(0.75f, 1.0f));
		break;

	case STATE_SAD:
		SetUV(D3DXVECTOR2(0.75f, 0.0f), D3DXVECTOR2(1.0f, 1.0f));
		break;
	}
}