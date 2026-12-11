
#define _USING_V110_SDK71_ 1

#include "TitleUI.h"

using namespace KeyString;

namespace
{
	constexpr int ENTER_ALPHA_SPEED = 5;
	constexpr int JUMP_SPEED = 5;
	constexpr int JUMP_MAX_Y = 245;
	constexpr int TELOP_DROP_SPEED = 5;
};

void TitleUI::Initialize()
{
	// UI設定ファイル読込

	json data = FileCheck::FileOpenCheck(FILE_TITLE_UI);

	BaseUI::InitializeImage(m_chara, data, "Character");
	BaseUI::InitializeImage(m_enter, data, "Enter");
	BaseUI::InitializeImage(m_telop, data, "Telop");
	BaseUI::InitializeImage(m_gameclear, data, "GameClear");

	m_isMax_alpha = true;
	m_isMax_jump_height = false;

	m_jump_y = 0;
}

void TitleUI::Update()
{
	TelopDrop(m_telop, TELOP_DROP_SPEED);
	CharaJump();
	EnterFlash();
}

void TitleUI::Draw(Engine * pEngine, const bool isClear)
{
	DrawUI(pEngine, m_chara);
	DrawUI(pEngine, m_enter);
	DrawUI(pEngine, m_telop);

	if(isClear) DrawUI(pEngine, m_gameclear);
}


void TitleUI::CharaJump()
{
	if (m_isMax_jump_height)
	{
		m_chara.draw_pos.y += JUMP_SPEED;
		m_jump_y -= JUMP_SPEED;

		if (m_jump_y <= 0)
		{
			m_isMax_jump_height = false;
		}
	}
	else
	{
		m_chara.draw_pos.y -= JUMP_SPEED;
		m_jump_y += JUMP_SPEED;

		if (m_jump_y >= JUMP_MAX_Y)
		{
			m_isMax_jump_height = true;
		}
	}
}

void TitleUI::EnterFlash()
{
	if (m_isMax_alpha) m_enter.alpha -= ENTER_ALPHA_SPEED;
	else               m_enter.alpha += ENTER_ALPHA_SPEED;

	if (m_enter.alpha >= OPACITY) m_isMax_alpha = true;
	if (m_enter.alpha <= OPAQUE)  m_isMax_alpha = false;
}
