#pragma once

class InputPlayer
{
public:
	InputPlayer() {}
	~InputPlayer() { Release(); }

	void Init();
	void Update();



private:

	void Release();

	Math::Vector3 m_pos = Math::Vector3::Zero;

};