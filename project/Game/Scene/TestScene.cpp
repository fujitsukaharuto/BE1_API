#include "TestScene.h"
#include "ImGuiManager.h"
#include "CameraManager.h"
#include "FPSKeeper.h"
#include "Particle/ParticleManager.h"
#include "Engine/Model/ObjectRenderer.h"
#include "Engine/Editor/CommandManager.h"
#include "Engine/Logger/Logger.h"
#include "Engine/Http/HttpClient.h"
#include <chrono>
#include <algorithm>

using namespace Core;
using namespace Graphics;
using namespace Math;

using json = nlohmann::json;


TestScene::TestScene() {}

TestScene::~TestScene() {
}

void TestScene::Initialize() {

	dxcommon_->GetOffscreenManager()->ResetPostEffect();
	dxcommon_->GetOffscreenManager()->AddPostEffect(PostEffectList::Bloom);

#pragma region シーン遷移用
	black_ = std::make_unique<Sprite>();
	black_->Load("white2x2.png");
	black_->SetColor(Colors::Black);
	black_->SetSize({ float(MyWin::kWindowWidth),float(MyWin::kWindowHeight) });
	black_->SetAnchor({ 0.0f,0.0f });
#pragma endregion

	cMane_ = std::make_unique<CollisionManager>();

}

void TestScene::Update() {

	cMane_->Reset();

#ifdef _DEBUGMODE
	// BE1_API logic
	if (postFuture_.valid()) {
		if (postFuture_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
			postResult_ = postFuture_.get();
		}
	}
	if (patchFuture_.valid()) {
		if (patchFuture_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
			patchResult_ = patchFuture_.get();
		}
	}

	// sw_game logic
	if (swState_ == SwGameState::INGAME) {
		swTimer_ += FPSKeeper::DeltaTime();
	}

	if (swScoreFuture_.valid()) {
		if (swScoreFuture_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
			swPostResult_ = swScoreFuture_.get();
			swRankingFuture_ = GetScoresAsync();
		}
	}

	if (swAuthFuture_.valid()) {
		if (swAuthFuture_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
			swAuthResult_ = swAuthFuture_.get();
			// ログイン成功チェック (バックエンドのレスポンスに合わせて調整が必要)
			// ここでは簡易的に "success" という文字列が含まれているかチェック
			if (swAuthResult_.find("success") != std::string::npos) {
				swState_ = SwGameState::START;
			}
		}
	}

	if (swRankingFuture_.valid()) {
		if (swRankingFuture_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
			std::string res = swRankingFuture_.get();
			try {
				json data = json::parse(res);
				swRankings_.clear();
				if (data.is_array()) {
					for (const auto& item : data) {
						ScoreRecord record;
						record.id = item["id"].get<int>();
						record.score = item["score"].get<int>();
						swRankings_.push_back(record);
					}
				}
				postScoreResult_ = "取得成功";
			}
			catch (...) {
				postScoreResult_ = "取得エラー";
			}
		}
	}

#endif // _DEBUG

	BlackFade();

	cMane_->CheckAllCollision();

}

void TestScene::Draw() {

#ifdef _DEBUGMODE
	ObjectRenderer::GetInstance()->RenderGrid();
#endif // _DEBUG

#pragma region 背景描画


#pragma endregion

#pragma region 3Dオブジェクト
	


#ifdef _DEBUGMODE
	CommandManager::GetInstance()->Draw();
#endif // _DEBUG

#pragma endregion

#pragma region 前景スプライト
	if (blackTime_ != 0.0f) {
		black_->Draw();
	}

#pragma endregion
}

void TestScene::DebugGUI() {
#ifdef _DEBUGMODE
	ImGui::Indent();
	
	ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_Selected;
	if (ImGui::TreeNodeEx("BE1_API", flags)) {

		ImGui::InputText("Fetch URL", urlBuffer_, sizeof(urlBuffer_));
		if (ImGui::Button("Fetch Users")) {
			FetchUsers();
		}

		for (const auto& user : users_) {
			ImGui::Text("ID: %d, Name: %s", user.id, user.name.c_str());
		}

		ImGui::Separator();

		if (ImGui::Button("Post Faculty")) {
			postFuture_ = PostFacultyAsync("メガゲームクリエイター科");
		}

		if (!postResult_.empty()) {
			ImGui::Text("Post Result: %s", postResult_.c_str());
		}

		ImGui::Separator();

		ImGui::InputInt("Update ID", &updateId_);
		ImGui::InputText("Update Name", updateNameBuffer_, sizeof(updateNameBuffer_));
		if (ImGui::Button("Update Faculty")) {
			patchFuture_ = PatchFacultyAsync(updateId_, updateNameBuffer_);
		}

		if (!patchResult_.empty()) {
			ImGui::Text("Update Result: %s", patchResult_.c_str());
		}

		ImGui::TreePop();
	}

	if (ImGui::TreeNodeEx("sw_game", flags)) {
		switch (swState_) {
		case SwGameState::START:
			ImGui::Text("Timer Game: 10.0秒ぴったしで止めよう");
			if (ImGui::Button("Start")) {
				swState_ = SwGameState::INGAME;
				swTimer_ = 0.0f;
				swRankings_.clear();
				swPostResult_ = "";
			}
			ImGui::Separator();
			if (ImGui::Button("ログイン画面へ")) {
				swState_ = SwGameState::LOGIN;
				swAuthResult_ = "";
			}
			ImGui::SameLine();
			if (ImGui::Button("新規登録画面へ")) {
				swState_ = SwGameState::REGISTER;
				swAuthResult_ = "";
			}
			break;

		case SwGameState::LOGIN:
			ImGui::Text("--- ログイン ---");
			ImGui::InputText("User Name", swUserName_, sizeof(swUserName_));
			ImGui::InputText("Password", swPassword_, sizeof(swPassword_), ImGuiInputTextFlags_Password);
			if (ImGui::Button("ログイン")) {
				swAuthFuture_ = LoginUserAsync(swUserName_, swPassword_);
				swAuthResult_ = "ログイン中...";
			}
			if (ImGui::Button("戻る")) {
				swState_ = SwGameState::START;
			}
			if (!swAuthResult_.empty()) {
				ImGui::Text("結果: %s", swAuthResult_.c_str());
			}
			break;

		case SwGameState::REGISTER:
			ImGui::Text("--- 新規ユーザー登録 ---");
			ImGui::InputText("User Name", swUserName_, sizeof(swUserName_));
			ImGui::InputText("Password", swPassword_, sizeof(swPassword_), ImGuiInputTextFlags_Password);
			if (ImGui::Button("登録")) {
				swAuthFuture_ = RegisterUserAsync(swUserName_, swPassword_);
				swAuthResult_ = "登録中...";
			}
			if (ImGui::Button("戻る")) {
				swState_ = SwGameState::START;
			}
			if (!swAuthResult_.empty()) {
				ImGui::Text("結果: %s", swAuthResult_.c_str());
			}
			break;

		case SwGameState::INGAME:
			if (swTimer_ <= 7.0f) {
				ImGui::Text("経過時間 : %.3f 秒", swTimer_);
			}
			else {
				ImGui::Text("経過時間 : ???");
			}

			if (ImGui::Button("Stop")) {
				swState_ = SwGameState::RESULT;
				// Score計算
				if (swTimer_ > 10.0f) {
					swScore_ = 0;
				}
				else {
					swScore_ = (int)(std::max)(0.0f, 1000.0f - (10.0f - swTimer_) * 1000.0f);
				}
			}
			break;

		case SwGameState::RESULT:
			ImGui::Text("結果 : %.3f 秒", swTimer_);
			if (swScore_ == 0 && swTimer_ > 10.0f) {
				ImGui::TextColored(ImVec4(1, 0, 0, 1), "時間超過");
			}
			else {
				ImGui::Text("スコア : %d", swScore_);
			}

			if (ImGui::Button("スコア送信")) {
				swScoreFuture_ = PostScoreAsync(swScore_);
				swState_ = SwGameState::RANKING;
			}
			break;

		case SwGameState::RANKING:
			if (!swPostResult_.empty()) {
				ImGui::Text("送信状況: %s", swPostResult_.c_str());
			}
			ImGui::Text("--- ランキング (Top 5) ---"); ImGui::SameLine();
			ImGui::Text(postScoreResult_.c_str());
			if (swRankings_.empty()) {
				ImGui::Text("ランキング取得中...");
			}
			else {
				for (int i = 0; i < (int)swRankings_.size(); ++i) {
					ImGui::Text("%d. ID: %d | スコア: %d", i + 1, swRankings_[i].id, swRankings_[i].score);
				}
			}

			if (ImGui::Button("Restart")) {
				swState_ = SwGameState::START;
			}
			break;
		}

		ImGui::TreePop();
	}
	
	ImGui::Unindent();
	
#endif // _DEBUG
}

void TestScene::ParticleDebugGUI() {
#ifdef _DEBUGMODE
	ImGui::Indent();

	ImGui::Unindent();
#endif // _DEBUG
}

void TestScene::FetchUsers() {
	CURL* curl = curl_easy_init();
	if (curl) {
		std::string response;
		curl_easy_setopt(curl, CURLOPT_URL, urlBuffer_);

		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
		CURLcode res = curl_easy_perform(curl);

		if (res == CURLE_OK) {
			try {
				json data = json::parse(response);
				users_.clear();

				if (data.is_array()) {
					for (const auto& faculty : data) {
						User user;
						user.id = faculty["id"].get<int>();
						user.name = faculty["name"].get<std::string>();
						users_.push_back(user);
					}
				}
				else if (data.is_object()) {
					User user;
					user.id = data["id"].get<int>();
					user.name = data["name"].get<std::string>();
					users_.push_back(user);
				}
			}
			catch (const std::exception& e) {
				Logger::WriteUtf8(std::format("JSON Parse Error: {}\n", e.what()));
			}
		}
		else {
			Logger::WriteUtf8(std::format("CURL Error: {}\n", curl_easy_strerror(res)));
		}

		curl_easy_cleanup(curl);
	}
}

void TestScene::BlackFade() {
	if (isChangePhase_) {
		if (blackTime_ < blackLimit_) {
			blackTime_ += FPSKeeper::DeltaTimeFrame();
			if (blackTime_ >= blackLimit_) {
				blackTime_ = blackLimit_;
			}
		} else {

		}
	} else {
		if (blackTime_ > 0.0f) {
			blackTime_ -= FPSKeeper::DeltaTimeFrame();
			if (blackTime_ <= 0.0f) {
				blackTime_ = 0.0f;
			}
		}
	}
	black_->SetColor({ 0.0f,0.0f,0.0f,Lerp(0.0f,1.0f,(1.0f / blackLimit_ * blackTime_)) });

#ifdef _DEBUGMODE
	if (Input::GetInstance()->PushKey(DIK_RETURN) && Input::GetInstance()->PushKey(DIK_P) && Input::GetInstance()->PushKey(DIK_D) && Input::GetInstance()->TriggerKey(DIK_S)) {
		if (blackTime_ == 0.0f) {
			isChangePhase_ = true;
			isParticleDebugScene_ = true;
		}
	}
#endif // _DEBUG
}
