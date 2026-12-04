#pragma once
#include "Base/Base.h"

class Trampoline : public Base {
private:
	CImage m_img;
	CVector2D m_size;
	CVector2D m_bounce_force;	//’µ‚Ë•Ô‚·—Í
public:
	Trampoline(const CVector2D& pos, const CVector2D& size = CVector2D(120, 40), const CVector2D& bounce_force = CVector2D(-6.0f, -9.0f));
	void Update() override;
	void Draw() override;
	void Collision(Base* b) override;
};