// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2026 Timur Gabdrakhmanov

#pragma once

#include <string>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>

namespace tul
{
    class File
    {   
    public:
        File() = default;
        File(const std::filesystem::path& path)
        {
            read = std::ifstream(path, std::ios::binary | std::ios::ate);
            if(read)
                currentPath = path;
        }

        /// @brief Reads a file into a string
        /// @param path File path
        /// @return Contents ("" if not found)
        static std::string ReadFileWhole(const std::filesystem::path& path)
        {
            std::ifstream file(path, std::ios::binary);
            if(!file) return "";

            std::stringstream buffer;
            buffer << file.rdbuf();
            file.close();
            return buffer.str();
        }

        /// @brief Caches file contents into member string
        /// @return Cached contents ("" if not found)
        const std::string& GetContentsWhole()
        {
            if(strCache || currentPath.empty()) return strContents;
            
            // read ifstream to strContents
            read.clear();
            read.seekg(0, std::ios::beg);
            std::stringstream buffer;
            buffer << read.rdbuf();
            strContents = buffer.str();
            strCache = true;
            return strContents;
        }

        /// @brief Reads a binary file into a vector of bytes
        /// @param path File path
        /// @return Contents (empty if not found)
        static std::vector<uint8_t> ReadBinaryWhole(const std::filesystem::path& path)
        {
            std::ifstream file(path, std::ios::binary);
            if(!file) return {};

            std::vector<uint8_t> bytes;

            file.clear();
            file.seekg(0, std::ios::end);

            const auto size = file.tellg();

            if(size < 0) return bytes;

            if (!file.seekg(0, std::ios::beg))
                return bytes;

            bytes.resize(size);
            if(!file.read(reinterpret_cast<char*>(bytes.data()), size)) { return {}; }
            return bytes;
        }

        /// @brief Caches file contents into member vector
        /// @return Cached contents (empty if not found)
        const std::vector<uint8_t>& GetBinaryWhole()
        {
            if(byteCache || currentPath.empty()) return byteContents;

            read.clear();
            read.seekg(0, std::ios::end);

            const auto size = read.tellg();

            if(size < 0) return byteContents;

            if (!read.seekg(0, std::ios::beg))
                return byteContents;

            byteContents.resize(size);
            if(!read.read(reinterpret_cast<char*>(byteContents.data()), size))
            {
                byteContents.clear();
                return byteContents;
            }
            
            byteCache = true;
            return byteContents;
        }

        /// @brief Reads some bytes from the file
        /// @param offset Byte offset
        /// @param size How much to read
        /// @param data Data
        void ReadBytes(size_t offset, size_t size, std::vector<uint8_t>& data)
        {
            if(byteCache)
            {
                if(offset > byteContents.size() || size > byteContents.size() - offset)
                {
                    data.clear();
                    return;
                }

                data.assign(
                    byteContents.begin() + offset,
                    byteContents.begin() + offset + size
                );
                return;
            }
            
            if(currentPath.empty() || !read.good() || !read.is_open()) data.clear();


            read.seekg(offset, std::ios::beg);
            data.resize(size);
            read.read(
                reinterpret_cast<char*>(data.data()),
                data.size()
            );
        }

    private:
        std::filesystem::path currentPath = "";
        std::ifstream read;

        bool strCache = false;
        std::string strContents = "";
        bool byteCache = false;
        std::vector<uint8_t> byteContents{};
    };

} // namespace tul