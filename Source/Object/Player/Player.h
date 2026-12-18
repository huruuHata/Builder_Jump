
//Playerの各サブクラスから処理結果を受け取り、座標・テクスチャに反映する

#pragma once

#include "..\\..\\Object\\Base\\BaseObject\\BaseObject.h"
#include "..\\Engine\\FileCheck\\FileCheck.h"

#include "..\\Player\PlayerInput\PlayerInput.h"
#include "..\\Player\PlayerJumpAndPhysics\PlayerJumpAndPhysics.h"
#include "..\\Player\PlayerMovement\PlayerMovement.h"

class Player : public BaseObject
{
public:

	Player();

	void Initialize(const Vector2Int start_pos, const int coin_count);
	void Update(Engine* pEngine,Stage& stage, const Field& field, const int block_width, const int block_height, const float delta_time);
	void Draw(Engine * pEngine, const int cam_x, const int cam_y);

	bool IsGoal() const;
	bool IsGameover() const;
	bool IsGrounded() const;

	int GetCoinCount() const;

	void CoinPlus();

	Vector2Int GetPosition() const;
	DrawSet GetDraw() const;

private:

	void Move(Stage& stage, const Field& field, const int block_width, const int block_height, const float delta_time);
	void JumpAndPhysics(Engine* pEngine, Stage& stage, const Field& field, const int block_width, const int block_height, const float delta_time);

	std::string m_white_texture;
	std::string m_black_texture;

	int m_move_speed;

	int m_coin_count;
	
	PlayerInput m_input;
	PlayerMovement m_movement;
	PlayerJumpAndPhysics m_jump_physics;

	json m_data; //InitializeでJumpAndPhysicsに渡す必要があるため保存する用
};