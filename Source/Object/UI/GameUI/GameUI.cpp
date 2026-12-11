
#define _USING_V110_SDK71_ 1

#include "GameUI.h"

using namespace KeyString;

void GameUI::Initialize()
{
	// UI設定ファイル読込

	json data = FileCheck::FileOpenCheck(FILE_GAME_UI);

	BaseUI::InitializeImage(m_hit_explain, data, "Hit");
	BaseUI::InitializeImage(m_fall_explain, data, "Fall");
	BaseUI::InitializeImage(m_key_explain, data, "Key");
	BaseUI::InitializeImage(m_jump_explain, data, "Jump");
	BaseUI::InitializeImage(m_gameclear_explain, data, "GameClear");
	BaseUI::InitializeImage(m_build_explain, data, "Build");
	BaseUI::InitializeImage(m_build_key_explain, data, "BuildKey");

	m_isDisplay = true;
}

void GameUI::Draw(Engine* pEngine, int map_no)
{
	DrawUI(pEngine, m_fall_explain);
	DrawUI(pEngine, m_key_explain);
	DrawUI(pEngine, m_jump_explain);
}

