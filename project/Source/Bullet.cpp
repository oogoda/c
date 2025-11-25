#include "Bullet.h"
#include "Foam.h"

Bullet::Bullet(){
	bulletImage = LoadGraph("data/Bullet.png");

	pos.x = 200;
	pos.y = 200;

	foamTimer = 0.0f;

	speed = 1.0f;       
	maxSpeed = 20.0f;  
	accel = 0.1f;        
	timer = 0.0f;

}

Bullet::~Bullet()
{
}

void Bullet::Update(){
	BulletMove();


	//// エフェクト生成タイマー更新
	//foamTimer -= Time::DeltaTime();
	//if (foamTimer <= 0.0f) {

	//	// エフェクト生成
	//	Foam* f = new Foam(pos);

	//	foamTimer = 0.001f;
	//}

		// --- 泡の生成間隔を速度に応じて変える ---
	float minInterval = 0.00001f;   // 高速時の最短間隔
	float maxInterval = 0.01f;     // 低速時の長間隔

	// 速度に応じて泡の間隔を短くする
	float interval = maxInterval - (speed / maxSpeed) * (maxInterval - minInterval);

	foamTimer -= Time::DeltaTime();
	if (foamTimer <= 0.0f) {
		// 泡生成
		Foam* f = new Foam(pos);

		// 次の泡までの間隔を速度依存で設定
		foamTimer = interval;
	}

}

void Bullet::Draw(){
	DrawFormatString(0, 0, GetColor(255, 0, 0), "speed : %.1f", speed);

	DrawRectRotaGraph(pos.x, pos.y, 0, 0, 81, 45, 2.0f, 0.0f, bulletImage, true);

}

void Bullet::BulletMove(){
	timer += Time::DeltaTime();

	// 最初の0.5秒は徐々に加速
	if (timer < 0.5f) {
		float t = timer / 0.5f;    
		float initialSpeed = 5.0f;  
		speed = initialSpeed * t;
	}
	else {
		// 0.5秒経過したら加速
		if (speed < maxSpeed) {
			speed += accel * 60.0f;  // フレーム補正
			if (speed > maxSpeed) speed = maxSpeed;
		}
	}



	// 前進
	pos.x += speed;

}
