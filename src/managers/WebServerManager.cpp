#include "WebServerManager.h"
#include "../web/html_pages.h"

WebServerManager::WebServerManager(CommandHandler& commandHandler, StateManager& stateManager)
    : commandHandler(commandHandler),
      stateManager(stateManager),
      server(80),  // HTTP port 80
      apStarted(false) {
}

bool WebServerManager::begin() {
    Serial.println(F("=== Initializing Web Server ==="));

    if (!initWiFiAP()) {
        Serial.println(F("Failed to start WiFi AP"));
        return false;
    }

    setupRoutes();

    server.begin();
    Serial.println(F("Web server started"));
    Serial.println(String(Secrets::WIFI_AP_SSID) + String(Secrets::WIFI_AP_PASSWORD) + getAPIP());

    return true;
}

void WebServerManager::loop() {
    server.handleClient();
}

String WebServerManager::getAPIP() const {
    return WiFi.softAPIP().toString();
}

bool WebServerManager::isAPActive() const {
    return apStarted;
}

bool WebServerManager::initWiFiAP() {
    WiFi.disconnect();
    WiFi.mode(WIFI_AP);

    bool success = WiFi.softAP(
        Secrets::WIFI_AP_SSID,
        Secrets::WIFI_AP_PASSWORD,
        Config::WIFI_AP_CHANNEL,
        false,
        Config::WIFI_MAX_CONNECTIONS
    );

    if (!success) {
        return false;
    }

    delay(100);

    apStarted = WiFi.softAPgetStationNum() >= 0; 
    return apStarted;
}

void WebServerManager::setupRoutes() {
    server.on("/", HTTP_GET, [this]() {
        this->handleRoot();
    });

    server.on("/api/command", HTTP_POST, [this]() {
        this->handleCommand();
    });

    server.on("/api/status", HTTP_GET, [this]() {
        this->handleStatus();
    });

    server.onNotFound([this]() {
        this->handleNotFound();
    });
}

void WebServerManager::handleRoot() {
    server.send_P(200, "text/html", INDEX_HTML);
}

void WebServerManager::handleCommand() {
    if (!server.hasArg("cmd")) {
        server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Missing cmd parameter\"}");
        return;
    }

    String command = server.arg("cmd");
    command.trim();

    if (command.length() == 0) {
        server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Empty command\"}");
        return;
    }

    Serial.print(F("Web command: "));
    Serial.println(command);

    bool success = commandHandler.processCommand(command);

    if (success) {
        String response = "{\"status\":\"ok\",\"command\":\"" + command + "\"}";
        server.send(200, "application/json", response);
    } else {
        String response = "{\"status\":\"error\",\"message\":\"Command failed\",\"command\":\"" + command + "\"}";
        server.send(200, "application/json", response);
    }
}

void WebServerManager::handleStatus() {
    String json = "{";
    json += "\"mode\":\"" + getModeString() + "\",";
    json += "\"uptime\":\"" + getUptimeString() + "\",";
    json += "\"ip\":\"" + getAPIP() + "\",";
    json += "\"clients\":" + String(WiFi.softAPgetStationNum());
    json += "}";

    server.send(200, "application/json", json);
}

void WebServerManager::handleNotFound() {
    String message = "404 Not Found\n\n";
    message += "URI: " + server.uri() + "\n";
    message += "Method: " + String((server.method() == HTTP_GET) ? "GET" : "POST") + "\n";

    server.send(404, "text/plain", message);
}

String WebServerManager::getModeString() const {
    switch (stateManager.getCurrentMode()) {
        case StateManager::MODE_NORMAL:
            return "Normal";
        case StateManager::MODE_CALIBRATION:
            return "Calibration";
        case StateManager::MODE_DEMO:
            return "Demo";
        default:
            return "Unknown";
    }
}

String WebServerManager::getUptimeString() const {
    unsigned long uptimeMs = millis();
    unsigned long seconds = uptimeMs / 1000;
    unsigned long minutes = seconds / 60;
    unsigned long hours = minutes / 60;

    seconds = seconds % 60;
    minutes = minutes % 60;

    char buffer[12];
    sprintf(buffer, "%02lu:%02lu:%02lu", hours, minutes, seconds);
    return String(buffer);
}
