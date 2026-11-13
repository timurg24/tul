#include "tul/Config/INIOps.hpp"
#include "tul/StringOps.hpp"
#include "tul/FileOps.hpp"

// std
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {

    /// @brief Removes leading and trailing whitespace (including \r)
    /// @param text Text
    /// @return Trimmed text
    std::string trim(const std::string& text)
    {
        const char* whitespace = " \t\r\n";
        std::size_t start = text.find_first_not_of(whitespace);
        if(start == std::string::npos) return "";
        std::size_t end = text.find_last_not_of(whitespace);
        return text.substr(start, end - start + 1);
    }

    std::invalid_argument conversionError(const std::string& key, const std::string& value, const char* type)
    {
        return std::invalid_argument("INI key '" + key + "' has value '" + value + "' which is not a valid " + type);
    }

} // namespace

/// @brief Parses INI text into the value map
/// @param contents INI text
void tul::INIFile::parseFile(const std::string& contents) {
    std::vector<std::string> lines = tul::SplitString(contents, '\n');
    std::string lastSection = "";
    for(const auto& rawLine : lines) {
        std::string line = trim(rawLine);

        if(line.empty() || line[0] == '#' || line[0] == ';') continue;

        // sections
        if(line[0] == '[') {
            if(line.back() == ']')
                lastSection = trim(line.substr(1, line.size() - 2));
            continue;
        }

        // lines without '=' are ignored
        std::size_t separator = line.find('=');
        if(separator == std::string::npos) continue;

        std::string key = trim(line.substr(0, separator));
        std::string value = trim(line.substr(separator + 1));
        if(key.empty()) continue;

        if(lastSection != "")
            key = lastSection + "." + key;

        values[key] = value;
    }
}

/// @brief Reads and parses an INI file
/// @param path File path
tul::INIFile::INIFile(const std::filesystem::path& path) {
    std::string contents = tul::ReadFile(path);
    parseFile(contents);
}

/// @brief Parses INI text
/// @param contents INI text
tul::INIFile::INIFile(const std::string& contents) {
    parseFile(contents);
}

/// @brief Checks if a key exists
/// @param key Key (section.key for keys inside a section)
/// @return True if the key exists
bool tul::INIFile::HasKey(const std::string& key) const {
    return values.find(key) != values.end();
}

/// @brief Gets a value as a string
/// @param key Key (section.key for keys inside a section)
/// @throws std::out_of_range If the key does not exist
/// @return Reference to the stored value
std::string& tul::INIFile::GetString(const std::string& key) {
    auto it = values.find(key);
    if(it == values.end())
        throw std::out_of_range("INI key not found: " + key);
    return it->second;
}

/// @brief Gets a value as a float
/// @param key Key (section.key for keys inside a section)
/// @throws std::out_of_range If the key does not exist or the value is out of range
/// @throws std::invalid_argument If the value is not a number
/// @return Value
float tul::INIFile::GetFloat(const std::string& key) {
    const std::string& value = GetString(key);
    std::size_t used = 0;
    float result;
    try {
        result = std::stof(value, &used);
    } catch(const std::invalid_argument&) {
        throw conversionError(key, value, "float");
    }
    if(used != value.size()) throw conversionError(key, value, "float");
    return result;
}

/// @brief Gets a value as a bool
/// @note Accepts true/false, yes/no, on/off, 1/0 (case-insensitive)
/// @param key Key (section.key for keys inside a section)
/// @throws std::out_of_range If the key does not exist
/// @throws std::invalid_argument If the value is not a recognized boolean
/// @return Value
bool tul::INIFile::GetBool(const std::string& key) {
    std::string value = GetString(key);
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if(value == "true" || value == "yes" || value == "on" || value == "1") return true;
    if(value == "false" || value == "no" || value == "off" || value == "0") return false;
    throw conversionError(key, GetString(key), "bool");
}

/// @brief Gets a value as an int
/// @param key Key (section.key for keys inside a section)
/// @throws std::out_of_range If the key does not exist or the value is out of range
/// @throws std::invalid_argument If the value is not an integer
/// @return Value
int tul::INIFile::GetInt(const std::string& key) {
    const std::string& value = GetString(key);
    std::size_t used = 0;
    int result;
    try {
        result = std::stoi(value, &used);
    } catch(const std::invalid_argument&) {
        throw conversionError(key, value, "int");
    }
    if(used != value.size()) throw conversionError(key, value, "int");
    return result;
}
