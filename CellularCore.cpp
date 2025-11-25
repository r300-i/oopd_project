#include "CellularCore.h"
#include <cmath>

// Constructor with template-based validation
CellularCore::CellularCore(long long capacity, double overheadPercent)
{
    capacityMessages_ = ensurePositive(capacity, "Core capacity");

    if (overheadPercent < 0.0) {
        throw SimulationError("Overhead percent must be >= 0");
    }

    overheadPercentPer100_ = overheadPercent;
}

long long CellularCore::capacityMessages() const {
    return capacityMessages_;
}

// Overhead factor (1 + overhead%)
double CellularCore::overheadFactor() const {
    return 1.0 + (overheadPercentPer100_ / 100.0);
}

// Core-limited users = total capacity / messages-per-user
long long CellularCore::coreLimitedUsers(long long effectiveMessagesPerUser) const
{
    if (effectiveMessagesPerUser <= 0) {
        throw SimulationError("Effective messages per user must be > 0");
    }

    return capacityMessages_ / effectiveMessagesPerUser;
}
