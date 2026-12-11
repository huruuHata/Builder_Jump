
#pragma once

#include "..\\..\\Base\\BaseUI\\BaseUI.h"

class GameoverUI : public BaseUI
{
public:

	void Initialize();
	void Update();
	void Draw(Engine* pEngine);

private:

	UIData m_back;
	UIData m_telop;
};