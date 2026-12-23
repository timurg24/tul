// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2026 Timur Gabdrakhmanov

#pragma once

#include <vector>
#include <string>

namespace tul 
{

    class Cli
    {
    public:
        Cli(int argc, char** argv) { init(argc, argv); }

        /// @brief Returns the index of an argument
        /// @param name Name of argument
        /// @return Index (-1 if not found)
        int CheckArgument(const std::string& name)
        {
            for(int i = 0; i < arguments.size(); i++)
            {
                if(arguments[i] == name) return i;
            }
            return -1;
        }

        /// @brief Returns the argument at an index
        /// @param index Index
        /// @return Value ("" if not found)
        std::string GetArgument(int index)
        {   
            if(index >= arguments.size()) return "";
            if(index < 0) return "";
            return arguments[index];
        }

        /// @brief Returns a value for a key
        /// @param key Key (will look for --key)
        /// @return Value ("" if not found)
        std::string GetValue(const std::string& key)
        {
            return GetArgument(CheckArgument("--" + key));
        }

    private:
        std::vector<std::string> arguments;

        void init(int argc, char** argv)
        {
            arguments.resize(argc-1);
            int size = sizeof(argv) / sizeof(argv[0]);
            arguments.assign(argv, argv + size);
        }
    };


} // namespace tul