
#define _USING_V110_SDK71_ 1

#include "ClearUI.h"

using namespace KeyString;

namespace
{
	constexpr int TELOP_DROP_SPEED = 10;
	constexpr int FADE_IN_SPEED = 5;
};

void ClearUI::Initialize()
{
	// UI設定ファイル読込

	json data = FileCheck::FileOpenCheck(FILE_CLEAR_UI);

	BaseUI::InitializeImage(m_back, data, "Back");
	BaseUI::InitializeImage(m_telop, data, "Telop");		
	BaseUI::InitializeImage(m_gameclear, data, "GameClear");
	BaseUI::InitializeImage(m_gameclear_text, data, "GameClearText"); 
}

void ClearUI::Update()
{
	if (m_state == State::StageClear)
	{
		TelopDrop(m_telop, TELOP_DROP_SPEED);
	}
	else if (m_state == State::GameClear)
	{
		FadeIn();
	}
}

void ClearUI::Draw(Engine * pEngine)
{
	if (m_state == State::StageClear)
	{
		DrawUI(pEngine, m_back);
		DrawUI(pEngine, m_telop);
	}
	else if (m_state == State::GameClear)
	{
		DrawUI(pEngine, m_gameclear);
		DrawUI(pEngine, m_gameclear_text);
	}

}

void ClearUI::ChangeState(State change_state)
{
	m_state = change_state;
}

ClearUI::State ClearUI::GetState()
{
	return m_state;
}

void ClearUI::FadeIn()
{
	if (m_gameclear_text.alpha < OPACITY) m_gameclear_text.alpha += FADE_IN_SPEED;
}
