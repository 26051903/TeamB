#include "flyFloor.h"
#include "fruit.h"

flyFloor::flyFloor(const CVector2D& pos, float move_range, float speed) :Base(eType_Field) {
	m_img = COPY_RESOURCE("floor", CImage);
	m_img.SetSize(200, 40);
	//m_img.SetCenter(1000, 20);
	m_rect = CRect(-100, -20, 100, 20);

	m_pos = pos;
	m_speed = speed;
	m_start_x = pos.x - move_range / 2.0f;
	m_end_x = pos.x + move_range / 2.0f;
}

void flyFloor::Update() {
	m_pos_old = m_pos;

	m_pos.x += m_speed;
	if (m_pos.x > m_end_x || m_pos.x < m_start_x) {
		m_speed = -m_speed;
	}
}
void flyFloor::Draw() {
	m_img.SetPos(GetScreenPos(m_pos)-CVector2D(100,20));
	m_img.Draw();
	//DrawRect();
}

void flyFloor::Collision(Base* b) {
	if (Fruit* f = dynamic_cast<Fruit*>(b)) {
		if (Base::CollisionRect(this, b)) {
			float floor_top = m_pos.y + m_rect.m_top;

			f->m_pos.y = floor_top - f->m_rect.m_bottom;
			f->m_vec.y = 0;
			f->m_vec.x *= 0.1f;
			float move_x = m_pos.x - m_pos_old.x;
			f->m_pos.x += move_x;
		}
	}
}