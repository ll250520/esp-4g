#ifndef GNSS_H
#define GNSS_H

#include <string>
#include <map>
#include <functional>

class Gnss {
public:
    virtual ~Gnss() = default;

    // 打开GNSS
    virtual void Open() = 0;

    // 关闭GNSS
    virtual void Close() = 0;

    // 
    virtual void Config() = 0;

    // 
    virtual void GetGGA() = 0;
};

#endif // GNSS_H