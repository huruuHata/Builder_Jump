
#define _USING_V110_SDK71_ 1

#include "GameoverUI.h"

using namespace KeyString;

namespace
{
	constexpr int TELOP_DROP_SPEED = 10;
};

void GameoverUI::Initialize()
{
	// UI設定ファイル読込

	json data = FileCheck::FileOpenCheck(FILE_GAMEOVER_UI);

	BaseUI::InitializeImage(m_back, data, "Back");
	BaseUI::InitializeImage(m_telop, data, "Telop");
}

void GameoverUI::Update()
{
	TelopDrop(m_telop, TELOP_DROP_SPEED);
}

void GameoverUI::Draw(Engine * pEngine)
{
	DrawUI(pEngine, m_back);
	DrawUI(pEngine, m_telop);
}