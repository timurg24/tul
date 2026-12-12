#include "tul/VarOps.hpp"
#include <stdexcept>

// global defines
std::map<std::string, std::string> tul::vars;

/// @brief Checks if a variable exists
/// @param name Name
/// @return True or False 
bool tul::CheckVariable(const std::string &name)
{
    return vars.count(name) > 0;
}

/// @brief Returns the value assigned to a variable
/// @param name Name
/// @return Value (modifiable)
std::string& tul::GetVariable(const std::string &name)
{
    return vars.at(name);
}

void tul::UpdateVariable(const std::string &name, const std::string &value)
{
    vars[name] = value;
} 
