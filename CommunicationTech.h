#ifndef COMMUNICATIONTECH_H
#define COMMUNICATIONTECH_H

#include <string>

class CommunicationTech {
public:
    virtual ~CommunicationTech() = default;

    // Pure virtual interface — implemented in CommunicationTech.cpp
    virtual std::string name() const = 0;
    virtual int totalBandwidthKHz() const = 0;
    virtual int channelBandwidthKHz() const = 0;
    virtual int usersPerChannel() const = 0;
    virtual int messagesPerUserBase() const = 0;
    virtual int maxAntennas() const { return 1; }
};

// ------------ 2G ------------
class TwoG : public CommunicationTech {
public:
    std::string name() const override;
    int totalBandwidthKHz() const override;
    int channelBandwidthKHz() const override;
    int usersPerChannel() const override;
    int messagesPerUserBase() const override;
    int maxAntennas() const override;
};

// ------------ 3G ------------
class ThreeG : public CommunicationTech {
public:
    std::string name() const override;
    int totalBandwidthKHz() const override;
    int channelBandwidthKHz() const override;
    int usersPerChannel() const override;
    int messagesPerUserBase() const override;
    int maxAntennas() const override;
};

// ------------ 4G ------------
class FourG : public CommunicationTech {
public:
    std::string name() const override;
    int totalBandwidthKHz() const override;
    int channelBandwidthKHz() const override;
    int usersPerChannel() const override;
    int messagesPerUserBase() const override;
    int maxAntennas() const override;
};

// ------------ 5G ------------
class FiveG : public CommunicationTech {
public:
    std::string name() const override;
    int totalBandwidthKHz() const override;
    int channelBandwidthKHz() const override;
    int usersPerChannel() const override;
    int messagesPerUserBase() const override;
    int maxAntennas() const override;
};

#endif // COMMUNICATIONTECH_H
