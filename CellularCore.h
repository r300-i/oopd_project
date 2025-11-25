#ifndef CELLULARCORE_H
#define CELLULARCORE_H

#include <string>
#include "TemplateUtilities.h"   // for template + SimulationError

class CellularCore {
private:
    long long capacityMessages_;      // max message capacity of core
    double overheadPercentPer100_;    // overhead per 100 messages

public:
    // Constructor
    CellularCore(long long capacity = 100000, double overheadPercent = 20.0);

    // Getters
    long long capacityMessages() const;
    double overheadFactor() const;

    // Computes number of users core can support
    long long coreLimitedUsers(long long effectiveMessagesPerUser) const;
};

#endif // CELLULARCORE_H
