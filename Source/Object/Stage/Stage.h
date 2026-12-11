
//ステージの初期化、更新、描画を行う
//ステージに関係するデータのゲッターあり

#pragma once

#include<fstream>

#include "..\\..\\Object\\Base\\BaseObject\\BaseObject.h"
#include "..\\Engine\\FileCheck\\FileCheck.h"

class Stage : public BaseObject
{
public:

	void Initialize(const int map_no);
	void Update(Engine* pEngine);
	void Draw(Engine* pEngine, const DrawSet& draw);

	Vector2Int GetStartPlayerPosition() const;
	Field GetMapArray() const;

	int GetBlockWidth() const;
	int GetBlockHeight() const;

	static int ToMapX(const int pixel_x, const int block_width);
	static int ToMapY(const int pixel_y, const int block_height);

	void BuildSave();
	void ResetBuild();

	int GetCamX();
	int GetCamY();

	enum
	{
		STAGE = 0,
		GOAL = 1,
		CANT_PASS = 2,
		BLOCK = 3,
		JAGGED_UP = 4,
		JAGGED_DOWN = 5,
		START = 6,
	};

private:

	//通常ゲームモード用

	void FileSetting(json& data, const int map_no);

	int m_block_row;
	int m_block_col;

	Vector2Int m_start_pos;

	// マップ配列の最大サイズ（実際の使用サイズはm_block_row/colで管理）
	static constexpr int MAP_ROW = 86;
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

	bool m_is_put;

	int ClampInt(int v, int lo, int hi) {
		if (v < lo) return lo;
		if (v > hi) return hi;
		return v;
	}

	int MaxInt(int a, int b) {
		return (a > b) ? a : b;
	}
};