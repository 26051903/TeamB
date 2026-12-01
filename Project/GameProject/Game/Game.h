#pragma once
#include "Base/Base.h"

class Game : public Base {
	int m_cnt;
	int m_stageNo;
public:
	Game(int stage_no = 1);
	void Update();
	void Draw();
};