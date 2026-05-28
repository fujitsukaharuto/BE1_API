#include "Game/Scene/GameRun.h"
#include "Engine/Logger/Logger.h"
#include "json.hpp"
#include <memory>
#include <iostream>
#include <curl/curl.h>

using json = nlohmann::json;

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
	curl_global_init(CURL_GLOBAL_ALL);
	CURL* curl = curl_easy_init();
	if (curl) {
		std::string response;
		curl_easy_setopt(curl, CURLOPT_URL,
			"http://localhost:3000/users");

		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
		CURLcode res = curl_easy_perform(curl);

		if (res == CURLE_OK) {
			try {
				json data = json::parse(response);
				for (const auto& faculty : data) {
					int id = faculty["id"].get<int>();
					std::string name = faculty["name"].get<std::string>();
					Logger::WriteUtf8(std::format("ID: {}, Name: {}\n", id, name));
				}
			}
			catch (const std::exception& e) {
				e;
				Logger::WriteUtf8("JSONエラー\n");
			}
		} else {
			// エラー
			Logger::WriteUtf8("エラー\n");
		}

		curl_easy_cleanup(curl);
	}
	curl_global_cleanup();

	std::unique_ptr<Core::Framework> game = std::make_unique<GameRun>();

	game->Run();

	return 0;
}

