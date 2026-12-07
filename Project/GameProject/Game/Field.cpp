#include "Field.h"

Field::Field(int stage_no) : Base(eType_Field) {
    m_stageNo = stage_no;
    m_has_bridge = false;
    if (stage_no == 1) {
        m_img = COPY_RESOURCE("BackGround", CImage);
        m_foreground = COPY_RESOURCE("ground", CImage);
        m_ground_y = 920;
    }
    else if (stage_no == 2) {
        m_img = COPY_RESOURCE("BackGround2", CImage);
        m_foreground = COPY_RESOURCE("ground2", CImage);
        m_ground_y = 920.0f;
    }
    else if (stage_no == 3) {
        m_img = COPY_RESOURCE("BackGround3", CImage);
        m_ground_right = COPY_RESOURCE("groundR3", CImage);
        m_ground_left = COPY_RESOURCE("groundL3", CImage);
        m_ground_y = 920.0f;
    }
    m_img.SetSize(1920, 1080);
    m_foreground.SetSize(1920, 185);

}

void Field::Draw() {
    m_img.Draw();
    if (m_stageNo == 3) {
        m_ground_left.SetPos(0, m_ground_y);
        m_ground_left.SetSize(750, SCREEN_HEIGHT - m_ground_y);
        m_ground_left.Draw();
        m_ground_right.SetPos(1160, m_ground_y);
        m_ground_right.SetSize(SCREEN_WIDTH - 1160, SCREEN_HEIGHT - m_ground_y);
        m_ground_right.Draw();
    }
    else {
        m_foreground.SetPos(0, m_ground_y);
        m_foreground.Draw();
    }
}
