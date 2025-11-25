#pragma once
#include "../Library/GameObject.h"
#include "Vector2.h"

class Bullet :public GameObject {
public:
	Bullet();
	~Bullet();
	void Update()override;
	void Draw()override;

private:
	void BulletMove();

	Vector2 pos;
	int bulletImage;

	float foamTimer;


	float speed;        // 現在の速度
	float maxSpeed;     // 最高速度（一定速度）
	float accel;        // 加速度
	float timer;
};