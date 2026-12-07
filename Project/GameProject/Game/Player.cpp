#include "Player.h"
#include "Fruit.h"
#include "GameDate.h"
#include "Field.h"

Player::Player(const CVector2D pos, bool flip, int id) : Base(eType_Player) {
	m_img = COPY_RESOURCE("Player", CImage);	//画像リソースを複製
	m_img.SetSize(128, 128);					//表示サイズ
	m_img.SetCenter(64, 128);					//足元を基準点に設定
	m_rect = CRect(-64, -128, 64, 0);
	m_pos = pos;								//出現座標を設定
	m_vec = CVector2D(0, 0);
	m_flip = false;
	m_last_fruit = 0;
}

void Player::Update() {
	const float move_speed = 4.0f;				//移動速度
	m_vec.y += GRAVITY;
	if (m_vec.y > 12.0f) {
		m_vec.y = 12.0f;
	}
	m_pos.y += m_vec.y;
	if (m_vec.y > SCREEN_HEIGHT + 128.0f) {
		SetKill();
		return;
	}
	Fruit* target = nullptr;
	float earliest_order = 999999.0f;
	//地面に落ちているフルーツならどれでも歩いて食べる	
	for (Base* b : Base::FindObjects(eType_Item)) {
		if (Fruit* f = dynamic_cast<Fruit*>(b)) {
			if(f->IsGround()){
				if (f->GetGroundOrder() < earliest_order) {
				earliest_order = f->GetGroundOrder();
				target = f;
				}
			}
		}
	}
	if (target) {
		if (target->m_pos.x < m_pos.x - 16) {
			m_pos.x -= move_speed;
			m_flip = true;
		}
		else if (target->m_pos.x > m_pos.x + 16) {
			m_pos.x += move_speed;
			m_flip = false;
		}
	}
}

void Player::Draw() {
	m_img.SetPos(GetScreenPos(m_pos));			//スクロールを考慮した位置に設定
	m_img.SetFlipH(m_flip);						//向き反転
	m_img.Draw();								//描画
}

void Player::Collision(Base* b) {
	switch (b->GetType()) {
	case eType_Field:
		if (Field* f = dynamic_cast<Field*>(b)){
			if (f->HasGround(m_pos.x) && m_pos.y > f->GetGroundY() && m_pos.y < f->GetGroundY() + 32.0f) {
				m_pos.y = f->GetGroundY();
				m_vec.y = 0;
		}
	}
		break;

	case eType_Item:
		if(Fruit* f = dynamic_cast<Fruit*>(b)) {
			if (f->IsGround() && Base::CollisionRect(this, b)) {
				f->SetKill();
				GameDate::s_score += 100;	//ポイントの加点
				//ブドウ（order = 1）を食べた場合
				if (f->GetOrder() == 1) {
					GameDate::s_got_fruit = true;
					m_last_fruit = 1;
				}
				//ミカン（order = 2）を食べた場合
				else if (f->GetOrder() == 2) {
					GameDate::s_got_orenge = true;
					if (m_last_fruit == 1) {
						GameDate::s_score += 100;
					}
					m_last_fruit = 2;
				}
			}
		}
		break;
	}
}