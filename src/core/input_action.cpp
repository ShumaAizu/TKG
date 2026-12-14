//=============================================================================
//
//	入力アクション [input_action.cpp]
//	Author : SHUMA AIZU
//
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "core/input_action.h"
#include "core/input.h"
#include "core/manager.h"

//*****************************************************************************
// 割り当て表
//*****************************************************************************
namespace
{
	struct Binding
	{
		int nKey;					// キーボードのキー (DIK_*)
		CInputJoypad::KEY padKey;	// ジョイパッドのボタン
	};

	// ACTION の並びと同じ順に書く
	const Binding BINDINGS[CInputAction::ACTION_MAX] =
	{
		{ DIK_A,		CInputJoypad::KEY_LEFT },	// ACTION_LEFT
		{ DIK_D,		CInputJoypad::KEY_RIGHT },	// ACTION_RIGHT
		{ DIK_W,		CInputJoypad::KEY_UP },		// ACTION_UP
		{ DIK_S,		CInputJoypad::KEY_DOWN },	// ACTION_DOWN
		{ DIK_RETURN,	CInputJoypad::KEY_A },		// ACTION_DECIDE
		{ DIK_SPACE,	CInputJoypad::KEY_A },		// ACTION_JUMP
	};
}

//=============================================================================
// 押されているか
//=============================================================================
bool CInputAction::GetPress(const ACTION action)
{
	CManager* pManager = CManager::GetInstance();
	CInputKeyboard* pKeyboard = pManager->GetInputKeyboard();
	CInputJoypad* pJoypad = pManager->GetInputJoypad();
	const Binding& binding = BINDINGS[action];

	return (pKeyboard != nullptr && pKeyboard->GetPress(binding.nKey))
		|| (pJoypad != nullptr && pJoypad->GetPress(binding.padKey));
}

//=============================================================================
// 押された瞬間か
//=============================================================================
bool CInputAction::GetTrigger(const ACTION action)
{
	CManager* pManager = CManager::GetInstance();
	CInputKeyboard* pKeyboard = pManager->GetInputKeyboard();
	CInputJoypad* pJoypad = pManager->GetInputJoypad();
	const Binding& binding = BINDINGS[action];

	return (pKeyboard != nullptr && pKeyboard->GetTrigger(binding.nKey))
		|| (pJoypad != nullptr && pJoypad->GetTrigger(binding.padKey));
}
