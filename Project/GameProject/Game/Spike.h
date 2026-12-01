#pragma once
#include "Base/Base.h"

class Spike : public Base {
private:
	CImage m_img;
public:
	Spike(const CVector2D& pos);
	void Update() override;
	void Draw() override;
	void Collision(Base* b) override;
};
