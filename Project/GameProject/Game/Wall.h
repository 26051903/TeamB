#pragma once
#include "Base/Base.h"

class Wall : public Base {
private:
	CImage m_img;
	CVector2D m_size;
public:
	Wall(const CVector2D& pos, const CVector2D& size);
	void Update() override;
	void Draw() override;
	void Collision(Base* b) override;
};