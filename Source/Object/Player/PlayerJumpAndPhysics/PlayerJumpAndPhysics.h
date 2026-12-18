
//プレイヤーのジャンプと落下の処理

#pragma once

#include "..\\..\\..\\GameBase.h"
#include "..\\..\\Engine\\Vector2Int\\Vector2Int.h"
#include "..\\..\\Engine\\FileCheck\\FileCheck.h"
#include "..\\..\\Base\\BaseObject\\BaseObject.h"
#include "..\\..\\Player\\PlayerCollide\\PlayerCollide.h"

class PlayerJumpAndPhysics
{
public:

	PlayerJumpAndPhysics();

	void Initialize(const json& data);

	void Update(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, const float delta_time, int& coin);

	bool IsGrounded() const;
	bool IsGoal() const;
	bool IsGameover() const;

	void JumpCheck(Engine* pEngine, BaseObject::DrawSet& draw);


private:

	void Jumping(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, const float delta_time, int& coin);
	void GroundProcess(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, int& coin);
	void Falling(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, const float delta_time, int& coin);
	void UpCheck(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, int& coin);

	bool CheckGround(Stage& stage, const Field& field, int& ground_y, BaseObject::DrawSet& draw, const int block_width, const int block_height, int& coin);

	bool m_is_grounded;
	bool m_is_jumping;
	
	bool m_is_goal;
	bool m_is_gameover;

	int m_jump_speed;
	int m_jump_power;
	int m_fall_speed;
	int m_save_height; //ジャンプ開始時のY座標

	int m_jump_power_plus;

	int m_fall_death_y;

	PlayerCollide m_collide;
};
