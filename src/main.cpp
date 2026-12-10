#define _WIN32_WINNT 0x0A00
#include <iostream>
#include "httplib.h"
#include "models.h"
#include "matchmaking.h"

void handleHealth(const httplib::Request& req, httplib::Response& res) {
    res.set_content("{\"status\":\"ok\",\"server\":\"TankWars\"}", "application/json");
}

void handleTestAction(const httplib::Request& req, httplib::Response& res) {
    GameRequest g;
    g.type = RequestType::FIRE;
    g.room_code = "TEST1";
    g.user_id = 101;
    g.angle = 45;
    g.power = 70;

    if (req.has_param("room")) {
        g.room_code = req.get_param_value("room");
    }
    if (req.has_param("user")) {
        g.user_id = std::stoi(req.get_param_value("user"));
    }
    if (req.has_param("angle")) {
        g.angle = std::stoi(req.get_param_value("angle"));
    }
    if (req.has_param("power")) {
        g.power = std::stoi(req.get_param_value("power"));
    }

    enqueueRequest(g);
    res.set_content("{\"queued\":true}", "application/json");
}

int main() {
    initDummyRoom();
    startWorkerThread();

    httplib::Server svr;
    svr.set_default_headers({{"Access-Control-Allow-Origin", "*"}});

    svr.Get("/health", handleHealth);
    svr.Post("/test-action", handleTestAction);

    std::cout << "Server running at http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);

    return 0;
}