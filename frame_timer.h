//=============================================================================
//
//	フレームタイマークラス [frame_timer.h]
//	Author : SHUMA AIZU
//
//=============================================================================

//*****************************************************************************
// インクルードガード
//*****************************************************************************
#ifndef _FRAME_TIMER_H_
#define _FRAME_TIMER_H_

//*****************************************************************************
// フレームタイマークラス
// 決めたフレームレートで処理するタイミングと、前フレームからの経過時間(デルタタイム)を計る
//*****************************************************************************
class CFrameTimer
{
public:
	CFrameTimer();
	~CFrameTimer();

	void Init(const int nTargetFps);
	bool Tick(float* pDeltaTime);		// 次のフレームを処理する時間なら true を返し、経過時間(秒)を入れる

	int GetFps(void) const { return m_nFps; }

	static constexpr float MAX_DELTA_TIME = 0.1f;	// 経過時間の上限 (ブレークポイント等で止めた後の暴走防止)

private:
	LONGLONG GetNow(void) const;

	LONGLONG m_llFrequency;			// 1秒あたりのカウント数
	LONGLONG m_llFrameInterval;		// 1フレームの間隔(カウント)
	LONGLONG m_llLastFrame;			// 最後にフレームを処理した時刻
	LONGLONG m_llLastFpsTime;		// 最後にFPSを計測した時刻
	int m_nFrameCount;				// FPS計測用のフレーム数
	int m_nFps;						// 計測したFPS
};

#endif	// !_FRAME_TIMER_H_
