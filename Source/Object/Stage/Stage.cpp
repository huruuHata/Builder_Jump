#define _USING_V110_SDK71_ 1

#include "Stage.h"

using namespace std;
using namespace KeyString;
using namespace InputKey;

namespace
{
	constexpr int WINDOW_ROW = 20;
	constexpr int WINDOW_COL = 20;
	constexpr int ADJUST_X = 0;
	constexpr int ADJUST_Y = 0;
	constexpr int START_CAM_Y = 1300;
	constexpr int SCROLL_SPEED = 50;
};

void Stage::Initialize(const int map_no, const bool is_first_game)
{
	json data = FileCheck::FileOpenCheck(FILE_STAGE);

	m_block_row = data["Block"]["Row"];
	m_block_col = data["Block"]["Col"];

	m_is_put = false;
	m_is_game_start = false;
	m_is_scroll_start = false;

	FileSetting(data, map_no, is_first_game);

	m_draw.image_width = data["Image"]["Width"];
	m_draw.image_height = data["Image"]["Height"];
	m_draw.draw_width = data["Draw"]["Width"];
	m_draw.draw_height = data["Draw"]["Height"];
	m_draw.chip_col = data["ChipCol"];

	m_draw.filename = data["Texture"];
	
	m_draw.position = Vector2Int(0, 0);
	m_draw.texture_num = 0;

	m_build_block_num = PLAYER_BLOCK;

	m_cam_x = m_cam_y = 0;

	m_start_x = 0;
	m_start_y = 0;
	m_remain_y = 0;

	m_scroll_y = START_CAM_Y;

	m_start_timer.SetInterval(1000);
}

void Stage::Update(Engine* pEngine)
{
	BuildInput input = ReadBuildInput(pEngine);
	ApplyBuildInput(input);
}

void Stage::Draw(Engine* pEngine, const DrawSet& draw, const bool is_first_game)
{
	RECT sour, dest;

	int x, y;

	// X方向は固定（スクロールずれなし・開始列も固定）
	// 必要に応じて基準となる固定列（例: 0 や MAP_COL / 2 など）に調整してください
	int remain_x = 0;
	int start_x = 0;

	// Y方向のみスクロールずれと描画開始位置を計算
	int remain_y = draw.position.y % m_draw.draw_height;
	if (remain_y < 0) remain_y += m_draw.draw_height;

	int start_y;

	if (!m_is_game_start)
	{
		if (is_first_game)
		{
			start_y = m_scroll_y / m_draw.draw_height - WINDOW_ROW / 2;

			if (m_start_timer.GetTiming())
			{
				m_is_scroll_start = true;
			}

			if (m_is_scroll_start)
			{
				if (draw.position.y > m_scroll_y) m_scroll_y += SCROLL_SPEED;
				else                              m_is_game_start = true;
			}
		}
		else
		{
			m_is_game_start = true;
			start_y = draw.position.y / m_draw.draw_height - WINDOW_ROW / 2;
		}
	}
	else
	{
		start_y = draw.position.y / m_draw.draw_height - WINDOW_ROW / 2;
	}

	for (int i = 0; i < WINDOW_ROW + 1; i++) 
	{
		for (int j = 0; j < WINDOW_COL + 1; j++)
		{
			// マップデータへのインデックスを計算
			int work_x = start_x + j;
			int work_y = start_y + i;

			// 巡回しないため、マップ範囲外は描画しない（配列外アクセス防止）
			if (work_x < 0 || work_x >= MAP_COL || work_y < 0 || work_y >= MAP_ROW) continue;
			
			// 転送元座標の計算
			x = (m_map_array[work_y][work_x] % m_draw.chip_col) * m_draw.draw_width;
			y = (m_map_array[work_y][work_x] / m_draw.chip_col) * m_draw.draw_height;

			SetRect(&sour, x, y, x + m_draw.draw_width, y + m_draw.draw_height);

			// 転送先座標の計算（Xは固定、Yのみずれを考慮）
			x = j * m_draw.draw_width - remain_x + ADJUST_X;
			y = i * m_draw.draw_height - remain_y + ADJUST_Y;

			SetRect(&dest, x, y, x + m_draw.draw_width, y + m_draw.draw_height);

			// 画面端の調整（Y方向のみずれ分を補正）
			if (i == 0) 
			{
				sour.top += remain_y;
				dest.top += remain_y;
			}

			if (i == WINDOW_ROW) 
			{
				sour.bottom -= (m_draw.draw_height - remain_y);
				dest.bottom -= (m_draw.draw_height - remain_y);
			}

			pEngine->Blt(&dest, TEXTURE_STAGE, &sour);
		}
	}

	// X方向（start_x 列目を ADJUST_X に置く基準）
	m_cam_x = start_x * m_draw.draw_width - ADJUST_X;

	// Y方向（start_y 行目と remain_y のずれを ADJUST_Y に置く基準）
	m_cam_y = start_y * m_draw.draw_height + remain_y - ADJUST_Y;

	m_start_x = start_x;
	m_start_y = start_y;
	m_remain_y = remain_y;
}

Field Stage::GetMapArray() const
{
	Field field{};

	for (int i = 0; i < m_block_row; i++)
	{
		for (int j = 0; j < m_block_col; j++)
		{
			field.map[i][j] = m_map_array[i][j];
		}
	}

	return field;
}

int Stage::GetBlockWidth() const
{
	return m_draw.draw_width;
}

int Stage::GetBlockHeight() const
{
	return m_draw.draw_height;
}

//ピクセル座標をマップ座標に変換
int Stage::ToMapX(const int pixel_x, const int block_width)
{
	return pixel_x / block_width;
}
int Stage::ToMapY(const int pixel_y, const int block_height)
{
	return pixel_y / block_height;
}

int Stage::GetCamX() const
{
	return m_cam_x;
}

int Stage::GetCamY() const
{
	return m_cam_y;
}

void Stage::CoinDelete(const int x, const int y)
{
	m_map_array[y][x] = 0;
}

void Stage::FileSetting(json& data, const int map_no, const bool is_first_game)
{
	fstream ifs_map;

	m_filename = data["Stages"][map_no];

	ifs_map.open(m_filename, std::ios::in);

	if (!ifs_map) {
		throw DxSystemException(DxSystemException::OM_FILE_OPEN_ERROR);
	}

	for (int i = 0; i < m_block_row; i++)
	{
		for (int j = 0; j < m_block_col; j++)
		{
			ifs_map >> m_map_array[i][j];

			if (m_map_array[i][j] == PLAYER_BLOCK)
			{
				if (is_first_game)
				{
					m_map_array[i][j] = 0;
				}
				else
				{
					m_is_put = true;
					m_save_block_pos = { j, i };
				}
			}
		}
	}

	ifs_map.close();
}

// ビルド入力を読み取る
Stage::BuildInput Stage::ReadBuildInput(Engine* pEngine) const
{
	BuildInput input{};
	input.selected_block = -1;

	if (pEngine->GetKeyStateSync(DIK_1))
	{
		input.selected_block = PLAYER_BLOCK;
	}

	input.is_clicking = pEngine->GetMouseButtonSync(DIK_LBUTTON);

	POINT point = pEngine->GetMousePosition();
	input.mouse_x = point.x;
	input.mouse_y = point.y;

	return input;
}

// 読み取った入力をマップ配列に反映する
void Stage::ApplyBuildInput(const BuildInput& input)
{
	// ブロック選択が変わっていれば更新
	if (input.selected_block >= 0)
	{
		m_build_block_num = input.selected_block;
	}

	if (!input.is_clicking) return;

	// スクリーン上のマウス座標をワールド座標へ変換（Stage::Draw と同じ基準）
	int world_x = (input.mouse_x - ADJUST_X) + m_start_x * m_draw.draw_width;
	int world_y = (input.mouse_y - ADJUST_Y) + m_remain_y + m_start_y * m_draw.draw_height;

	// ワールド座標からマップインデックスへ変換（負値時の丸めズレ対策）
	int mx = (world_x >= 0)
		? (world_x / m_draw.draw_width)
		: ((world_x - m_draw.draw_width + 1) / m_draw.draw_width);

	int my = (world_y >= 0)
		? (world_y / m_draw.draw_height)
		: ((world_y - m_draw.draw_height + 1) / m_draw.draw_height);

	if (mx < 0 || mx >= m_block_col) return;
	if (my < 0 || my >= m_block_row) return;

	// 何もないところにのみ設置可能
	if (m_map_array[my][mx] == 0)
	{
		if (!m_is_put)
		{
			m_is_put = true;
		}
		else
		{
			if (mx != m_save_block_pos.x || my != m_save_block_pos.y)
			{
				m_map_array[m_save_block_pos.y][m_save_block_pos.x] = 0;
			}
		}

		m_map_array[my][mx] = m_build_block_num;
		m_save_block_pos = { mx, my };
	}
}

void Stage::BuildStartCheck()
{
	for (int i = 0; i < m_block_row; i++)
	{
		for (int j = 0; j < m_block_col; j++)
		{
			if (m_map_array[i][j] == START)
			{
				m_map_array[i][j] = 0;
			}
		}
	}
}

void Stage::BuildSave()
{
	fstream ofs_map;

	ofs_map.open(m_filename, std::ios::out);
	if (!ofs_map) {
		throw DxSystemException(DxSystemException::OM_FILE_OPEN_ERROR);
	}

	// マップ配列を書き込む
	for (int i = 0; i < m_block_row; i++)
	{
		for (int j = 0; j < m_block_col; j++)
		{
			if (m_map_array[i][j] == START)
			{
				m_map_array[i][j] = 0;
			}

			ofs_map << m_map_array[i][j] << '	';
		}
		ofs_map << '\n'; // 行の終わりに改行を入れるとテキストとして見やすい
	}

	ofs_map.close();
}

bool Stage::IsGameStart() const
{
	return m_is_game_start;
}
