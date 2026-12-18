#define _USING_V110_SDK71_ 1

#include "PlayerJumpAndPhysics.h"

using namespace KeyString;
using namespace WindowSetting;

PlayerJumpAndPhysics::PlayerJumpAndPhysics() : m_is_grounded(true)	
	                                         , m_is_jumping(false)
	                                         , m_is_gameover(false)
											 , m_is_goal(false)
{
}

void PlayerJumpAndPhysics::Initialize(const json& data)
{
	m_jump_speed = data["JumpSpeed"];
	m_jump_power = data["JumpPower"];
	m_fall_death_y = data["FallDeathY"];
	m_fall_speed = data["FallSpeed"];

	m_save_height = 0;
}

void PlayerJumpAndPhysics::Update(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, const float delta_time, int& coin)
{
	if (m_is_grounded) GroundProcess(stage, field, draw, block_width, block_height, coin);

	if (!m_is_jumping)
	{
		if (!m_is_grounded) Falling(stage, field, draw, block_width, block_height, delta_time, coin);
	}
	else
	{
		Jumping(stage, field, draw, block_width, block_height, delta_time, coin);
	}
}

bool PlayerJumpAndPhysics::IsGrounded() const
{
	return m_is_grounded;
}

bool PlayerJumpAndPhysics::IsGoal() const
{
	return m_is_goal;
}

bool PlayerJumpAndPhysics::IsGameover() const
{
	return m_is_gameover;
}
 
void PlayerJumpAndPhysics::JumpCheck(Engine* pEngine, BaseObject::DrawSet& draw)
{
	if (!m_is_jumping && m_is_grounded)
	{
		m_save_height = draw.position.y;
		m_is_jumping = true;
		m_is_grounded = false;

		pEngine->PlaySE(SE_JUMP);
	}
}


void PlayerJumpAndPhysics::Jumping(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, const float delta_time, int& coin)
{
	draw.position.y -= (int)(m_jump_speed * delta_time);

	if (m_save_height - draw.position.y >= m_jump_power)
	{
		m_is_jumping = false;
	}
	else
	{
		UpCheck(stage, field, draw, block_width, block_height, coin);
	}
}

void PlayerJumpAndPhysics::GroundProcess(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, int& coin)
{
	int ground_y = 0;

	//着地
	if (CheckGround(stage, field, ground_y, draw, block_width, block_height, coin))
	{
		draw.position.y = ground_y;
		m_is_grounded = true;
	}
	else
	{
		m_is_grounded = false;
	}
}

void PlayerJumpAndPhysics::Falling(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, const float delta_time, int& coin)
{
	draw.position.y += (int)(m_fall_speed * delta_time);

	int ground_y;

	//着地
	if (CheckGround(stage, field, ground_y, draw, block_width, block_height, coin))
	{
		draw.position.y = ground_y;
		m_is_grounded = true;
	}

	int result = m_collide.CheckVertical(stage, field, draw.position.x + PlayerCollide::COLLIDE_MARGIN, draw.position.x + draw.draw_width - 1 - PlayerCollide::COLLIDE_MARGIN, draw.position.y + draw.draw_height - 1, block_width, block_height, coin);

	if (result == Stage::GOAL)
	{
		m_is_goal = true;
	}
}

void PlayerJumpAndPhysics::UpCheck(Stage& stage, const Field& field, BaseObject::DrawSet& draw, const int block_width, const int block_height, int& coin)
{
	//上との衝突

	int map_y = Stage::ToMapY( draw.position.y, block_height);

	int result = m_collide.CheckVertical(stage, field, draw.position.x + PlayerCollide::COLLIDE_MARGIN, draw.position.x + draw.draw_width - 1 - PlayerCollide::COLLIDE_MARGIN, draw.position.y, block_width, block_height, coin);

	if (result >= Stage::CANT_PASS && result != Stage::COIN)
	{
		if (result == Stage::JAGGED_UP)
		{
			m_is_gameover = true;
		}

		draw.position.y = (map_y + 1) * block_height;
		m_is_jumping = false;
	}
}

bool PlayerJumpAndPhysics::CheckGround(Stage& stage, const Field& field, int& ground_y, BaseObject::DrawSet& draw, const int block_width, const int block_height, int& coin)
{
	int map_y = Stage::ToMapY(draw.position.y + block_height, block_height);

	int result = m_collide.CheckVertical(stage, field, draw.position.x + PlayerCollide::COLLIDE_MARGIN, draw.position.x + draw.draw_width - 1 - PlayerCollide::COLLIDE_MARGIN, draw.position.y + draw.draw_height, block_width, block_height, coin);

	if (result >= Stage::CANT_PASS)
	{
		if (result == Stage::JAGGED_DOWN)
		{
			m_is_gameover = true;
		}

		//着地
		ground_y = (map_y - 1) * block_height;
		return true;
	}
	
	return false;
}