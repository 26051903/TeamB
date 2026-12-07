#include "Bridge.h"
#include "Field.h"

Bridge::Bridge(const CVector2D& pos) : Base(eType_Bridge) {
	m_img = COPY_RESOURCE("bridge", CImage);
	m_img.SetSize(410,32 ); // 幅32、長さ410（隙間400より少し長め） 
	m_img.SetCenter(410, 16); // ★下端（根元）を回転の軸にする！

	m_rope_img = COPY_RESOURCE("Rope", CImage);
	m_rope_img.SetCenter(0, 0);
	m_pos = pos;
	m_angle = 90.0f; 
	m_is_falling = false;
	m_is_landed = false;
}

void Bridge::Update() {
	// まだ紐が切られていない時：クリック判定 
	if (!m_is_falling) {
		if (PUSH(CInput::eMouseL)) {
			POINT pt;
			GetCursorPos(&pt);
			ScreenToClient(GL::hWnd, &pt);
			CVector2D mouse_pos((float)pt.x, (float)pt.y);
			// 橋の上端（pos.y - 410）から上200pxの紐をクリックしたか判定
			float rope_length = 200.0f;
			float bridge_top_y = m_pos.y - 410.0f;
			float rope_top_y = bridge_top_y - rope_length;

			if (mouse_pos.x >= m_pos.x - 25 && mouse_pos.x <= m_pos.x + 25 &&
				mouse_pos.y >= rope_top_y && mouse_pos.y <= bridge_top_y) {
				m_is_falling = true;
			}
		}
	}
	else if (!m_is_landed) {
		m_angle += 3.0f;
		if (m_angle >= 90.0f) {
			m_angle = 90.0f;
			m_is_landed = true;
			if (Field* f = dynamic_cast<Field*>(Base::FindObject(eType_Field))) {
				f->SetBridge(true);
			}
		}
	}
}
void Bridge::Draw() {
	if (!m_is_falling) {
		float rope_width = 30.0f;
		float rope_length = 200.0f;
		CVector2D rope_pos(m_pos.x - (rope_width / 2), m_pos.y - 410.0f - rope_length);
		m_rope_img.SetPos(GetScreenPos(rope_pos));
		m_rope_img.SetSize(rope_width, rope_length);
		m_rope_img.Draw();
	}
	m_img.SetPos(GetScreenPos(m_pos));
	m_img.m_ang = -DtoR(m_angle); // ★左に倒す（もし右に倒れたらマイナスを外す）
	m_img.Draw();
}
