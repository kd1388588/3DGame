#pragma once
#include <unordered_map>

class BaseChara : public KdGameObject
{
public:

	BaseChara() {}
	~BaseChara() override {}

	void Update() override;
	void DrawLit() override;

	void SetAnimationData(const std::string& name, const std::shared_ptr<KdAnimationData>& animData);
	virtual void ChangeAnimation(const std::string& animName, bool isLoop = true);

	void SetAnimationSpeed(float speed) { m_animSpeed = speed; }

protected:

	Math::Vector3					m_pos;
	std::shared_ptr<KdModelWork>	m_model;
	KdAnimator						m_animator;

	float							m_animSpeed = 1.0f;

	std::string						m_currentAnimName = "";

	std::unordered_map<std::string, std::shared_ptr<KdAnimationData>> m_animMap;

};