#ifndef CELLTOWER_H
#define CELLTOWER_H

#include <vector>
#include <string>
#include <memory>
#include "CommunicationTech.h"
#include "CellularCore.h"
#include "TemplateUtilities.h"

class CellTower {
private:
    std::unique_ptr<CommunicationTech> tech_;   // polymorphic tech
    CellularCore* core_;                        // external core shared

public:
    // Constructor
    CellTower(CommunicationTech* tech, CellularCore* core);

    // Capacity computations
    long long channels() const;
    long long rfUserCapacity() const;
    long long effectiveMsgsPerUser(double dataRatioFor2G = 0.6) const;
    long long coreLimitedUsersPerCore(double dataRatioFor2G = 0.6) const;
    long long overallSupportedUsers(long long requestedUsers,
                                    double dataRatioFor2G = 0.6) const;

    // Threaded channel allocation
    std::vector<std::vector<std::string>>
    allChannels(long long requestedUsers, double dataRatioFor2G = 0.6) const;

    // Printing functions
    void printAllChannels(long long requestedUsers,
                          double dataRatioFor2G = 0.6) const;

    void printReport(long long requestedUsers,
                     double dataRatioFor2G = 0.6) const;
};

#endif // CELLTOWER_H

