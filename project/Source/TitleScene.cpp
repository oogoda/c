#include "TitleScene.h"
#include <vector>
#include "Screen.h"

struct Vector2 {
    float x;
    float y;

    float testtest;
};

struct Bubble {
    Vector2 pos;        // 現在位置
    float baseX;        // 揺れの基準となるX位置
    float moveSpeed;  // 横に流れる速度
    float baseY;      // 揺れの基準となるY位置

    float time;         // 生存時間（秒）
    float life;         // 最大寿命（秒）

    float riseSpeed;    // 上昇速度
    float swayRange;    // 横揺れ幅
    float swaySpeed;    // 横揺れ速度

    float startScale;   // 初期スケール
    float endScale;     // 消える時のスケール
};

int bubbleHandle;

std::vector<Bubble> bubbles;

TitleScene::TitleScene()
{
   // bubbleHandle = LoadGraph("data/button.png");
}

TitleScene::~TitleScene()
{
}


float GetRandFloat(float min, float max)
{
    return min + (max - min) * (GetRand(10000) / 10000.0f);
}
void UpdateBubble(Bubble& b, float dt)
{
    b.time += dt;
    float t = b.time / b.life;

    // 横に移動
    b.pos.x -= b.moveSpeed * dt;

    // 縦にゆらゆら（sin波）
    b.pos.y = b.baseY + sin(b.time * b.swaySpeed) * b.swayRange;

    // 透明度（だんだん消える）
    float alpha = 1.0f - t;

    // スケール変化
    float scale = b.startScale + (b.endScale - b.startScale) * t;

    // 描画
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha * 255);
    DrawRotaGraphF(b.pos.x, b.pos.y, scale, 0, bubbleHandle, TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

Bubble CreateBubble(Vector2 startPos) {
    Bubble b;
    b.pos = startPos;
    b.baseY = startPos.y;

    b.time = 0.0f;
    b.life = GetRandFloat(0.8f, 1.5f);

    b.moveSpeed = GetRandFloat(50.0f, 150.0f);  // 横へ進む速さ

    b.swayRange = GetRandFloat(3.0f, 10.0f);
    b.swaySpeed = GetRandFloat(2.0f, 5.0f);

    b.startScale = GetRandFloat(0.5f, 1.0f);
    b.endScale = GetRandFloat(0.1f, 0.3f);

    return b;
}

bool RandomChance(float probability)
{
    // probability: 0.0 ～ 1.0
    return (GetRand(10000) / 10000.0f) < probability;
}

void Update1(float dt) {
    // 泡をランダムで追加
    if (RandomChance(0.05f)) {
        bubbles.push_back(CreateBubble({ 550, 300 }));
    }

    // 更新
    for (auto it = bubbles.begin(); it != bubbles.end(); ) {
        it->time += dt;
        if (it->time >= it->life) {
            it = bubbles.erase(it);
            continue;
        }
        UpdateBubble(*it, dt);
        ++it;
    }
}



void TitleScene::Update()
{

    static int oldTime = GetNowCount();
    int nowTime = GetNowCount();
    float dt = (nowTime - oldTime) / 1000.0f;  // ミリ秒 → 秒
    oldTime = nowTime;

    // ----------- ここで呼ぶ！ -----------
    Update1(dt);

	if (CheckHitKey(KEY_INPUT_P)) {
		SceneManager::ChangeScene("PLAY");
	}
	if (CheckHitKey(KEY_INPUT_ESCAPE)) {
		SceneManager::Exit();
	}
}


void TitleScene::Draw()
{
	
	extern const char* Version();
	DrawString(0, 20, Version(), GetColor(255,255,255));
	DrawString(0, 0, "TITLE SCENE", GetColor(255,255,255));
//	DrawFormatString(100, 100, GetColor(255,255,255), "%4.1f", 1.0f / Time::DeltaTime());
	DrawString(100, 400, "Push [P]Key To Play", GetColor(255, 255, 255));
}


