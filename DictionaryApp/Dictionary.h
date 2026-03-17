#pragma once

#include <unordered_map>
#include <vector>
#include <string>
#include <afxstr.h>

class Dictionary
{
public:

    void LoadTextFile(CString filename);

    void SaveDictionary(const std::string& filename);

    void LoadDictionary(const std::string& filename);

    std::vector<std::pair<std::string, int>> GetAlphabetical();

    std::vector<std::pair<std::string, int>> GetByFrequency();

    void Clear();

private:

    std::unordered_map<std::string, int> words;

    std::string Normalize(const std::string& word);
};