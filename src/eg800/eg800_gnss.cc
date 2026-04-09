#include "eg800_gnss.h"
#include <esp_log.h>

#define TAG "Eg800Gnss"

Eg800Gnss::Eg800Gnss(std::shared_ptr<AtUart> at_uart) : at_uart_(at_uart){
    event_group_handle_ = xEventGroupCreate();

    urc_callback_it_ = at_uart_->RegisterUrcCallback([this](const std::string& command, const std::vector<AtArgumentValue>& arguments) {
        if (command == "QGPSGNMEA" && arguments.size() >= 1) {
            ESP_LOGI("Eg800Gnss","收到GPS数据");
        }
    });
}

Eg800Gnss::~Eg800Gnss() {
    at_uart_->UnregisterUrcCallback(urc_callback_it_);
    vEventGroupDelete(event_group_handle_);
}

void Eg800Gnss::Open() {
    at_uart_->SendCommand(std::string("AT+QGPS=1"));
}

void Eg800Gnss::Close() {
    at_uart_->SendCommand(std::string("AT+QGPSEND"));
}

void Eg800Gnss::Config() {
    at_uart_->SendCommand(std::string("AT+QGPSCFG=\"nmeasrc\",1"));
}

void Eg800Gnss::GetGGA() {
    at_uart_->SendCommand(std::string("AT+QGPSGNMEA=\"GGA\""));
}