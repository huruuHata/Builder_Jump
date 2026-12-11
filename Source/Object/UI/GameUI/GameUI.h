
#pragma once

#include "..\\..\\Base\\BaseUI\\BaseUI.h"

class GameUI : public BaseUI
{
public:

	void Initialize();
	void Draw(Engine* pEngine, int map_no);

private:

	UIData m_hit_explain;
	UIData m_fall_explain;
	UIData m_key_explain;
	UIData m_jump_explain;
	UIData m_gameclear_explain;
	UIData m_build_explain;
	UIData m_build_key_explain;

	bool m_isDisplay;
};