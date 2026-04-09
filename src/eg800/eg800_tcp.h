#ifndef EG800_TCP_H
#define EG800_TCP_H

#include "tcp.h"
#include "at_uart.h"

#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>
#include <string>

#define EG800_TCP_CONNECTED BIT0
#define EG800_TCP_DISCONNECTED BIT1
#define EG800_TCP_ERROR BIT2
#define EG800_TCP_SEND_COMPLETE BIT3
#define EG800_TCP_SEND_FAILED BIT4
#define EG800_TCP_INITIALIZED BIT5

#define TCP_CONNECT_TIMEOUT_MS 10000

class Eg800Tcp : public Tcp {
public:
    Eg800Tcp(std::shared_ptr<AtUart> at_uart, int tcp_id);
    ~Eg800Tcp();

    bool Connect(const std::string& host, int port) override;
    void Disconnect() override;
    int Send(const std::string& data) override;
    int GetLastError() override;

private:
    std::shared_ptr<AtUart> at_uart_;
    int tcp_id_;
    bool instance_active_ = false;
    EventGroupHandle_t event_group_handle_;
    std::list<UrcCallback>::iterator urc_callback_it_;
    int last_error_ = 0;
};

#endif // EG800_TCP_H
