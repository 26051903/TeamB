#include "Trampoline.h"
#include "fruit.h"

Trampoline::Trampoline(const CVector2D& pos, const CVector2D& size, const CVector2D& bounce_force) :Base(eType_Field) {
	m_img = COPY_RESOURCE("trampoline", CImage);

	m_pos = pos;
	m_size = size;
	m_bounce_force = bounce_force;
	m_img.SetSize((int)size.x, (int)size.y);
	m_rect = CRect(-size.x / 2.0f, -size.y / 2.0f, size.x / 2.0f, size.y / 2.0f);
}

void Trampoline::Update() {

}

void Trampoline::Draw() {
	m_img.SetPos(GetScreenPos(m_pos) - m_size * 0.5f);
	m_img.Draw();
	DrawRect();
}

void Trampoline::Collision(Base* b) {
	if (Fruit* f = dynamic_cast<Fruit *>(b)) {
		if (Base::CollisionRect(this, b)) {
			f->m_pos.y = (m_pos.y + m_rect.m_top) - f->m_rect.m_bottom;
			f->m_vec = m_bounce_force;
		}
	}
}