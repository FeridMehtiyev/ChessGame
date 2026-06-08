#include "Logger.h"
#include <fstream>

void Logger::clearLogs()
{
    logStack.clear();
    // narrow filename - wofstream(L"...") is a Windows MSVC extension
    std::wofstream outFile("debug_log.txt", std::ios::trunc);
    if (outFile.is_open()) outFile.close();
}

void Logger::log(const std::wstring& message)
{
    std::wstring fullMessage = L"INFO: " + message;
    logStack.push_back(fullMessage);

    std::wofstream outFile("debug_log.txt", std::ios::app);
    if (outFile.is_open()) {
        outFile << fullMessage << std::endl;
        outFile.close();
    }
}

void Logger::logError(const std::wstring& errorMessage)
{
    std::wstring fullMessage = L"ERROR: " + errorMessage;
    logStack.push_back(fullMessage);

    std::wofstream outFile("debug_log.txt", std::ios::app);
    if (outFile.is_open()) {
        outFile << fullMessage << std::endl;
        outFile.close();
    }
}

const std::vector<std::wstring>& Logger::getLogs()
{
    return logStack;
}