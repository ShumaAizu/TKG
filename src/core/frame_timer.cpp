//=============================================================================
//
//	フレームタイマークラス [frame_timer.cpp]
//	Author : SHUMA AIZU
//
//=============================================================================

//*****************************************************************************
// インクルードヘッダー
//*****************************************************************************
#include "core/frame_timer.h"

//=============================================================================
// コンストラクタ
//=============================================================================
CFrameTimer::CFrameTimer()
{
	m_llFrequency = 1;
	m_llFrameInterval = 0;
	m_llLastFrame = 0;
	m_llLastFpsTime = 0;
	m_nFrameCount = 0;
	m_nFps = 0;
}

//=============================================================================
// デストラクタ
//=============================================================================
CFrameTimer::~CFrameTimer()
{

}

//=============================================================================
// 初期化
//=============================================================================
void CFrameTimer::Init(const int nTargetFps)
{
	LARGE_INTEGER frequency;
	QueryPerformanceFrequency(&frequency);

	m_llFrequency = frequency.QuadPart;
	m_llFrameInterval = m_llFrequency / nTargetFps;
	m_llLastFrame = GetNow();
	m_llLastFpsTime = m_llLastFrame;
	m_nFrameCount = 0;
	m_nFps = 0;
}

//=============================================================================
// 時間を進める
//=============================================================================
bool CFrameTimer::Tick(float* pDeltaTime)
{
	LONGLONG llNow = GetNow();

	if (llNow - m_llLastFrame < m_llFrameInterval)
	{// まだ次のフレームの時間ではない
		return false;
	}

	// 経過時間(秒)
	float fDeltaTime = (float)(llNow - m_llLastFrame) / (float)m_llFrequency;
	if (fDeltaTime > MAX_DELTA_TIME)
	{
		fDeltaTime = MAX_DELTA_TIME;
	}

	m_llLastFrame = llNow;
	m_nFrameCount++;

	if (llNow - m_llLastFpsTime >= m_llFrequency / 2)
	{// 0.5秒ごとにFPSを計測
		m_nFps = (int)((LONGLONG)m_nFrameCount * m_llFrequency / (llNow - m_llLastFpsTime));
		m_llLastFpsTime = llNow;
		m_nFrameCount = 0;

		char aLog[64];
		sprintf_s(aLog, "%d\n", m_nFps);
		OutputDebugStringA(aLog);
	}

	if (pDeltaTime != nullptr)
	{
		*pDeltaTime = fDeltaTime;
	}

	return true;
}

//=============================================================================
// 現在時刻(カウント)の取得
//=============================================================================
LONGLONG CFrameTimer::GetNow(void) const
{
	LARGE_INTEGER counter;
	QueryPerformanceCounter(&counter);
	return counter.QuadPart;
}
