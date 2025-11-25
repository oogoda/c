#pragma once
#include "../Library/GameObject.h"
#include "Vector2.h"

class Foam :public GameObject {
public:
	Foam(Vector2 p);
	~Foam();
	void Update()override;
	void Draw()override;

    //void SetPos(Vector2 p) { pos = p; }

private:
	Vector2 pos;
 
	int foamImage;

    //--------------------------------------------------
    float GetRandFloat(float min, float max);

    float scale;
    float alpha;
    float testTime;

    Vector2 moveSpeed;

    float baseX;        // 揺れの基準となるX位置
    //float moveSpeed;  // 横に流れる速度
    float baseY;      // 揺れの基準となるY位置

    float time;         // 生存時間（秒）
    float life;         // 最大寿命（秒）

    float riseSpeed;    // 上昇速度
    float swayRange;    // 横揺れ幅
    float swaySpeed;    // 横揺れ速度

    float startScale;   // 初期スケール
    float endScale;     // 消える時のスケール
};