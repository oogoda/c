#include "PlayScene.h"
#include <vector>
#include "Foam.h"
#include "Bullet.h"

PlayScene::PlayScene()
{
	//Foam* f = new Foam();

	push = 0;

}

PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
	if (CheckHitKey(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}

	
	
	if (CheckHitKey(KEY_INPUT_S)) {
		push++;
		if (push == 1) {
			Bullet* b = new Bullet();
		}
	}
	else {
		push = 0;
	}

	int push1= 0;
	if (CheckHitKey(KEY_INPUT_F)) {
		push1++;
		if (push1 == 1) {
		//	Foam* f = new Foam();
		}
	}
}

void PlayScene::Draw()
{

	//DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	//DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));


}
