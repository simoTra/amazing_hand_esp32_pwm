#ifndef WEB_SERVER_MANAGER_H
#define WEB_SERVER_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "CommandHandler.h"
#include "StateManager.h"
#include "../config/Config.h"
#include "../config/Secrets.h"

class WebServerManager {
public:

    WebServerManager(CommandHandler& commandHandler, StateManager& stateManager);
    bool begin();
    void loop();
    String getAPIP() const;
    bool isAPActive() const;

private:
    CommandHandler& commandHandler;
    StateManager& stateManager;
    WebServer server;
    bool apStarted;

    void handleRoot();
    void handleCommand();
    void handleStatus();
    void handleNotFound();

    String getModeString() const;
    String getUptimeString() const;
    void setupRoutes();
    bool initWiFiAP();
};

#endif
