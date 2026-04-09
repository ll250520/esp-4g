#include "eg800_at_modem.h"
#include <esp_log.h>
#include <esp_err.h>
#include <cassert>
#include <sstream>
#include <iomanip>
#include <cstring>
#include "eg800_ssl.h"
#include "eg800_tcp.h"
#include "eg800_udp.h"
#include "eg800_mqtt.h"
#include "eg800_gnss.h"
#include "http_client.h"
#include "web_socket.h"

#define TAG "Eg800AtModem"


Eg800AtModem::Eg800AtModem(std::shared_ptr<AtUart> at_uart) : AtModem(at_uart) {
    // 子类特定的初始化在这里
    // ATE0 关闭 echo
    at_uart_->SendCommand("ATE0");
    // 设置 URC 端口为 UART1
    at_uart_->SendCommand("AT+QURCCFG=\"urcport\",\"uart1\"");
}

void Eg800AtModem::HandleUrc(const std::string& command, const std::vector<AtArgumentValue>& arguments) {
    // Handle Common URC
    AtModem::HandleUrc(command, arguments);
}

bool Eg800AtModem::SetSleepMode(bool enable, int delay_seconds) {
    if (enable) {
        if (delay_seconds > 0) {
            at_uart_->SendCommand("AT+QSCLKEX=1," + std::to_string(delay_seconds) + ",30");
        }
        return at_uart_->SendCommand("AT+QSCLK=1");
    } else {
        return at_uart_->SendCommand("AT+QSCLK=0");
    }
}

std::unique_ptr<Http> Eg800AtModem::CreateHttp(int connect_id) {
    assert(connect_id >= 0);
    return std::make_unique<HttpClient>(this, connect_id);
}

std::unique_ptr<Tcp> Eg800AtModem::CreateTcp(int connect_id) {
    assert(connect_id >= 0);
    return std::make_unique<Eg800Tcp>(at_uart_, connect_id);
}

std::unique_ptr<Tcp> Eg800AtModem::CreateSsl(int connect_id) {
    assert(connect_id >= 0);
    return std::make_unique<Eg800Ssl>(at_uart_, connect_id);
}

std::unique_ptr<Udp> Eg800AtModem::CreateUdp(int connect_id) {
    assert(connect_id >= 0);
    return std::make_unique<Eg800Udp>(at_uart_, connect_id);
}

std::unique_ptr<Mqtt> Eg800AtModem::CreateMqtt(int connect_id) {
    assert(connect_id >= 0);
    return std::make_unique<Eg800Mqtt>(at_uart_, connect_id);
}

std::unique_ptr<WebSocket> Eg800AtModem::CreateWebSocket(int connect_id) {
    assert(connect_id >= 0);
    return std::make_unique<WebSocket>(this, connect_id);
}

std::unique_ptr<Gnss> Eg800AtModem::CreateGnss() {
    return std::make_unique<Eg800Gnss>(at_uart_);
}