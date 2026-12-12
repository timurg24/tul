#pragma once

/**
 * VarOps
 * 
 * Provides an easy way to access runtime user defined variables.
 * 
 * TRANSLATING...
 * 
 * Imagine console commands from Source 1 but simpler
 * 
 * Copyright (c) 2026 Timur Gabdrakhmanov.
 */

#include <string>
#include <map>

namespace tul {

    extern std::map<std::string, std::string> vars;

    bool CheckVariable(const std::string& name);
    std::string& GetVariable(const std::string& name);
    void UpdateVariable(const std::string& name, const std::string& value);

} // namespace tul