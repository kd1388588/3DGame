#include "BaseChara.h"

void BaseChara::Update()
{
	if (m_model)
	{
		// ★第2引数を 1.0f/60.0f から m_animSpeed (1.0f) に変更
		m_animator.AdvanceTime(m_model->WorkNodes(), m_animSpeed);

		// ボーン行列の再計算
		m_model->CalcNodeMatrices();
	}
}

void BaseChara::DrawLit()
{
	if (m_model)
	{
		// 両面描画
		KdShaderManager::Instance().ChangeRasterizerState(KdRasterizerState::CullNone);

		// ★アルファテスト（Cutout）の閾値を設定（透明度20%以下をカット）
		KdShaderManager::Instance().m_StandardShader.SetDissolve(0.2f);

		// 描画
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_model, m_mWorld);

		// パイプラインステートを元に戻す
		KdShaderManager::Instance().UndoRasterizerState();
	}
}

// アニメーションデータをマップに登録
void BaseChara::SetAnimationData(const std::string& name, const std::shared_ptr<KdAnimationData>& animData)
{
	if (animData)
	{
		m_animMap[name] = animData;
	}
}

void BaseChara::ChangeAnimation(const std::string& animName, bool isLoop)
{
	if (m_currentAnimName == animName && !m_animator.IsAnimationEnd())
	{
		return;
	}

	std::shared_ptr<KdAnimationData> targetAnim = nullptr;

	// 1. マップから検索
	auto it = m_animMap.find(animName);
	if (it != m_animMap.end())
	{
		targetAnim = it->second;
	}
	// 2. モデルから検索
	else if (m_model)
	{
		targetAnim = m_model->GetAnimation(animName);
	}

	// 見つかった場合のみアニメーションを変更
	if (targetAnim)
	{
		m_currentAnimName = animName; // 再生中の名前を更新
		m_animator.SetAnimation(targetAnim, isLoop);
	}
}