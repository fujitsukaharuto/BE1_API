#include "Logger.h"

#include <Windows.h>



void Logger::Log(const std::string& outputString) {
	OutputDebugStringA((outputString + "\n").c_str());
}

void Logger::Log(const std::wstring& outputString) {
	OutputDebugStringA((ConvertString(outputString) + "\n").c_str());
}

void Logger::LogF(const char* format, ...) {
	char buffer[1024];

	va_list args;
	va_start(args, format);
	vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);

	OutputDebugStringA(buffer);
	OutputDebugStringA("\n");
}

std::string Logger::ConvertString(const std::wstring& str) {
	if (str.empty()) {
		return std::string();
	}

	auto sizeNeeded = WideCharToMultiByte(CP_UTF8, 0, str.data(), static_cast<int>(str.size()), NULL, 0, NULL, NULL);
	if (sizeNeeded == 0) {
		return std::string();
	}
	std::string result(sizeNeeded, 0);
	WideCharToMultiByte(CP_UTF8, 0, str.data(), static_cast<int>(str.size()), result.data(), sizeNeeded, NULL, NULL);
	return result;
}

std::wstring Logger::ConvertString(const std::string& str) {
	if (str.empty()) {
		return std::wstring();
	}

	auto sizeNeeded = MultiByteToWideChar(CP_UTF8, 0, reinterpret_cast<const char*>(&str[0]), static_cast<int>(str.size()), NULL, 0);
	if (sizeNeeded == 0) {
		return std::wstring();
	}
	std::wstring result(sizeNeeded, 0);
	MultiByteToWideChar(CP_UTF8, 0, reinterpret_cast<const char*>(&str[0]), static_cast<int>(str.size()), &result[0], sizeNeeded);
	return result;
}

std::wstring Logger::ConvertStringJIS(const std::string& str) {
	int len = MultiByteToWideChar(
		CP_UTF8, 0, str.data(), (int)str.size(), NULL, 0);
	std::wstring ws(len, 0);
	MultiByteToWideChar(
		CP_UTF8, 0, str.data(), (int)str.size(), &ws[0], len);
	return ws;
}

//size_t Logger::WriteCallback(void* c, size_t s, size_t n, std::string* o) {
//	o->append((char*)c, s * n);
//	return s * n;
//}

size_t Logger::WriteCallback(void* c, size_t s, size_t n, void* userp) {
	((std::string*)userp)->append((char*)c, s * n);
	return s * n;
}

void Logger::WriteUtf8(const std::string& str) {
	std::wstring ws = ConvertStringJIS(str);
	OutputDebugStringW(ws.c_str());
	OutputDebugStringA("\n");
}
