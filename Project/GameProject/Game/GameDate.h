#pragma once

class GameDate {
public:
	static int s_score;
	static int s_stage_start_score;		//ステージ開始時のスコア
	static bool s_got_orenge;			//ミカンを取ったか
	static bool s_got_fruit;			//ブドウを取ったか
	static int s_current_stage;
};