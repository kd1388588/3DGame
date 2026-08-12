#include "Ground.h"

void Ground::Init()
{
	if (!m_spModel)
	{
		m_spModel = std::make_shared<KdModelWork>();
		m_spModel->SetModelData("Asset/Models/GameObject/Ground/Ground.gltf");

		Math::Matrix m_scale = Math::Matrix::CreateScale(100);
		m_mWorld = m_scale;

		m_pCollider = std::make_unique<KdCollider>();
		m_pCollider->RegisterCollisionShape
		(
			"GroundCollision",
			m_spModel,
			KdCollider::TypeGround
		);
	}
}

void Ground::DrawLit()
{
	if (!m_spModel) return;
	KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spModel, m_mWorld);
}
