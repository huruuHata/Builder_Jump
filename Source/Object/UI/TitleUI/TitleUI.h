
#pragma once

#include "..\\..\\Base\\BaseUI\\BaseUI.h"

class TitleUI : public BaseUI
{
public:

	void Initialize();
	void Update();
	void Draw(Engine* pEngine, const bool isClear);

private:

	UIData m_chara;
	UIData m_enter;
	UIData m_telop;
	UIData m_gameclear;

	void CharaJump();
	void EnterFlash();

	bool m_isMax_alpha;
	bool m_isMax_jump_height;

	int m_jump_y;
};