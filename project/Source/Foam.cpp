#include "Foam.h"
#include <algorithm>

Foam::Foam(Vector2 p){
	foamImage = LoadGraph("data/Foam.png");
	pos.x = p.x;
	pos.y = p.y;

    //pos.x = 800;
    //pos.y = 300;

    time = 0.0f;
    life = GetRandFloat(0.8f, 1.5f);

    //moveSpeed.x = GetRandFloat(1.0f, 3.0f);  // 横へ進む速さ
    //moveSpeed.y = GetRandFloat(0.5f, 2.0f);  // 横へ進む速さ
    moveSpeed.x = GetRandFloat(0.5f, 10.0f);  // 横へ進む速さ
    moveSpeed.y = GetRandFloat(0.5f, 5.0f);  // 横へ進む速さ

    swayRange = GetRandFloat(3.0f, 10.0f);
    swaySpeed = GetRandFloat(2.0f, 5.0f);

    startScale = GetRandFloat(0.1f, 0.7f);
    //endScale = GetRandFloat(0.05f, 0.2f);
    endScale = 0.0f;

    testTime = startScale;

    //scale = 0.8f;
    scale = startScale;
}

Foam::~Foam()
{
}

void Foam::Update(){
   //横に移動
   pos.x -= moveSpeed.x;

   //縦に移動
   pos.y -= moveSpeed.y;

   // 透明度（だんだん消える）
   testTime -= Time::DeltaTime();
   float ratio = testTime / startScale;
   alpha = std::clamp(ratio, 0.0f, 1.0f);

    // スケール変化
   if (scale >= 0.0f) {
       scale -= 0.01f;
   }

}

void Foam::Draw(){
 //   DrawFormatString(0, 20, GetColor(255, 0, 0), "pos.x : %.1f", pos.x);
 //   DrawFormatString(0, 40, GetColor(255, 0, 0), "pos.y : %.1f", pos.y);

	//DrawRectRotaGraph(pos.x, pos.y, 0, 0, 96, 96, 1.0f, 0.0f, foamImage, true);
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha * 255);
    DrawRectRotaGraph(pos.x, pos.y, 0, 0, 96, 96, scale, 0.0f, foamImage, true);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

}

float Foam::GetRandFloat(float min, float max){
    return min + (max - min) * (GetRand(10000) / 10000.0f);
    
}
