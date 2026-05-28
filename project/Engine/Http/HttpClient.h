#pragma once
#include <string>
#include <future>

std::future<std::string> GetAllFacultiesAsync();
std::future<std::string> GetFacultyByIdAsync(int id);
std::future<std::string> PostFacultyAsync(const std::string& name);
std::future<std::string> PatchFacultyAsync(int id, const std::string& newName);
std::future<std::string> DeleteFacultyAsync(int id);

std::future<std::string> GetScoresAsync();
std::future<std::string> PostScoreAsync(int score);

std::future<std::string> RegisterUserAsync(const std::string& name, const std::string& password);
std::future<std::string> LoginUserAsync(const std::string& name, const std::string& password);
