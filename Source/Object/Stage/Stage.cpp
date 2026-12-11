#define _USING_V110_SDK71_ 1

#include "Stage.h"

using namespace std;
using namespace KeyString;
using namespace InputKey;

namespace
{
	constexpr int WINDOW_ROW = 15;
	constexpr int WINDOW_COL = 15;
};

void Stage::Initialize(const int map_no)
{
	json data = FileCheck::FileOpenCheck(FILE_STAGE);

	m_block_row = data["Block"]["Row"];
	m_block_col = data["Block"]["Col"];

	FileSetting(data, map_no);

	m_draw.image_width = data["Image"]["Width"];
	m_draw.image_height = data["Image"]["Height"];
	m_draw.draw_width = data["Draw"]["Width"];
	m_draw.draw_height = data["Draw"]["Height"];
	m_draw.chip_col = data["ChipCol"];

	m_draw.filename = data["Texture"];
	
	m_draw.position = Vector2Int(0, 0);
	m_draw.texture_num = 0;

	m_build_block_num = 2;

	m_is_put = false;

	m_cam_x = m_cam_y = 0;
}

void Stage::Update(Engine* pEngine)
{
	BuildInput input = ReadBuildInput(pEngine);
	ApplyBuildInput(input);
}

void Stage::Draw(Engine* pEngine, const DrawSet& draw)
{
	RECT sour, dest;

	// カメラ（画面左上）のワールドピクセル座標を求める例
	// プレイヤー中心にする場合：
	int cam_x = draw.position.x - (WINDOW_COL * m_draw.draw_width) / 2;
	int cam_y = draw.position.y - (WINDOW_ROW * m_draw.draw_height) / 2;

	// マップ外を映さないようクランプ（マップが画面より小さい場合は0）
	int max_cam_x = MaxInt(0, MAP_COL * m_draw.draw_width - WINDOW_ROW * m_draw.draw_width);
	int max_cam_y = MaxInt(0, MAP_ROW * m_draw.draw_height - WINDOW_COL * m_draw.draw_height);
	cam_x = ClampInt(cam_x, 0, max_cam_x);
	cam_y = ClampInt(cam_y, 0, max_cam_y);

	// タイル単位の開始インデックスと、ピクセル単位のスクロールずれ
	int start_col = cam_x / m_draw.draw_width;
	int start_row = cam_y / m_draw.draw_height;
	int remain_x = cam_x % m_draw.draw_width;
	int remain_y = cam_y % m_draw.draw_height;

	m_cam_x = cam_x;
	m_cam_y = cam_y;

	for (int i = 0; i <= WINDOW_ROW; i++) {
		int work_y = start_row + i;
		if (work_y < 0 || work_y >= MAP_ROW) continue;

		for (int j = 0; j <= WINDOW_COL; j++) {
			int work_x = start_col + j;
			if (work_x < 0 || work_x >= MAP_COL) continue;

			int chip_id = m_map_array[work_y][work_x];
			if (chip_id == 0) continue; // 0を空白にする場合

										// 転送元座標の計算
			int src_x = (chip_id % m_draw.chip_col) * m_draw.draw_width;
			int src_y = (chip_id / m_draw.chip_col) * m_draw.draw_height;
			SetRect(&sour, src_x, src_y, src_x + m_draw.draw_width, src_y + m_draw.draw_height);

			// 転送先座標の計算
			int dst_x = j * m_draw.draw_width - remain_x + m_start_pos.x;
			int dst_y = i * m_draw.draw_height - remain_y + m_start_pos.y;
			SetRect(&dest, dst_x, dst_y, dst_x + m_draw.draw_width, dst_y + m_draw.draw_height);

			pEngine->Blt(&dest, TEXTURE_STAGE, &sour);
		}
	}
}

//マップデータからプレイヤーの初期位置を取得
Vector2Int Stage::GetStartPlayerPosition() const
{
	return m_start_pos;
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

int Stage::GetCamX()
{
	return m_cam_x;
}

int Stage::GetCamY()
{
	return m_cam_y;
}

void Stage::FileSetting(json& data, const int map_no)
{
	fstream ifs_map;

	m_filename = data["Stages"][map_no];

	ifs_map.open(m_filename, std::ios::in);

	if (!ifs_map) {
		throw DxSystemException(DxSystemException::OM_FILE_OPEN_ERROR);
	}

	//ファイルからPlayerの初期位置を取得
	ifs_map >> m_start_pos.x;
	ifs_map >> m_start_pos.y;

	for (int i = 0; i < m_block_row; i++)
	{
		for (int j = 0; j < m_block_col; j++)
		{
			ifs_map >> m_map_array[i][j];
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
		input.selected_block = 2;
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

	int mx = input.mouse_x / m_draw.draw_width;
	int my = input.mouse_y / m_draw.draw_height;

	if (mx < 0 || mx >= m_block_col) return;
	if (my < 0 || my >= m_block_row) return;

	//何もないとこにのみ設置可能
	if(m_map_array[my][mx] == 0) 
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
