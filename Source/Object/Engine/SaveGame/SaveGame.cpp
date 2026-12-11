
#define _USING_V110_SDK71_ 1

#include "SaveGame.h"

using namespace KeyString;

void SaveGame::SaveFile(const SaveData& data)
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

SaveGame::SaveData SaveGame::LoadFile()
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
