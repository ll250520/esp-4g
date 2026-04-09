#ifndef EG800_GNSS_H
#define EG800_GNSS_H
#include "gnss.h"

#include "at_uart.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/event_groups.h>
#include <string>
#include <functional>

class Eg800Gnss : public Gnss{
public:
    Eg800Gnss(std::shared_ptr<AtUart> at_uart);
    ~Eg800Gnss();

    void Open();
    void Close();
    void Config();
    void GetGGA();

private:
    std::shared_ptr<AtUart> at_uart_;
    int error_code_ = 0;
    EventGroupHandle_t event_group_handle_;
    std::string message_payload_;

    std::list<UrcCallback>::iterator urc_callback_it_;
};

#endif