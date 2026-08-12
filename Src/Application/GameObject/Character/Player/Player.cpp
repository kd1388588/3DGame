#include "Player.h"
#include "../../Camera/TPSCamera/TPSCamera.h"
#include "../../../Scene/SceneManager.h"

void Player::Init()
{
	m_model = std::make_shared<KdModelWork>();

	// 1. キャラクターのベースモデルをロード
	m_model->SetModelData("Asset/Models/GameObject/Player/CharaBase/CharaBase.gltf");

	// 2. 各アニメーションファイルの読み込みと登録
	// ----------------------------------------------------------------------
	// ① 待機（Idle）アニメーション
	{
		KdModelWork animModel;
		animModel.SetModelData("Asset/Models/GameObject/Player/Sequence1/01_Idle/01_Idle/AS_Idle_Seq/AS_Idle_Seq.gltf");
		if (auto anim = animModel.GetAnimation(0))
		{
			SetAnimationData("Idle", anim);
		}
	}

	// ② 走り/移動（Run）アニメーション（パスはお手元のファイルに変更してください）
	{
		KdModelWork animModel;
		animModel.SetModelData("Asset/Models/GameObject/Player/Sequence1/04_Run/01_Run/01_Run_F_0/AS_Run_F_0_Loop_Seq/AS_Run_F_0_Loop_Seq.gltf");
		if (auto anim = animModel.GetAnimation(0))
		{
			SetAnimationData("Run", anim);
		}
	}

	// ③ 攻撃（Attack）アニメーション（パスはお手元のファイルに変更してください）
	{
		KdModelWork animModel;
		animModel.SetModelData("Asset/Models/GameObject/Player/Sequence1/02_Attack/02_Combo_Attack_02/AS_Combo_Attack_02_All_Seq/AS_Combo_Attack_02_All_Seq.gltf");
		if (auto anim = animModel.GetAnimation(0))
		{
			SetAnimationData("Attack", anim);
		}
	}
	// ----------------------------------------------------------------------

	// 3. 初期状態は待機アニメーションをループ再生
	ChangeAnimation("Idle", true);

	// 初期位置等の設定
	m_pos = { 0, -0.5f, 0.5f };
	Math::Matrix m_scale = Math::Matrix::CreateScale(2.2f);
	Math::Matrix m_trans = Math::Matrix::CreateTranslation(m_pos);
	m_mWorld = m_scale * m_trans;
}

void Player::Update()
{
	// 基底クラス(BaseChara)のアニメーション時間更新 & CalcNodeMatrices を呼ぶ
	BaseChara::Update();

	if (m_currentAnimName == "Attack")
	{
		if (!m_animator.IsAnimationEnd())
		{
			// キャラクターの現在の角度から正面方向ベクトルを計算
			Math::Matrix rot = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));
			Math::Vector3 forward = Math::Vector3::TransformNormal({ 0, 0, 1 }, rot);

			// ★ アニメーションの踏み込みに合わせて m_pos を動かす
			// ※ 0.05f の数値を大きくするとより鋭く前進します。アニメーションに合わせて微調整してください。
			m_pos += forward * 0.05f;

			float drawAngle = m_angle + 180.0f;

			// ワールド行列の更新（これをしないと DrawLit に移動が反映されません）
			Math::Matrix m_scale = Math::Matrix::CreateScale(2.2f);
			Math::Matrix m_rotate = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(drawAngle));
			Math::Matrix m_trans = Math::Matrix::CreateTranslation(m_pos);
			m_mWorld = m_scale * m_rotate * m_trans;

			// 攻撃が完了するまでは以降のキー入力をスキップする
			return;
		}
	}

	// 移動フラグと入力ベクトルの初期化
	Math::Vector3 dir = Math::Vector3::Zero;
	bool isMove = false;

	// カメラの向きを取得
	Math::Matrix camera_rect = Math::Matrix::Identity;
	if (!m_camera.expired())
	{
		camera_rect = m_camera.lock()->GetRotationYMatrix();
	}

	// WASD入力で移動ベクトルを計算
	if (GetAsyncKeyState('W') & 0x8000)
	{
		dir += Math::Vector3::TransformNormal({ 0, 0, 1 }, camera_rect);
		isMove = true;
	}
	if (GetAsyncKeyState('A') & 0x8000)
	{
		dir += Math::Vector3::TransformNormal({ -1, 0, 0 }, camera_rect);
		isMove = true;
	}
	if (GetAsyncKeyState('S') & 0x8000)
	{
		dir += Math::Vector3::TransformNormal({ 0, 0, -1 }, camera_rect);
		isMove = true;
	}

	if (GetAsyncKeyState('D') & 0x8000)
	{
		dir += Math::Vector3::TransformNormal({ 1, 0, 0 }, camera_rect);
		isMove = true;
	}

	// ① 攻撃キー（例: Jキーや左クリックなど）
	if (GetAsyncKeyState('J') & 0x8000)
	{
		// 攻撃アニメーション（単発再生: isLoop = false）
		ChangeAnimation("Attack", false);
	}
	// ② 移動キーが押されている場合
	else if (isMove)
	{
		// 走りアニメーション（ループ再生: isLoop = true）
		ChangeAnimation("Run", true);
	}
	// ③ 移動も攻撃もしていない場合
	else
	{
		// 待機アニメーション（ループ再生: isLoop = true）
		ChangeAnimation("Idle", true);
	}

	// --------------------------------------------------
	// 移動処理・回転処理（既存の処理）
	// --------------------------------------------------
	if (isMove)
	{
		dir.Normalize();

		// キャラクターの回転計算
		Math::Matrix now_rect = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));
		Math::Vector3 now_dir = Math::Vector3::TransformNormal(Math::Vector3(0, 0, 1), now_rect);

		float dot = now_dir.Dot(dir);
		dot = acos(std::clamp(dot, -1.0f, 1.0f));

		float angle = DirectX::XMConvertToDegrees(dot);

		if (angle >= 0.1f)
		{
			if (angle > 10.0f) angle = 10.0f;

			Math::Vector3 cross = now_dir.Cross(dir);
			if (cross.y >= 0) { m_angle += angle; }
			else { m_angle -= angle; }
		}

		// 移動座標の追加 (移動速度)
		m_pos += dir * 0.05f; // ※移動速度は必要に応じて調整してください
	}

	Math::Matrix m_scale = Math::Matrix::CreateScale(2.2f);


	float drawAngle = m_angle + 180.0f;
	Math::Matrix m_rotate = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(drawAngle));

	Math::Matrix m_trans = Math::Matrix::CreateTranslation(m_pos);
	m_mWorld = m_scale * m_rotate * m_trans;
}

void Player::PostUpdate()
{

}

void Player::DrawLit()
{
	if (m_model)
	{
		//// CullNone=>裏面の面も描画する
		//KdShaderManager::Instance().ChangeRasterizerState(KdRasterizerState::CullNone);
		//KdShaderManager::Instance().m_StandardShader.DrawModel(*m_model, m_mWorld);

		//// CullBack=>表面の面だけ描画する
		////KdShaderManager::Instance().ChangeRasterizerState(KdRasterizerState::CullBack);

		// ① カリング（背面非表示）を無効化し、強制的に両面描画にする
		KdShaderManager::Instance().ChangeRasterizerState(KdRasterizerState::CullNone);

		// ② 髪の毛などの半透明部分を透過させるため、アルファブレンドを有効にする
		KdShaderManager::Instance().ChangeBlendState(KdBlendState::Alpha);

		// ③ 描画（ここで必ず m_mWorld を渡すことで座標が反映されます）
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_model, m_mWorld);

		// ④ 他のオブジェクトの描画に影響が出ないよう、ステートを元に戻す
		KdShaderManager::Instance().UndoBlendState();
		KdShaderManager::Instance().UndoRasterizerState();
	}
}
