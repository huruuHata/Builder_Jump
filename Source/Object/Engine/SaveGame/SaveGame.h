
//ゲームのセーブとロードを行う

#pragma once

#include "..\\..\\..\\GameBase.h"
#include "..\\..\\Engine\\FileCheck\\FileCheck.h"
#include "..\\..\\Engine\\Vector2Int\\Vector2Int.h"

#include<iostream>

using json = nlohmann::json;

class SaveGame
{
public:
	
	static SaveGame& getInstance()
	{
		static SaveGame instance;
		return instance;
	}

	struct SaveData
	{
		bool isGame_clear;
		bool isAll_clear;

		Field field;
		Vector2Int player_pos;
	};
 
	static void ClearSaveFile(const SaveData& data);
	static void PosSaveFile(const Vector2Int player_pos);
	static void FirstSaveFile(const bool is_first_game);
	static void CoinSaveFile(const int coin_count);
	static SaveData ClearLoadFile();
	static Vector2Int PosLoadFile();
	static bool FirstLoadFile();
	static int CoinLoadFile();

private:

	SaveGame() {}

	~SaveGame() = default;
};