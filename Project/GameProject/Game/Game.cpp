#include "Game.h"
#include "Field.h"
#include "Player.h"
#include "fruit.h"
#include "UI.h"
#include "GameDate.h"
#include "Spike.h"
#include "flyFloor.h"
#include "Wall.h"
#include "Trampoline.h"
#include "Bridge.h"

Game::Game(int stage_no) :Base(eType_Scene) {
	m_cnt = 0;
	m_stageNo = stage_no;
	GameDate::s_current_stage = stage_no;
	GameDate::s_score = GameDate::s_stage_start_score;
	GameDate::s_got_orenge = false;
	GameDate::s_got_fruit = false;
	new Field(m_stageNo);
	if (m_stageNo == 1) {
		new Player(CVector2D(300, 920), true, 0);
		new Fruit("fruit", CVector2D(1600, 500), 1);
		new Fruit("orenge", CVector2D(900, 400), 2);
	}
	else if (m_stageNo == 2) {
		new Player(CVector2D(300, 920), true, 0);
		new Fruit("fruit", CVector2D(500, 200), 1);
		new Fruit("orenge", CVector2D(1500, 400), 2);
		new Trampoline(CVector2D(1500, 600), CVector2D(120, 40),CVector2D(-6.0f, -9.0f));
		new Wall(CVector2D(280, 420), CVector2D(120, 360));
		new flyFloor(CVector2D(500, 600), 600.0f, 3.0f);
		new Spike(CVector2D(500, 700));
		new Spike(CVector2D(1500, 800));
	}
	else if (m_stageNo == 3) {
		new Player(CVector2D(1700, 920), true, 0);
		new Fruit("fruit", CVector2D(500, 200), 1);
		new Fruit("orenge", CVector2D(900, 400), 2);
		new Bridge(CVector2D(1160, 920));
	}
		new UI();
}

void Game::Update() {
	m_cnt++;
	//「R」キーが押されたら現在のステージをやり直す
	if (m_cnt > 10 && PUSH(CInput::eButton1)) {
		Base::KillAll();
		new Game(GameDate::s_current_stage);
	}
}

void Game::Draw() {

}