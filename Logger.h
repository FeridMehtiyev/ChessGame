#pragma once
#include <vector>
#include <string>
#include <fstream>

class Logger
{
public:
	static void log(const std::wstring& message);
	static void logError(const std::wstring& errorMessage);

	static void clearLogs();
	static const std::vector<std::wstring>& getLogs();
private:
	inline static std::vector<std::wstring> logStack;
};