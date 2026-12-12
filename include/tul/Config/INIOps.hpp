#pragma once

/**
 * INIOps
 * 
 * Reads .ini config files
 * 
 * Copyright (c) 2026 Timur Gabdrakhmanov.
 */

// std
#include <filesystem>
#include <unordered_map>
#include <string>

namespace tul {

    class INIFile {
    private:
        std::unordered_map<std::string, std::string> values;

        void parseFile(const std::string& contents);
    public:
        
        INIFile() = default;
        explicit INIFile(const std::filesystem::path& path);
        explicit INIFile(const std::string& contents);

        bool HasKey(const std::string& key) const;
        std::string& GetString(const std::string& key);
        float GetFloat(const std::string& key);
        bool GetBool(const std::string& key);
        int GetInt(const std::string& key);
    };

} // namespace tul