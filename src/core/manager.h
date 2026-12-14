//=============================================================================
//
//	マネージャクラス [manager.h]
//	Author : SHUMA AIZU
// 
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _MANAGER_H_
#define _MANAGER_H_

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "object/object.h"
#include "scene/scene.h"

//*****************************************************************************
// 前方宣言
//*****************************************************************************
class CRenderer;			// レンダラークラス
class CInputKeyboard;		// キーボードクラス
class CInputMouse;			// マウスクラス
class CInputJoypad;			// ジョイパッドクラス
class CSound;				// サウンドクラス
class CTexture;				// テクスチャクラス
class CCamera;				// カメラクラス
class CFreeCamera;			// フリーカメラクラス
class CLight;				// ライトクラス
class CScore;				// スコアクラス
class CTimer;				// タイマークラス

class CObject3D;			// オブジェクト3Dクラス

class CObjectLoader;		// オブジェクトローダークラス

class CMyImGui;				// ImGuiクラス
class CCanvas;				// キャンバスクラス

class CBatchingEffect;		// バッチ描画エフェクト

class CFade;				// フェードクラス
class CPause;				// ポーズクラス

class CTcpClient;			// クライアントクラス

class CPhysicsWorld;		// 物理ワールドクラス

//*****************************************************************************
// マネージャクラスの定義
//*****************************************************************************
class CManager
{
public:
	HRESULT Init(HINSTANCE hInstance, HWND hWnd, BOOL bWindow);
	void Uninit(void);
	void Update(const float fDeltaTime);
	void Draw(void);

	static CManager* GetInstance(void);

	CRenderer* GetRenderer(void) const { return m_pRenderer; }
	CInputKeyboard* GetInputKeyboard(void) const { return m_pInputKeyboard; }
	CInputMouse* GetInputMouse(void) const { return m_pInputMouse; }
	CInputJoypad* GetInputJoypad(void) const { return m_pInputJoypad; }
	CSound* GetSound(void) const { return m_pSound; }
	CTexture* GetTextrue(void) const { return m_pTexture; }
	CCamera* GetCamera(void) const { return m_pCamera; }
	CLight* GetLight(void) const { return m_pLight; }
	CScore* GetScore(void) const { return m_pScore; }
	CObject3D* GetObject3D(void) const { return m_pObject3D; }

	CMyImGui* GetImGui(void) const { return m_pImGui; }
	CCanvas* GetCanvas(void) const { return m_pCanvas; }
	CBatchingEffect* GetBatchingEffect(void) const { return m_pBatchingEffect; }

	CFade* GetFade(void) const { return m_pFade; }
	CPause* GetPause(void) const { return m_pPause; }

	void SetMode(CScene::MODE mode);
	CScene::MODE GetMode(void);

	CTcpClient* GetTcpClient(void) { return m_pTcpClient; }

	CPhysicsWorld* GetPhysicsWorld(void) const { return m_pPhysicsWorld; }
	float GetDeltaTime(void) const { return m_fDeltaTime; }

	int GetNumScore(void) const { return m_nScore; }
	void SetNumScore(const int nScore) { m_nScore = nScore; }
	void AddNumScore(const int nValue) { m_nScore += nValue; }

private:
	CManager();
	~CManager();

	void RankingTest(void);

	CRenderer* m_pRenderer;				// レンダラーへのポインタ
	CInputKeyboard* m_pInputKeyboard;	// キーボードへのポインタ
	CInputMouse* m_pInputMouse;			// マウスへのポインタ
	CInputJoypad* m_pInputJoypad;		// ジョイパッドへのポインタ
	CSound* m_pSound;					// サウンドへのポインタ
	CTexture* m_pTexture;				// テクスチャへのポインタ
	CCamera* m_pCamera;					// カメラへのポインタ
	CLight* m_pLight;					// ライトへのポインタ
	CScore* m_pScore;					// スコアへのポインタ
	CTimer* m_pTimer;					// タイマーへのポインタ
	CObject3D* m_pObject3D;				// オブジェクト3Dへのポインタ

	CObjectLoader* m_pObjectLoader;		// オブジェクトローダーへのポインタ

	CScene* m_pScene;					// シーンへのポインタ
	CMyImGui* m_pImGui;					// ImGuiへのポインタ
	CCanvas* m_pCanvas;					// キャンバスへのポインタ

	CBatchingEffect* m_pBatchingEffect;	// バッチ描画エフェクトへのポインタ

	CFade* m_pFade;						// フェードへのポインタ
	CPause* m_pPause;					// ポーズへのポインタ

	CTcpClient* m_pTcpClient;			// クライアントへのポインタ

	CPhysicsWorld* m_pPhysicsWorld;		// 物理ワールドへのポインタ
	float m_fDeltaTime;					// 前フレームからの経過時間(秒)

	int m_nScore;		// スコアの値
};

#endif