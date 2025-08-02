#include "AP.h"

AP::AP() : local_ip(192, 168, 1, 1),
           gateway(192, 168, 1, 1),
           subnet(255, 255, 255, 0) {
}
void AP::beginAP() {
    WiFi.softAP(ssid, pass);
    WiFi.softAPConfig(local_ip, gateway, subnet);
    delay(100);
}
