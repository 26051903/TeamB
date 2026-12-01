#include "Spike.h"
#include "fruit.h"

Spike::Spike(const CVector2D& pos) : Base(eType_Item) {
	m_img = COPY_RESOURCE("spike", CImage);
	m_img.SetSize(64, 64);					// 表示サイズ
	m_img.SetCenter(32, 32);				// 中心点
	m_rect = CRect(-24, -24, 24, 24);		// 当たり判定矩形（画像に合わせて調整）
	m_pos = pos;
}

void Spike::Update() {

}

void Spike::Draw() {
	m_img.SetPos(GetScreenPos(m_pos));
	m_img.Draw();
	//DrawRect();		//当たり判定の可視化
}

void Spike::Collision(Base* b) {
	//フルーツと接触した場合
	if (Fruit* f = dynamic_cast<Fruit*>(b)) {
		if (Base::CollisionRect(this, b)) {
			f->SetKill();
		}
	}
}