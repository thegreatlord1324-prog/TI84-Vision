#pragma once
#define WIFI_SSID "your-private-wifi"
#define WIFI_PASSWORD "your-wifi-password"
#define SERVER_URL "https://your-public-https-backend.example"
#define SIDECAR_TOKEN "same-random-token-as-server"
static const char SERVER_ROOT_CA[] = R"PEM(
-----BEGIN CERTIFICATE-----
REPLACE_WITH_YOUR_HTTPS_HOST_ROOT_CA
-----END CERTIFICATE-----
)PEM";
