
#define _USING_V110_SDK71_ 1

#include "SaveGame.h"

using namespace KeyString;

void SaveGame::ClearSaveFile(const SaveData& data)
{
	json save = FileCheck::FileOpenCheck(FILE_SAVE); 

	save["IsGameClear"] = data.isGame_clear;
	save["IsAllClear"] = data.isAll_clear;

	std::ofstream file(FILE_SAVE);

	if (file.is_open()) 
	{
		file << save.dump(4);  //インデント幅４で整形出力
	}
}

void SaveGame::PosSaveFile(const Vector2Int player_pos)
{
	json save = FileCheck::FileOpenCheck(FILE_SAVE);

	save["StartPos"]["x"] = player_pos.x;
	save["StartPos"]["y"] = player_pos.y;

	std::ofstream file(FILE_SAVE);

	if (file.is_open())
	{
		file << save.dump(4);  //インデント幅４で整形出力
	}
}

void SaveGame::FirstSaveFile(const bool is_first_game)
{
	json save = FileCheck::FileOpenCheck(FILE_SAVE);

	save["IsFirstGame"] = is_first_game;

	std::ofstream file(FILE_SAVE);

	if (file.is_open())
	{ 
		file << save.dump(4);  //インデント幅４で整形出力
	}
}

void SaveGame::CoinSaveFile(const int coin_count)
{
	json save = FileCheck::FileOpenCheck(FILE_SAVE);

	save["CoinCount"] = coin_count;

	std::ofstream file(FILE_SAVE);

	if (file.is_open())
	{
		file << save.dump(4);  //インデント幅４で整形出力
	}
}

SaveGame::SaveData SaveGame::ClearLoadFile()
{
	SaveData data = {};

	std::ifstream file(FILE_SAVE);

	if (file.is_open()) 
	{
		try 
		{
			json save;
			file >> save;

			if (save.contains("IsGameClear"))
			{
				data.isGame_clear = save["IsGameClear"].get<bool>();
			}
			if (save.contains("IsAllClear"))
			{
				data.isAll_clear = save["IsAllClear"].get<bool>();
			}
		}
		catch (const json::exception& e) 
		{
			std::cerr << "JSONの読み込みに失敗しました: " << e.what() << std::endl;
		}
	}
	else 
	{
		std::cerr << "セーブファイルが開けませんでした" << std::endl;
	}

	return data;

}

Vector2Int SaveGame::PosLoadFile()
{
	SaveData data = {};

	std::ifstream file(FILE_SAVE);

	if (file.is_open())
	{
		try
		{
			json save;
			file >> save;

			if (save.contains("StartPos"))
			{
				data.player_pos = { save["StartPos"]["x"], save["StartPos"]["y"] };
			}
			
		}
		catch (const json::exception& e)
		{
			std::cerr << "JSONの読み込みに失敗しました: " << e.what() << std::endl;
		}
	}
	else
	{
		std::cerr << "セーブファイルが開けませんでした" << std::endl;
	}


	return data.player_pos;
}

bool SaveGame::FirstLoadFile()
{
	bool is_first_game = false;

	std::ifstream file(FILE_SAVE);

	if (file.is_open())
	{
		try
		{
			json save;
			file >> save;

			if (save.contains("IsFirstGame"))
			{
				is_first_game = save["IsFirstGame"];
			}

		}
		catch (const json::exception& e)
		{
			std::cerr << "JSONの読み込みに失敗しました: " << e.what() << std::endl;
		}
	}
	else
	{
		std::cerr << "セーブファイルが開けませんでした" << std::endl;
	}


	return is_first_game;
}

int SaveGame::CoinLoadFile()
{
	std::ifstream file(FILE_SAVE);

	int coin = 0;

	if (file.is_open())
	{
		try
		{
			json save;
			file >> save;

			if (save.contains("CoinCount"))
			{
				coin = save["CoinCount"];
			}

		}
		catch (const json::exception& e)
		{
			std::cerr << "JSONの読み込みに失敗しました: " << e.what() << std::endl;
		}
	}
	else
	{
		std::cerr << "セーブファイルが開けませんでした" << std::endl;
	}


	return coin;
}
