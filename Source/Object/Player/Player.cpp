
#define _USING_V110_SDK71_ 1

#include "Player.h"

using namespace KeyString;
using namespace InputKey;

Player::Player()
{
	m_data = FileCheck::FileOpenCheck(FILE_PLAYER);

	m_draw.position = Vector2Int(m_data["Position"]["x"], m_data["Position"]["y"]);
	
	m_draw.image_width  = m_data["Image"]["Width"];
	m_draw.image_height = m_data["Image"]["Height"];
	m_draw.draw_width  = m_data["Draw"]["Width"];
	m_draw.draw_height = m_data["Draw"]["Height"];

	m_draw.filename = m_data["Texture"];
	m_draw.texture_num = m_data["TextureNum"];
	m_draw.chip_col = m_data["ChipCol"];

	m_move_speed = m_data["MoveSpeed"];
}

void Player::Initialize(const Vector2Int start_pos, const int coin_count)
{
	m_draw.position = Vector2Int(start_pos.x, start_pos.y);

	m_jump_physics.Initialize(m_data);

	m_data.clear();

	m_coin_count = coin_count;
}

void Player::Update(Engine * pEngine, Stage& stage, const Field& field, const int block_width, const int block_height, const float delta_time)
{
	m_input.Update(pEngine);

	Move(stage, field, block_width, block_height, delta_time);
	JumpAndPhysics(pEngine, stage, field, block_width, block_height, delta_time);
}

void Player::Draw(Engine * pEngine, const int cam_x, const int cam_y)
{
	RECT sour, dest;

	int x, y;

	x = m_draw.texture_num % m_draw.chip_col * m_draw.image_width;
	y = m_draw.texture_num / m_draw.chip_col *m_draw.image_height;
	SetRect(&sour, x, y, x + m_draw.image_width, y + m_draw.image_height);

	x = m_draw.position.x - cam_x;
	y = m_draw.position.y - cam_y;
	SetRect(&dest, x, y, x + m_draw.draw_width, y + m_draw.draw_height);

	pEngine->Blt(&dest, m_draw.filename, &sour);
}

bool Player::IsGoal() const
{
	return m_movement.IsGoal() || m_jump_physics.IsGoal();
}

bool Player::IsGameover() const
{
	return m_movement.IsGameover() || m_jump_physics.IsGameover();
}

bool Player::IsGrounded() const
{
	return m_jump_physics.IsGrounded();
}

int Player::GetCoinCount() const
{
	return m_coin_count;
}

Vector2Int Player::GetPosition() const
{
	return{m_draw.position.x, m_draw.position.y};
}

BaseObject::DrawSet Player::GetDraw() const
{
	return m_draw;
}

void Player::Move(Stage& stage, const Field& field, const int block_width, const int block_height, const float delta_time)
{
	auto move_result = m_movement.Update(stage, field, m_draw, m_move_speed, block_width, block_height, m_input.GetKeyFlag(), delta_time, m_coin_count);

	//向く方向を変える
	m_draw.texture_num = move_result.look_dir;

	m_draw.position.x += (int)((move_result.move_x * m_move_speed) * delta_time);
}

void Player::JumpAndPhysics(Engine * pEngine, Stage& stage, const Field& field, const int block_width, const int block_height, const float delta_time)
{
	if (m_input.GetKeyFlag() & PlayerInput::JUMP_KEY)
	{
		m_jump_physics.JumpCheck(pEngine, m_draw);
	}

	m_jump_physics.Update(stage, field, m_draw, block_width, block_height, delta_time, m_coin_count);
}

