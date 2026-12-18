
#pragma once

#include "..\\..\\Base\\BaseUI\\BaseUI.h"

class GameUI : public BaseUI
{
public:

	void Initialize();
	void Draw(Engine* pEngine, const int cam_y);

private:

	UIData m_key_explain;
	UIData m_jump_explain;
	UIData m_build_explain;
	UIData m_clear_explain;
	UIData m_game_clear_explain;
	UIData m_coin_explain;
};