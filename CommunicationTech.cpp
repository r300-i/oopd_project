#include "CommunicationTech.h"

// ------------------ TwoG ------------------
std::string TwoG::name() const { return "2G (TDMA)"; }
int TwoG::totalBandwidthKHz() const { return 1000; }
int TwoG::channelBandwidthKHz() const { return 200; }
int TwoG::usersPerChannel() const { return 16; }
int TwoG::messagesPerUserBase() const { return 0; }  // uses mix data/voice
int TwoG::maxAntennas() const { return 1; }

// ------------------ ThreeG ------------------
std::string ThreeG::name() const { return "3G (CDMA)"; }
int ThreeG::totalBandwidthKHz() const { return 1000; }
int ThreeG::channelBandwidthKHz() const { return 200; }
int ThreeG::usersPerChannel() const { return 32; }
int ThreeG::messagesPerUserBase() const { return 10; }
int ThreeG::maxAntennas() const { return 1; }

// ------------------ FourG ------------------
std::string FourG::name() const { return "4G (OFDM)"; }
int FourG::totalBandwidthKHz() const { return 1000; }
int FourG::channelBandwidthKHz() const { return 10; }
int FourG::usersPerChannel() const { return 30; }
int FourG::messagesPerUserBase() const { return 10; }
int FourG::maxAntennas() const { return 4; }   // up to 4x MIMO

// ------------------ FiveG ------------------
std::string FiveG::name() const { return "5G (1800 MHz band)"; }
int FiveG::totalBandwidthKHz() const { return 10000; } // 10 MHz
int FiveG::channelBandwidthKHz() const { return 1000; } // 1 MHz blocks
int FiveG::usersPerChannel() const { return 30; }
int FiveG::messagesPerUserBase() const { return 10; }
int FiveG::maxAntennas() const { return 16; }  // massive MIMO
