#pragma once
#include "Base/Base.h"

class flyFloor : public Base {
private:
	CImage m_img;
	float m_start_x;
	float m_end_x;
	float m_speed;

public:
	flyFloor(const CVector2D& pos, float move_range = 300.0f, float speed = 2.0f);
	void Update() override;
	void Draw() override;
	void Collision(Base* b) override;
};
