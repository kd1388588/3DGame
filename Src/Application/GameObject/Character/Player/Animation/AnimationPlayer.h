#pragma once

class AnimationPlayer
{
public:
	AnimationPlayer() {}
	~AnimationPlayer() {}

	void Init();
	void Update();



private:

	Math::Vector3 m_pos = Math::Vector3::Zero;

};