#pragma once 
#include "Base/Base.h" 
class Field : public Base 
{ 
private:
	CImage m_img; // 背景画像（1枚） 
	CImage m_foreground;
	CImage m_ground_left;
	CImage m_ground_right;
	float m_ground_y;
	int m_stageNo;
	bool m_has_bridge;

public: Field(int stage_no = 1); // コンストラクタ 
	  void Draw(); // 描画処理 
	  //地面の高さを取得
	  float GetGroundY() {
		  return m_ground_y;
	  }

	  void SetBridge(bool flag) {
		  m_has_bridge = flag;
	  }

	  bool HasGround(float x)const {
		  if (m_stageNo == 3 && !m_has_bridge) {
			  if (x > 760.0f && x < 1160.0f) {
				  return false;
			  }
		  }
		  return true;
	  }
};