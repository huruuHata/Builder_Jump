//*****************************************************************************
//
// ゲームシーン
//
//*****************************************************************************

#define _USING_V110_SDK71_ 1

#include "SceneGame.h"

using namespace KeyString;
using namespace InputKey;
using namespace WindowSetting;
using namespace Common;

//=============================================================================
// コンストラクタ
// 引　数：Engine* エンジンクラスのアドレス
//=============================================================================
SceneGame::SceneGame(Engine *pEngine)
	: Scene(pEngine)
{

}

//=============================================================================
// デストラクタ
//=============================================================================
SceneGame::~SceneGame()
{
	Exit();
}

//=============================================================================
// シーンの実行時に１度だけ呼び出される開始処理関数
//=============================================================================
void SceneGame::Start()
{
	m_setting.SceneResourceSetting(m_pEngine, SCENE_GAME);

	SetBackColor(Color::WHITE);
	
	m_stage.Initialize(m_gameData.map_no, m_save.FirstLoadFile());
	m_player.Initialize(m_save.PosLoadFile(), m_save.CoinLoadFile());

	m_field = m_stage.GetMapArray();

	m_game_ui.Initialize();

	m_is_ready = false;
	m_is_once_timer = false;

	m_pEngine->PlayBGM();

	m_pEngine->AddFont(FONT_GOTHIC100);
}

//=============================================================================
// シーンの実行時に繰り返し呼び出される更新処理関数
//=============================================================================
void SceneGame::Update()
{
	m_pEngine->LoopBGM();

	m_delta.DeltaTimeCount();

	if (m_is_ready && !m_is_once_timer)
	{
		if(m_player.IsGrounded()) m_stage.Update(m_pEngine);
		m_field = m_stage.GetMapArray();

		if (!m_stage.IsGameStart()) return;

		m_player.Update(m_pEngine, m_stage, m_field, m_stage.GetBlockWidth(), m_stage.GetBlockHeight(), m_delta.GetDeltaTime());

		if (m_player.IsGoal())
		{
			m_nowSceneData.Set(SCENE_CLEAR);
			return;
		}
		if (m_player.IsGameover())
		{
			if (!m_is_once_timer)
			{
				m_timer_death_time.SetInterval(90);

				m_is_once_timer = true;
			}
		}
	}

	if (m_is_once_timer && m_timer_death_time.GetTiming())
	{
		m_nowSceneData.Set(SCENE_GAMEOVER);
	}

	m_is_ready = true;
}

//=============================================================================
// シーンの実行時に繰り返し呼び出される描画処理関数
//=============================================================================
void SceneGame::Draw()
{
	m_pEngine->SpriteBegin();

	m_stage.Draw(m_pEngine, m_player.GetDraw(), m_save.FirstLoadFile());
	m_game_ui.Draw(m_pEngine, m_stage.GetCamY());
	m_player.Draw(m_pEngine, m_stage.GetCamX(), m_stage.GetCamY());

	m_pEngine->DrawPrintf(0, 0, FONT_GOTHIC100, Color::YELLOW,"%d", m_player.GetCoinCount());

	m_pEngine->SpriteEnd();
}

//=============================================================================
// シーンの終了時に呼び出される終了処理関数
//=============================================================================
void SceneGame::Exit()
{
	m_setting.SceneResourceRelease(m_pEngine);

	m_save.PosSaveFile(m_player.GetPosition());
	m_save.CoinSaveFile(m_player.GetCoinCount());
	m_stage.BuildSave();
	m_save.FirstSaveFile(false);
}

//=============================================================================
// シーンの実行時に繰り返し呼び出されるポストエフェクト（シェーダー）準備関数
//=============================================================================
void SceneGame::PreparePostEffect()
{

}

//=============================================================================
// シーンの実行時に繰り返し呼び出される初心者用ポストエフェクト関数
//=============================================================================
void SceneGame::PostEffectForBeginners()
{

}

#ifndef IMGUI_DISABLE
//=============================================================================
// 日本語入力用
//=============================================================================
void SceneGame::ImGuiFrameProcess()
{

}
#endif