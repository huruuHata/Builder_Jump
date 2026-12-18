
#define _USING_V110_SDK71_ 1

#include "GameUI.h"

using namespace KeyString;

void GameUI::Initialize()
{
	// UI設定ファイル読込

	json data = FileCheck::FileOpenCheck(FILE_GAME_UI);

	BaseUI::InitializeImage(m_key_explain, data, "Key");
	BaseUI::InitializeImage(m_build_explain, data, "Build");
	BaseUI::InitializeImage(m_clear_explain, data, "Clear");
	BaseUI::InitializeImage(m_game_clear_explain, data, "GameClear");
	BaseUI::InitializeImage(m_coin_explain, data, "Coin");
}

void GameUI::Draw(Engine* pEngine, const int cam_y)
{
	DrawUI(pEngine, m_build_explain, cam_y);
	DrawUI(pEngine, m_key_explain, cam_y);
	DrawUI(pEngine, m_clear_explain, cam_y);
	DrawUI(pEngine, m_game_clear_explain, cam_y);
	DrawUI(pEngine, m_coin_explain, cam_y);
}

