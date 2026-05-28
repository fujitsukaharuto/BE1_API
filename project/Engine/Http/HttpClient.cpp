#include "HttpClient.h"
#include <curl/curl.h>
#include <sstream>
#include <iostream>
#include "json.hpp"
#include "Engine/Logger/Logger.h"

using json = nlohmann::json;

std::future<std::string> GetAllFacultiesAsync() {
	return std::async(std::launch::async, []() -> std::string {
		CURL* curl = curl_easy_init();
		if (!curl) return "CURL初期化エラー";

		std::string response;
		curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:3000/users");
		curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		curl_easy_cleanup(curl);
		if (res != CURLE_OK) {
			return std::string("取得エラー：") + curl_easy_strerror(res);
		}

		return response;
		});
}

std::future<std::string> GetFacultyByIdAsync(int id) {
	return std::async(std::launch::async, [id]() -> std::string {
		CURL* curl = curl_easy_init();
		if (!curl) return "CURL初期化エラー";

		std::string response;
		std::stringstream url;
		url << "http://localhost:3000/users/" << id;
		curl_easy_setopt(curl, CURLOPT_URL, url.str().c_str());
		curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		curl_easy_cleanup(curl);
		if (res != CURLE_OK) {
			return std::string("取得エラー：") + curl_easy_strerror(res);
		}

		return response;
		});
}

std::future<std::string> PostFacultyAsync(const std::string& name) {
	return std::async(std::launch::async, [name]() -> std::string {
		CURL* curl = curl_easy_init();
		if (!curl) return "CURL初期化エラー";

		json body = {
			{"name",name}
		};
		std::string bodyStr = body.dump();
		struct curl_slist* headers = nullptr;
		headers = curl_slist_append(headers,
			"Content-Type: application/json");

		std::string response;
		curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:3000/users");
		curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
		curl_easy_setopt(curl, CURLOPT_POST, 1L);
		curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyStr.c_str());
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		curl_easy_cleanup(curl);
		if (res != CURLE_OK) {
			return std::string("送信エラー：") + curl_easy_strerror(res);
		}

		return response;
		});
}

std::future<std::string> PatchFacultyAsync(int id, const std::string& newName) {
	return std::async(std::launch::async, [id,newName]() -> std::string {
		CURL* curl = curl_easy_init();
		if (!curl) return "CURL初期化エラー";

		std::string response;
		std::stringstream url;
		url << "http://localhost:3000/users/" << id;

		json requestBody = {
			{"name",newName}
		};
		std::string requestStr = requestBody.dump();
		struct curl_slist* headers = nullptr;
		headers = curl_slist_append(headers,
			"Content-Type: application/json");

		curl_easy_setopt(curl, CURLOPT_URL, url.str().c_str());
		curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "PATCH");
		curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
		curl_easy_setopt(curl, CURLOPT_POSTFIELDS, requestStr.c_str());
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		curl_slist_free_all(headers);
		curl_easy_cleanup(curl);
		if (res != CURLE_OK) {
			return std::string("更新エラー：") + curl_easy_strerror(res);
		}

		return response;
		});
}

std::future<std::string> DeleteFacultyAsync(int id) {
	return std::async(std::launch::async, [id]() -> std::string {
		CURL* curl = curl_easy_init();
		if (!curl) return "CURL初期化エラー";

		std::string response;
		std::stringstream url;
		url << "http://localhost:3000/users/" << id;
		curl_easy_setopt(curl, CURLOPT_URL, url.str().c_str());
		curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		curl_easy_cleanup(curl);
		if (res != CURLE_OK) {
			return std::string("削除エラー：") + curl_easy_strerror(res);
		}

		return response;
		});
}

std::future<std::string> GetScoresAsync() {
	return std::async(std::launch::async, []() -> std::string {
		CURL* curl = curl_easy_init();
		if (!curl) return "CURL初期化エラー";

		std::string response;
		curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:3000/scores/ranking");
		curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		curl_easy_cleanup(curl);
		if (res != CURLE_OK) {
			return std::string("取得エラー：") + curl_easy_strerror(res);
		}

		return response;
		});
}

std::future<std::string> PostScoreAsync(int score) {
	return std::async(std::launch::async, [score]() -> std::string {
		CURL* curl = curl_easy_init();
		if (!curl) return "CURL初期化エラー";

		json body = {
			{"score", score}
		};
		std::string bodyStr = body.dump();
		struct curl_slist* headers = nullptr;
		headers = curl_slist_append(headers, "Content-Type: application/json");

		std::string response;
		curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:3000/scores");
		curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
		curl_easy_setopt(curl, CURLOPT_POST, 1L);
		curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyStr.c_str());
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		long httpCode = 0;
		curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
		curl_slist_free_all(headers);
		curl_easy_cleanup(curl);
		if (res != CURLE_OK) {
			return std::string("送信エラー：") + curl_easy_strerror(res);
		}

		std::stringstream ss;
		ss << "HTTP " << httpCode << ": " << response;
		return ss.str();
		});
}

std::future<std::string> RegisterUserAsync(const std::string& name, const std::string& password) {
	return std::async(std::launch::async, [name, password]() -> std::string {
		CURL* curl = curl_easy_init();
		if (!curl) return "CURL初期化エラー";

		json body = {
			{"name", name},
			{"password", password}
		};
		std::string bodyStr = body.dump();
		struct curl_slist* headers = nullptr;
		headers = curl_slist_append(headers, "Content-Type: application/json");

		std::string response;
		curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:3000/users/new");
		curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
		curl_easy_setopt(curl, CURLOPT_POST, 1L);
		curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyStr.c_str());
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		curl_slist_free_all(headers);
		curl_easy_cleanup(curl);
		if (res != CURLE_OK) {
			return std::string("送信エラー：") + curl_easy_strerror(res);
		}

		return response;
		});
}

std::future<std::string> LoginUserAsync(const std::string& name, const std::string& password) {
	return std::async(std::launch::async, [name, password]() -> std::string {
		CURL* curl = curl_easy_init();
		if (!curl) return "CURL初期化エラー";

		json body = {
			{"name", name},
			{"password", password}
		};
		std::string bodyStr = body.dump();
		struct curl_slist* headers = nullptr;
		headers = curl_slist_append(headers, "Content-Type: application/json");

		std::string response;
		curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:3000/users/login");
		curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
		curl_easy_setopt(curl, CURLOPT_POST, 1L);
		curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyStr.c_str());
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Logger::WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		curl_slist_free_all(headers);
		curl_easy_cleanup(curl);
		if (res != CURLE_OK) {
			return std::string("送信エラー：") + curl_easy_strerror(res);
		}

		return response;
		});
}

