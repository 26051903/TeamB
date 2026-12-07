#pragma once
#include "Base/Base.h"

class Bridge : public Base {
private:
	CImage m_img;
	CImage m_rope_img;
	float m_angle;
	bool m_is_falling;
	bool m_is_landed;
public:
	Bridge(const CVector2D& pos);
	void Update() override;
	void Draw() override;
};