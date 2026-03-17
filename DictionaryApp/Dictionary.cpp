#include "pch.h"
#include "Dictionary.h"
#include "Logger.h"

#include <fstream>
#include <algorithm>
#include <cctype>
#include <atlconv.h>

std::string Dictionary::Normalize(const std::string& word)
{
    std::string result;

    for (char c : word)
    {
        if (std::isalpha((unsigned char)c))
            result += std::tolower(c);
    }

    return result;
}

void Dictionary::LoadTextFile(CString filename)
{
    CT2A path(filename);

    std::ifstream file(path);

    if (!file)
        throw std::runtime_error("Cannot open text file");

    std::string word;

    while (file >> word)
    {
        word = Normalize(word);

        if (!word.empty())
            words[word]++;
    }

    Logger::Instance().Log(LogLevel::Info, "Text file loaded");
}

void Dictionary::Clear()
{
    words.clear();
}

void Dictionary::SaveDictionary(const std::string& filename)
{
    std::ofstream file(filename);

    if (!file)
        throw std::runtime_error("Cannot save dictionary");

    for (auto& p : words)
        file << p.first << " " << p.second << std::endl;
}

void Dictionary::LoadDictionary(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file)
        throw std::runtime_error("Cannot load dictionary");

    words.clear();

    std::string word;
    int count;

    while (file >> word >> count)
        words[word] = count;
}

std::vector<std::pair<std::string, int>> Dictionary::GetAlphabetical()
{
    std::vector<std::pair<std::string, int>> result(words.begin(), words.end());

    std::sort(result.begin(), result.end(),
        [](auto& a, auto& b)
        {
            return a.first < b.first;
        });

    return result;
}

std::vector<std::pair<std::string, int>> Dictionary::GetByFrequency()
{
    std::vector<std::pair<std::string, int>> result(words.begin(), words.end());

    std::sort(result.begin(), result.end(),
        [](auto& a, auto& b)
        {
            return a.second > b.second;
        });

    return result;
}