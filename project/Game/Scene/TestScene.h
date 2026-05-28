#pragma once
#include "Scene/BaseScene.h"
#include "Game/Collider/CollisionManager.h"
#include "Engine/Http/HttpClient.h"
#include <curl/curl.h>
#include <vector>
#include <string>
#include "json.hpp"

/// <summary>
/// Testシーンクラス
/// </summary>
class TestScene :public BaseScene {
public:
	TestScene();
	~TestScene();

	void Initialize()override;
	void Update()override;
	void Draw()override;
	void DebugGUI()override;
	void ParticleDebugGUI()override;

	/// <summary>
	/// シーンチェンジ
	/// </summary>
	void BlackFade();

private:

	void FetchUsers();

	struct User {
		int id;
		std::string name;
	};

	std::vector<User> users_;

	std::future<std::string> postFuture_;
	std::string postResult_;

	std::future<std::string> patchFuture_;
	std::string patchResult_;

	char urlBuffer_[256] = "http://localhost:3000/users/1";
	int updateId_ = 1;
	char updateNameBuffer_[256] = "Updated Name";

	// sw_game
	enum class SwGameState {
		START,
		LOGIN,
		REGISTER,
		INGAME,
		RESULT,
		RANKING
	};
	SwGameState swState_ = SwGameState::START;

	char swUserName_[256] = "";
	char swPassword_[256] = "";
	std::future<std::string> swAuthFuture_;
	std::string swAuthResult_;

	float swTimer_ = 0.0f;
	int swScore_ = 0;
	std::string swPostResult_;
	std::future<std::string> swScoreFuture_;
	std::future<std::string> swRankingFuture_;
	std::string postScoreResult_;
	struct ScoreRecord {
		int id;
		int score;
	};
	std::vector<ScoreRecord> swRankings_;

	std::unique_ptr<CollisionManager> cMane_;

	// sceneChange
	std::unique_ptr<Graphics::Sprite> black_;
	float blackLimit_ = 20.0f;
	float blackTime_ = 20.0f;
	bool isChangePhase_ = false;
	bool isParticleDebugScene_ = false;
};
