// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2026 Timur Gabdrakhmanov

#pragma once

#include <vector>
#include <string>

namespace tul
{
    /// @brief Hashes a string using the FNV-1a algorith
    /// @param source String
    inline uint32_t FNV1a(const std::string& source)
    {
        uint32_t hash = 2166136261u;

        for(unsigned char c : source)
        {
            hash ^= c;
            hash *= 16777619u;
        }
        return hash;
    }
}