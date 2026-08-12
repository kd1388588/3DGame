#include "GameScene.h"
#include"../SceneManager.h"

// カメラ
#include "../../GameObject/Camera/TPSCamera/TPSCamera.h"

// Player関連
#include "../../GameObject/Character/Player/Player.h"

// Enemy関連

// その他Game内Object
#include "../../GameObject/Ground/Ground.h"

void GameScene::Event()
{
	if (GetAsyncKeyState('T') & 0x8000)
	{
		SceneManager::Instance().SetNextScene
		(
			SceneManager::SceneType::Title
		);
	}
}

void GameScene::Init()
{
	std::shared_ptr<Ground> ground = std::make_shared<Ground>();
	ground->Init();
	m_objList.push_back(ground);

	std::shared_ptr<Player> player = std::make_shared<Player>();
	player->Init();
	m_objList.push_back(player);

	std::shared_ptr<TPSCamera> camera = std::make_shared<TPSCamera>();
	camera->Init();
	m_objList.push_back(camera);

	player->SetCamera(camera);
	camera->SetTarget(player);
}
