
//ゲームのセーブとロードを行う

#pragma once

#include "..\\..\\..\\GameBase.h"
#include "..\\..\\Engine\\FileCheck\\FileCheck.h"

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
	};
 
	static void SaveFile(const SaveData& data);
	static SaveData LoadFile();

private:


	SaveGame() {}

	~SaveGame() = default;
};