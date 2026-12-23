// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2026 Timur Gabdrakhmanov

#pragma once

#include <vector>
#include <string>

namespace tul
{
    /// @brief Splits a string by the delimeter
    /// @param source String
    /// @param delimeter Delimeter
    /// @return Split contents
    inline std::vector<std::string> SplitString(const std::string& source, char delimeter)
    {
        std::vector<std::string> result;
        std::string acc;
        
        for(const char c : source) {
            if(c == delimeter) {
                result.emplace_back(acc);
                acc = "";
            } else acc += c;
        }

        result.emplace_back(acc);
        return result;
    }
}