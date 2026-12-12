
//UIの基底クラス UIの描画と初期化用の関数を保有する

#pragma once

#include "..\\..\\..\\GameBase.h"
#include "..\\..\\Engine\\Vector2Int\\Vector2Int.h"
#include "..\\..\\Engine\\FileCheck\\FileCheck.h"

class BaseUI
{
public:

	struct UIData
	{
		std::string filename;
		Vector2Int draw_pos;
		int image_width;
		int image_height;
		int draw_width;
		int draw_height;
		int alpha;
	};

protected:

	//UIData, json, キー
	void InitializeImage(UIData& ui_data, json& data, const std::string& key);

	void DrawUI(Engine* pEngine, const UIData& ui, const int cam_y = 0);

	void TelopDrop(UIData& telop, const int drop_speed);
};
