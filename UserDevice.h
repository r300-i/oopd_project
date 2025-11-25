#ifndef USERDEVICE_H
#define USERDEVICE_H

#include <string>

class UserDevice {
private:
    std::string id_;
    std::string service_;

public:
    UserDevice(const std::string &id, const std::string &service = "DATA");
    virtual ~UserDevice() = default;

    std::string id() const;
    std::string service() const;
    virtual int messageCount() const;
};

#endif
