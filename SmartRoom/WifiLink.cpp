#include "WifiLink.h"
#include <WiFi.h>
#include "Station.h"
WifiLink::WifiLink(const std::string& ssid, const std::string& password)
    : ssid_(ssid), password_(password) {}
void WifiLink::begin() {
  WiFi.softAP(ssid_.c_str(), password_.c_str());
  server_.on("/cmd", [this]() {
    const std::string cmd = server_.arg("c").c_str();
    server_.send(200, "text/plain", station_->handle(cmd).c_str());
  });
  server_.begin();
}
void WifiLink::poll(Station& station) {
  station_ = &station;
  server_.handleClient();
}
