/**
 * @file esp32cam_stream.ino
 * @brief SteerLink V5 ESP32-CAM (AI-Thinker) MJPEG Wi-Fi AP streaming firmware.
 *
 * Streams low-latency VGA/QVGA MJPEG on http://192.168.4.1/stream
 * Separate from the vehicle control link so video never stalls steering.
 */

#include "esp_camera.h"
#include "esp_http_server.h"
#include <WiFi.h>

// ─── Wi-Fi SoftAP Config ──────────────────────────────────────────────────────
static const char *AP_SSID = "SteerLink-CAM";
static const char *AP_PASS = "steerlink123";
static const int   AP_CH   = 6;

// ─── AI-Thinker ESP32-CAM Pinout ──────────────────────────────────────────────
#define PWDN_GPIO_NUM   32
#define RESET_GPIO_NUM  -1
#define XCLK_GPIO_NUM    0
#define SIOD_GPIO_NUM   26
#define SIOC_GPIO_NUM   27
#define Y9_GPIO_NUM     35
#define Y8_GPIO_NUM     34
#define Y7_GPIO_NUM     39
#define Y6_GPIO_NUM     36
#define Y5_GPIO_NUM     21
#define Y4_GPIO_NUM     19
#define Y3_GPIO_NUM     18
#define Y2_GPIO_NUM      5
#define VSYNC_GPIO_NUM  25
#define HREF_GPIO_NUM   23
#define PCLK_GPIO_NUM   22
#define FLASH_LED_PIN    4

static const char *STREAM_CONTENT_TYPE = "multipart/x-mixed-replace;boundary=steerlinkframe";
static const char *STREAM_BOUNDARY     = "\r\n--steerlinkframe\r\n";
static const char *STREAM_PART         = "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

static httpd_handle_t g_httpd = nullptr;

static esp_err_t stream_handler(httpd_req_t *req) {
    esp_err_t res = httpd_resp_set_type(req, STREAM_CONTENT_TYPE);
    if (res != ESP_OK) return res;

    httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");

    char part_buf[64];
    while (true) {
        camera_fb_t *fb = esp_camera_fb_get();
        if (!fb) {
            return ESP_FAIL;
        }

        const size_t hlen = static_cast<size_t>(
            snprintf(part_buf, sizeof(part_buf), STREAM_PART, static_cast<unsigned>(fb->len))
        );
        res = httpd_resp_send_chunk(req, STREAM_BOUNDARY, strlen(STREAM_BOUNDARY));
        if (res == ESP_OK) res = httpd_resp_send_chunk(req, part_buf, hlen);
        if (res == ESP_OK) res = httpd_resp_send_chunk(req, reinterpret_cast<const char *>(fb->buf), fb->len);

        esp_camera_fb_return(fb);
        if (res != ESP_OK) break;
    }
    return res;
}

static esp_err_t index_handler(httpd_req_t *req) {
    static const char *html =
        "<!doctype html><html><head><title>SteerLink CAM</title>"
        "<style>body{margin:0;background:#111;display:grid;place-items:center;height:100vh}"
        "img{max-width:100vw;max-height:100vh;border:2px solid #333}</style></head>"
        "<body><img src='/stream' alt='SteerLink Live'></body></html>";
    httpd_resp_set_type(req, "text/html");
    return httpd_resp_send(req, html, strlen(html));
}

static void startCameraServer() {
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.server_port = 80;

    httpd_uri_t index_uri  = { "/",       HTTP_GET, index_handler,  nullptr };
    httpd_uri_t stream_uri = { "/stream", HTTP_GET, stream_handler, nullptr };

    if (httpd_start(&g_httpd, &config) == ESP_OK) {
        httpd_register_uri_handler(g_httpd, &index_uri);
        httpd_register_uri_handler(g_httpd, &stream_uri);
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(FLASH_LED_PIN, OUTPUT);
    digitalWrite(FLASH_LED_PIN, LOW);

    camera_config_t cfg = {};
    cfg.ledc_channel = LEDC_CHANNEL_0;
    cfg.ledc_timer   = LEDC_TIMER_0;
    cfg.pin_d0       = Y2_GPIO_NUM;
    cfg.pin_d1       = Y3_GPIO_NUM;
    cfg.pin_d2       = Y4_GPIO_NUM;
    cfg.pin_d3       = Y5_GPIO_NUM;
    cfg.pin_d4       = Y6_GPIO_NUM;
    cfg.pin_d5       = Y7_GPIO_NUM;
    cfg.pin_d6       = Y8_GPIO_NUM;
    cfg.pin_d7       = Y9_GPIO_NUM;
    cfg.pin_xclk     = XCLK_GPIO_NUM;
    cfg.pin_pclk     = PCLK_GPIO_NUM;
    cfg.pin_vsync    = VSYNC_GPIO_NUM;
    cfg.pin_href     = HREF_GPIO_NUM;
    cfg.pin_sccb_sda = SIOD_GPIO_NUM;
    cfg.pin_sccb_scl = SIOC_GPIO_NUM;
    cfg.pin_pwdn     = PWDN_GPIO_NUM;
    cfg.pin_reset    = RESET_GPIO_NUM;
    cfg.xclk_freq_hz = 20000000;
    cfg.pixel_format = PIXFORMAT_JPEG;
    cfg.frame_size   = psramFound() ? FRAMESIZE_VGA : FRAMESIZE_QVGA;
    cfg.jpeg_quality = 14;
    cfg.fb_count     = psramFound() ? 2 : 1;

    if (esp_camera_init(&cfg) != ESP_OK) {
        Serial.println("[ERR] Camera init failed");
        return;
    }

    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS, AP_CH, 0, 2);
    Serial.printf("[OK] SteerLink-CAM AP ready: http://%s/stream\n",
                  WiFi.softAPIP().toString().c_str());

    startCameraServer();
}

void loop() {
    delay(1000);
}
