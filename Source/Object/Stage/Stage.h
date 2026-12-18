
//ステージの初期化、更新、描画を行う
//ステージに関係するデータのゲッターあり

#pragma once

#include<fstream>

#include "..\\..\\Object\\Base\\BaseObject\\BaseObject.h"
#include "..\\Engine\\FileCheck\\FileCheck.h"

class Stage : public BaseObject
{
public:

	void Initialize(const int map_no, const bool is_first_game);
	void Update(Engine* pEngine);
	void Draw(Engine* pEngine, const DrawSet& draw, const bool is_first_game);

	Field GetMapArray() const;

	int GetBlockWidth() const;
	int GetBlockHeight() const;

	static int ToMapX(const int pixel_x, const int block_width);
	static int ToMapY(const int pixel_y, const int block_height);

	void BuildSave();
	
	int GetCamX() const;
	int GetCamY() const;

	bool IsGameStart() const;

	enum
	{
		STAGE = 0,
		GOAL = 1,
		CANT_PASS = 2,
		BLOCK = 3,
		JAGGED_UP = 4,
		JAGGED_DOWN = 5,
		START = 6,
		PLAYER_BLOCK = 7,
		COIN = 8,
	};

	void CoinDelete(const int x, const int y);

private:

	void FileSetting(json& data, const int map_no, const bool is_first_game);

	int m_block_row;
	int m_block_col;

	// マップ配列の最大サイズ（実際の使用サイズはm_block_row/colで管理）
	static constexpr int MAP_ROW = 212;
	static constexpr int MAP_COL = 20;

	int m_map_array[MAP_ROW][MAP_COL];
	Vector2Int m_save_block_pos;

	std::string m_filename;

	// ビルド入力状態をまとめた構造体
	struct BuildInput
	{
		int  selected_block; // 選択中のブロック番号
		bool is_clicking;    // マウス左クリック中か
		int  mouse_x;        // マウスのピクセル座標 X
		int  mouse_y;        // マウスのピクセル座標 Y
	};

	BuildInput ReadBuildInput(Engine* pEngine) const;

	void ApplyBuildInput(const BuildInput& input);
	void BuildStartCheck();

	int m_build_block_num;

	int m_cam_x;
	int m_cam_y;

	int m_start_x;
	int m_start_y;
	int m_remain_y;
	int m_scroll_y;

	Timer m_start_timer;

	bool m_is_put;
	bool m_is_game_start;
	bool m_is_scroll_start;

	int ClampInt(int v, int lo, int hi) {
		if (v < lo) return lo;
		if (v > hi) return hi;
		return v;
	}

	int MaxInt(int a, int b) {
		return (a > b) ? a : b;
	}
};