#pragma once
#include "../Base/BaseChara.h"

class TPSCamera;

class Player : public BaseChara
{

public:

	Player()					 {}
	~Player()			override {}

	void Init()			override;
	void Update()		override;
	void PostUpdate()	override;

	void DrawLit()		override;

	// カメラ情報をセットする関数
	void SetCamera(std::shared_ptr<TPSCamera>_camera)
	{
		m_camera = _camera;
	}


private:

	std::weak_ptr	<TPSCamera>		m_camera;

	float							m_angle		= 0;
	bool							m_atkFlg	= false;

};