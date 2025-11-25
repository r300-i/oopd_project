#ifndef TEMPLATEUTILITIES_H
#define TEMPLATEUTILITIES_H

#include <stdexcept>
#include <string>

// Custom exception (required by project)
class SimulationError : public std::runtime_error {
public:
    SimulationError(const std::string &msg)
        : std::runtime_error(msg) {}
};

// Template required by project (generic validation)
template<typename T>
T ensurePositive(T value, const char* name) {
    if (value <= 0) {
        throw SimulationError(std::string(name) + " must be > 0");
    }
    return value;
}

#endif // TEMPLATEUTILITIES_H
