#include "CellTower.h"
#include "basicIO.h"
#include <sstream>
#include <thread>
#include <iomanip>
#include <algorithm>
#include <cmath>

// Constructor
CellTower::CellTower(CommunicationTech* tech, CellularCore* core)
    : tech_(tech), core_(core)
{
    if (!tech_ || !core_) {
        throw SimulationError("Invalid tech or core pointer");
    }
}

long long CellTower::channels() const {
    int tbw = tech_->totalBandwidthKHz();
    int cbw = ensurePositive(tech_->channelBandwidthKHz(), "Channel bandwidth");
    return tbw / cbw;
}

long long CellTower::rfUserCapacity() const {
    long long ch = channels();
    long long upc = tech_->usersPerChannel();
    long long ants = tech_->maxAntennas();
    return ch * upc * std::max(1LL, ants);
}

long long CellTower::effectiveMsgsPerUser(double dataRatioFor2G) const {
    int base = tech_->messagesPerUserBase();
    double baseMsgs = 0;

    if (base > 0) {
        baseMsgs = base;
    } else {
        // 2G uses service mix
        baseMsgs = dataRatioFor2G * 5.0 + (1.0 - dataRatioFor2G) * 15.0;
    }

    double eff = baseMsgs * core_->overheadFactor();
    return (long long) std::ceil(eff);
}

long long CellTower::coreLimitedUsersPerCore(double dataRatioFor2G) const {
    long long eff = effectiveMsgsPerUser(dataRatioFor2G);
    return core_->coreLimitedUsers(eff);
}

long long CellTower::overallSupportedUsers(long long requestedUsers,
                                           double dataRatioFor2G) const
{
    long long rfCap = rfUserCapacity();
    long long coreCap = coreLimitedUsersPerCore(dataRatioFor2G);
    return std::min(requestedUsers, std::min(rfCap, coreCap));
}

// ---------------- THREADING SECTION ----------------

std::vector<std::vector<std::string>>
CellTower::allChannels(long long requestedUsers, double dataRatioFor2G) const
{
    std::vector<std::vector<std::string>> result;

    long long allowed = overallSupportedUsers(requestedUsers, dataRatioFor2G);
    long long perChannel = (long long) tech_->usersPerChannel()
                         * std::max(1, tech_->maxAntennas());
    long long totalChannels = channels();

    if (allowed <= 0 || perChannel <= 0 || totalChannels <= 0)
        return result;

    result.resize((size_t) totalChannels);

    unsigned int hw = std::thread::hardware_concurrency();
    if (hw == 0) hw = 2;

    unsigned int maxThreads = std::min((unsigned int) totalChannels, hw);
    maxThreads = std::min(maxThreads, 4u);

    auto worker = [&](long long startIdx, long long endIdx) {
        for (long long idx = startIdx; idx < endIdx; ++idx) {
            long long startUID = idx * perChannel + 1;
            if (startUID > allowed) continue;

            long long endUID = std::min(allowed, startUID + perChannel - 1);

            std::vector<std::string> local;
            for (long long uid = startUID; uid <= endUID; ++uid)
                local.push_back("U" + std::to_string(uid));

            result[(size_t)idx] = std::move(local);
        }
    };

    std::vector<std::thread> threads;
    long long perThread = totalChannels / maxThreads;
    long long rem = totalChannels % maxThreads;
    long long cur = 0;

    for (unsigned int t = 0; t < maxThreads; t++) {
        long long chunk = perThread + (t < rem ? 1 : 0);
        long long startIdx = cur;
        long long endIdx = cur + chunk;
        threads.emplace_back(worker, startIdx, endIdx);
        cur = endIdx;
    }

    for (auto& th : threads)
        if (th.joinable()) th.join();

    return result;
}

// ---------------- PRINTING ----------------

void CellTower::printAllChannels(long long requestedUsers, double dataRatioFor2G) const
{
    auto channelsVec = allChannels(requestedUsers, dataRatioFor2G);

    std::ostringstream ss;
    ss << "Channel Distribution:\n";

    for (size_t i = 0; i < channelsVec.size(); i++) {
        ss << " Channel " << (i + 1) << " (" << channelsVec[i].size() << "): ";
        for (size_t j = 0; j < channelsVec[i].size(); j++) {
            ss << channelsVec[i][j];
            if (j + 1 < channelsVec[i].size()) ss << ", ";
        }
        ss << "\n";
    }
    ss << "\n";

    io.outputstring(ss.str().c_str());
}

void CellTower::printReport(long long requestedUsers, double dataRatioFor2G) const
{
    long long ch = channels();
    long long rf = rfUserCapacity();
    long long eff = effectiveMsgsPerUser(dataRatioFor2G);
    long long coreCap = coreLimitedUsersPerCore(dataRatioFor2G);
    long long overall = overallSupportedUsers(requestedUsers, dataRatioFor2G);

    std::ostringstream ss;
    ss << "----------- " << tech_->name() << " -----------\n\n";

    ss << "Inputs:\n"
       << "  Requested Users        : " << requestedUsers << "\n"
       << "  Bandwidth (kHz)        : " << tech_->totalBandwidthKHz() << "\n"
       << "  Channel Size (kHz)     : " << tech_->channelBandwidthKHz() << "\n"
       << "  Users/Channel          : " << tech_->usersPerChannel() << "\n"
       << "  Antennas (MIMO)        : " << tech_->maxAntennas() << "\n"
       << "  Core Capacity (msgs)   : " << core_->capacityMessages() << "\n\n";

    ss << "Computed:\n"
       << "  Channels               : " << ch << "\n"
       << "  RF User Capacity       : " << rf << "\n"
       << "  Effective Msgs/User    : " << eff << "\n"
       << "  Core-Limited Users     : " << coreCap << "\n"
       << "  Overall Supported      : " << overall << "\n\n";

    io.outputstring(ss.str().c_str());

    printAllChannels(requestedUsers, dataRatioFor2G);
}
