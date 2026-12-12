#pragma once

/**
 * FileOps
 * 
 * Handles files 
 * 
 * Copyright (c) 2026 Timur Gabdrakhmanov.
 */

// std
#include <string>
#include <filesystem>

namespace tul {

    std::string ReadFile(const std::filesystem::path& path);

} // namespace tul