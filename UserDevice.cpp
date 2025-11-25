#include "UserDevice.h"

UserDevice::UserDevice(const std::string &id, const std::string &service)
    : id_(id), service_(service) {}

std::string UserDevice::id() const {
    return id_;
}

std::string UserDevice::service() const {
    return service_;
}

int UserDevice::messageCount() const {
    if (service_ == "VOICE") return 15;
    if (service_ == "DATA") return 5;
    return 10;
}
