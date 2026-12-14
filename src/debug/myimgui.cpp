//=============================================================================
//
//	ImGuiを扱うためのクラス [myimgui.cpp]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "core/main.h"
#include "debug/myimgui.h"
#include "core/manager.h"
#include "core/renderer.h"
#include "scene/game.h"
#include "object/object.h"

#include "game/actor/player.h"
#include "game/stage/field.h"
#include "game/gimmick/gimmick.h"
#include "game/gimmick/rotationgimmick.h"

//=============================================================================
// コンストラクタ
//=============================================================================
CMyImGui::CMyImGui()
{

}

//=============================================================================
// デストラクタ
//=============================================================================
CMyImGui::~CMyImGui()
{
	
}

//=============================================================================
// 初期化
//=============================================================================
HRESULT CMyImGui::Init(HWND hWnd)
{
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// バージョンの確認
	IMGUI_CHECKVERSION();

	// コンテキストの作成
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;	// キーボードによるナビゲーションの有効化
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;	// コントローラーによるナビゲーションの有効化
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;		// ドッキングを有効化

	// スタイルの設定
	ImGui::StyleColorsDark();

	// バックエンド設定の初期化
	ImGui_ImplWin32_Init(hWnd);
	ImGui_ImplDX9_Init(pDevice);

	return S_OK;
}

//=============================================================================
// 終了
//=============================================================================
void CMyImGui::Uninit(void)
{
	// ImGuiの破棄
	ImGui_ImplDX9_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

//=============================================================================
// 更新
//=============================================================================
void CMyImGui::Update(void)
{
#if _DEBUG
	// マネージャー取得
	CManager* pManager = CManager::GetInstance();

	// フレームの開始
	ImGui_ImplDX9_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	// オブジェクト情報の操作
	ImGui::Begin("Gimmick");

	// オブジェクト情報取得
	CObject* pObject = nullptr;
	CObject* pObjectNext = nullptr;
	CRotationGimmick* pRotGimmickDiff = nullptr;
	CRotationGimmick* pRotGimmick = nullptr;
	static int nSelectGimmick = 0;
	int nCntGimmick = 0;
	static bool isSelect = false;
	bool isStopLoop = false;

	for (int nCntPriority = 0; nCntPriority < PRIORITY_MAX; nCntPriority++)
	{
		// 先頭オブジェクト取得
		pObject = CObject::GetTop(nCntPriority);

		while (pObject != nullptr)
		{// オブジェクトが消えるまでループ
			pObjectNext = pObject->GetNext();

			if (pObject->GetType() != CObject::TYPE_GIMMICK)
			{// ギミックじゃなかったらスキップ
				pObject = pObjectNext;
				continue;
			}

			// ギミックだったらキャスト
			pRotGimmickDiff = static_cast<CRotationGimmick*>(pObject);

			// 白くする
			pRotGimmickDiff->SetColor(COLOR_WHITE);

			if (nCntGimmick == nSelectGimmick)
			{// お目当てのオブジェクトだったら保存
				pRotGimmick = pRotGimmickDiff;
			}

			// 見つけた数をカウント
			nCntGimmick++;

			// 次のオブジェクトへ
			pObject = pObjectNext;
		}
	}

	// 今の行取得？
	float spacing = ImGui::GetStyle().ItemInnerSpacing.x;

	// 左多印
	if (ImGui::ArrowButton("##left", ImGuiDir_Left) == true)
	{
		if (nSelectGimmick > 0)
		{
			nSelectGimmick--;
		}
	}
	ImGui::SameLine(0.0f, spacing);

	// 右矢印
	if (ImGui::ArrowButton("##right", ImGuiDir_Right) == true)
	{
		nSelectGimmick++;
	}
	ImGui::SameLine(0.0f, spacing);

	// 選択中Idx
	ImGui::Text("%d", nSelectGimmick);

	if (pRotGimmick != nullptr)
	{
		D3DXVECTOR3 gimmickPos = {}, gimmickRot = {};

		// 位置と半径と重力取得
		gimmickPos = pRotGimmick->GetPosition();
		gimmickRot = pRotGimmick->GetRotation();

		// 変更
		ImGui::DragFloat3("GimmickPosition", gimmickPos);
		ImGui::SliderFloat3("GimmickRotation", gimmickRot, -D3DX_PI, D3DX_PI);

		// 設定
		pRotGimmick->SetPosition(gimmickPos);
		pRotGimmick->SetRotation(gimmickRot);
		pRotGimmick->SetColor(D3DXCOLOR(0.0f, 1.0f, 0.0f, 1.0f));

		if (ImGui::Button("Delete"))
		{// 消します
			pRotGimmick->Uninit();
		}
	}

	// 生成ボタン
	if (ImGui::Button("Create") == true)
	{
		CRotationGimmick::Create(INIT_D3DXVEC3, INIT_D3DXVEC3, 150.0f, 12.5f, 50.0f, "data//MODEL//sortingbox000.x");
	}

	// オブジェクト設定終了
	ImGui::End();

	// オブジェクト情報の操作
	ImGui::Begin("Field");

	// オブジェクト情報取得
	CField* pFieldDiff = nullptr;
	CField* pField = nullptr;
	static int nSelectField = 0;
	int nCntField = 0;

	for (int nCntPriority = 0; nCntPriority < PRIORITY_MAX; nCntPriority++)
	{
		// 先頭オブジェクト取得
		pObject = CObject::GetTop(nCntPriority);

		while (pObject != nullptr)
		{// オブジェクトが消えるまでループ
			pObjectNext = pObject->GetNext();

			if (pObject->GetType() != CObject::TYPE_FIELD)
			{// ギミックじゃなかったらスキップ
				pObject = pObjectNext;
				continue;
			}

			// ギミックだったらキャスト
			pFieldDiff = static_cast<CField*>(pObject);

			// 白くする
			pFieldDiff->SetColor(COLOR_WHITE);

			if (nCntField == nSelectField)
			{// お目当てのオブジェクトだったら保存
				pField = pFieldDiff;
			}

			// 見つけた数をカウント
			nCntField++;

			// 次のオブジェクトへ
			pObject = pObjectNext;
		}
	}

	// 今の行取得？
	spacing = ImGui::GetStyle().ItemInnerSpacing.x;

	// 左多印
	if (ImGui::ArrowButton("##left", ImGuiDir_Left) == true)
	{
		if (nSelectField > 0)
		{
			nSelectField--;
		}
	}
	ImGui::SameLine(0.0f, spacing);

	// 右矢印
	if (ImGui::ArrowButton("##right", ImGuiDir_Right) == true)
	{
		nSelectField++;
	}
	ImGui::SameLine(0.0f, spacing);

	// 選択中Idx
	ImGui::Text("%d", nSelectField);

	if (pField != nullptr)
	{
		D3DXVECTOR3 fieldPos = {}, fieldRot = {}, fieldSize = {};

		// 位置と半径と重力取得
		fieldPos = pField->GetPosition();
		fieldRot = pField->GetRotation();
		fieldSize = pField->GetSize();

		// 変更
		ImGui::DragFloat3("FieldPosition", fieldPos);
		ImGui::SliderFloat3("FieldRotation", fieldRot, -D3DX_PI, D3DX_PI);
		ImGui::DragFloat3("FieldSize", fieldSize);

		// 設定
		pField->SetPosition(fieldPos);
		pField->SetRotation(fieldRot);
		pField->SetSize(fieldSize.x, fieldSize.y, fieldSize.z);
		pField->SetGeometry(fieldSize);
		pField->SetColor(D3DXCOLOR(0.0f, 1.0f, 0.0f, 1.0f));

		if (ImGui::Button("Delete"))
		{// 消します
			pField->Uninit();
		}
	}

	// 生成ボタン
	if (ImGui::Button("Create") == true)
	{
		CField::Create(INIT_D3DXVEC3, INIT_D3DXVEC3, 100.0f, 100.0f, "data//TEXTURE//field000.x");
	}

	// オブジェクト設定終了
	ImGui::End();

	// フレーム終了
	ImGui::EndFrame();
#endif
}

//=============================================================================
// 描画
//=============================================================================
void CMyImGui::Draw(void)
{
#ifdef _DEBUG
	// デバイスの取得
	CManager* pManager = CManager::GetInstance();
	CRenderer* pRenderer = pManager->GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// レンダーステート設定
	pDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
	pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	pDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);

	// 描画
	ImGui::Render();
	ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());

	// レンダーステートリセット
	pDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
	pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	pDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
#endif // _DEBUG
}