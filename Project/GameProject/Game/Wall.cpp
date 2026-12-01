#include "Wall.h"
#include "fruit.h"

Wall::Wall(const CVector2D& pos, const CVector2D& size) : Base(eType_Field) {
	m_img = COPY_RESOURCE("wall", CImage);
	m_pos = pos;
	m_size = size;

	m_img.SetSize((int)size.x, (int)size.y);

	m_rect = CRect(-size.x / 2.0f, -size.y / 2.0f, size.x / 2.0f, size.y / 2.0f);
}

void Wall::Update() {

}

void Wall::Draw() {
	m_img.SetPos(GetScreenPos(m_pos) - m_size * 0.5f);
	m_img.Draw();
	//DrawRect();
}

void Wall::Collision(Base* b) {
	if (Fruit* f = dynamic_cast<Fruit*>(b)) {
		if (Base::CollisionRect(this, b)) {
			if (f->m_pos.x < m_pos.x) {
				f->m_pos.x = (m_pos.x + m_rect.m_left) - f->m_rect.m_right;
			}
			else {
				f->m_pos.x = (m_pos.x + m_rect.m_right) - f->m_rect.m_left;
			}
			f->m_vec.x = 0;
		}
	}
}