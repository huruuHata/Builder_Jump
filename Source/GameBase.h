//*****************************************************************************
//
// ゲーム全体で使用するリソース、構造体などの宣言
//
// GameBase.h
//
// K_Yamaoka
//
// 2013/03/04
//
//*****************************************************************************

#pragma once

//-----------------------------------------------------------------------------
//システム関係のヘッダファイルです。変更しないでください。
//-----------------------------------------------------------------------------

#include "System\\Engine\\Matrix\\Camera.h"
#include "System\\Engine\\Matrix\\Projection.h"
#include "System\\Engine\\Matrix\\Viewport.h"

#include "System\\Engine\\Light\\Ambient.h"
#include "System\\Engine\\Light\\Directional.h"

#include "System\\Engine\\Mesh\\Primitive.h"
#include "System\\Engine\\Billboard\\Billboard.h"
#include "System\\Engine\\Particle\\ParticleManage.h"

#include "System\\Engine\\Collision\\Collision.h"
#include "System\\Engine\\Collision\\BoundingBox.h"
#include "System\\Engine\\Collision\\BoundingSphere.h"

#include "System\\Engine\\Mesh\\Model.h"

#include "System\\Engine\\Engine.h"


//-----------------------------------------------------------------------------
//Ｃ言語でのdefine、構造体などはこちらで宣言します。
//-----------------------------------------------------------------------------

constexpr int ROW = 86;
constexpr int COL = 20;

struct Field
{
	int map[ROW][COL];
};

//-----------------------------------------------------------------------------
//ゲーム中で使用するテクスチャ、BGM、SE、フォントのパス付ファイル名を書きます。
//-----------------------------------------------------------------------------
namespace KeyString
{
	//****************
	// ファイル
	//****************

	//セーブデータ

	constexpr char* FILE_SAVE = "Resource\\Data\\Json\\\\SaveData.json";

	//オブジェクト

	constexpr char* FILE_PLAYER = "Resource\\Data\\Json\\Object\\PlayerData.json";
	constexpr char* FILE_STAGE = "Resource\\Data\\Json\\Object\\StageData.json";

	//ＵＩ

	constexpr char* FILE_TITLE_UI = "Resource\\Data\\Json\\UI\\TitleUI.json";
	constexpr char* FILE_GAME_UI = "Resource\\Data\\Json\\UI\\GameUI.json";
	constexpr char* FILE_CLEAR_UI = "Resource\\Data\\Json\\UI\\ClearUI.json";
	constexpr char* FILE_GAMEOVER_UI = "Resource\\Data\\Json\\UI\\GameoverUI.json";

	//****************
	// テクスチャ
	//****************

	//タイトルシーン
	constexpr char* TEXTURE_TITLE_CHARA = "Resource\\Texture\\Title\\TitleCharacter.png";
	constexpr char* TEXTURE_TITLE_ENTER = "Resource\\Texture\\Title\\TitleEnter.png";
	constexpr char* TEXTURE_TITLE_TELOP = "Resource\\Texture\\Title\\TitleTelop.png";
	constexpr char* TEXTURE_TITLE_GAMECLEAR = "Resource\\Texture\\Title\\ThankYou.png";

	//ゲームシーン
	constexpr char* TEXTURE_PLAYER = "Resource\\Texture\\Game\\Player\\ShiromotiChip.png";
	constexpr char* TEXTURE_BLACK_PLAYER = "Resource\\Texture\\Game\\Player\\KuromotiChip.png";
	constexpr char* TEXTURE_STAGE = "Resource\\Texture\\Game\\Stage\\StageChip.png";
	constexpr char* TEXTURE_BLACK_STAGE = "Resource\\Texture\\Game\\Stage\\StageBlackChip.png";
	constexpr char* TEXTURE_HIT_EXPLAIN = "Resource\\Texture\\Game\\UI\\HitExplain.png";
	constexpr char* TEXTURE_FALL_EXPLAIN = "Resource\\Texture\\Game\\UI\\FallExplain.png";
	constexpr char* TEXTURE_KEY_EXPLAIN = "Resource\\Texture\\Game\\UI\\KeyExplain.png";
	constexpr char* TEXTURE_JUMP_EXPLAIN = "Resource\\Texture\\Game\\UI\\JumpExplain.png";
	constexpr char* TEXTURE_GAMECLEAR_EXPLAIN = "Resource\\Texture\\Game\\UI\\GameClearExplain.png";

	//ビルドモード
	constexpr char* TEXTURE_BUILD_EXPLAIN = "Resource\\Texture\\Game\\UI\\BuildExplain.png";
	constexpr char* TEXTURE_BUILD_KEY_EXPLAIN = "Resource\\Texture\\Game\\UI\\BuildKeyExplain.png";
	
	//クリアシーン
	constexpr char* TEXTURE_STAGECLEAR = "Resource\\Texture\\Clear\\StageClearScreen.png";
	constexpr char* TEXTURE_STAGECLEAR_TEXT = "Resource\\Texture\\Clear\\StageClearText.png";
	constexpr char* TEXTURE_NEXTSTAGE = "Resource\\Texture\\Clear\\NextStageScreen.png";
	constexpr char* TEXTURE_GAMECLEAR = "Resource\\Texture\\Clear\\GameClearScreen.png";
	constexpr char* TEXTURE_GAMECLEAR_TEXT = "Resource\\Texture\\Clear\\GameClearText.png";
	constexpr char* TEXTURE_NEWMODE = "Resource\\Texture\\Clear\\NewMode.png";

	//ゲームオーバーシーン
	constexpr char* TEXTURE_GAMEOVER = "Resource\\Texture\\Gameover\\GameoverScreen.png";
	constexpr char* TEXTURE_GAMEOVER_TEXT = "Resource\\Texture\\Gameover\\GameoverText.png";

	//****************
	// ＢＧＭ
	//****************

	constexpr char* BGM_TITLE = "Resource\\BGM\\MottiriTitle.wav";
	constexpr char* BGM_WHITE_GAME = "Resource\\BGM\\ShiromottiriJump.wav";
	constexpr char* BGM_BLACK_GAME = "Resource\\BGM\\KuromottiriJump.wav";

	//****************
	// ＳＥ
	//****************

	constexpr char* SE_GAMEOVER = "Resource\\SE\\Gameover.wav";
	constexpr char* SE_GAMECLEAR = "Resource\\SE\\GameClear.wav";
	constexpr char* SE_STAGECLEAR = "Resource\\SE\\StageClear.wav";
	constexpr char* SE_DECIDE = "Resource\\SE\\Decide.wav";
	constexpr char* SE_JUMP = "Resource\\SE\\Jump.wav";

	//****************
	// フォント
	//****************

	constexpr char* FONT_GOTHIC100 = "100:ＭＳ ゴシック";
}
