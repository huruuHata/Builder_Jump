
#pragma once

#include "..\\..\\Base\\BaseUI\\BaseUI.h"

class ClearUI : public BaseUI
{
public:

	void Initialize();

	enum class State
	{
		StageClear,
		GameClear,
	};

	void Update();
	void Draw(Engine* pEngine);

	void ChangeState(State change_state);
	State GetState();

private:

	void FadeIn();

	State m_state;

	UIData m_back;
	UIData m_telop;
	UIData m_gameclear;
	UIData m_gameclear_text;
};