#define _WIN32_WINNT 0x0A00
#include <iostream>
#include "httplib.h"
#include "models.h"
#include "matchmaking.h"

GameRequest make_request(const httplib::Request& req, RequestType type) {
    GameRequest g;
    g.type = type;
    g.room_code = "TEST1";
    g.user_id = 101;
    g.angle = 45;
    g.power = 70;
    g.weapon_id = 0;

    if (req.has_param("room"))   g.room_code = req.get_param_value("room");

    if (req.has_param("user"))   g.user_id   = std::stoi(req.get_param_value("user"));

    if (req.has_param("angle"))  g.angle     = std::stoi(req.get_param_value("angle"));

    if (req.has_param("power"))  g.power     = std::stoi(req.get_param_value("power"));

    if (req.has_param("weapon")) g.weapon_id = std::stoi(req.get_param_value("weapon"));

    return g;
}

void handle_health(const httplib::Request& req, httplib::Response& res) {

    res.set_content("{\"status\":\"ok\",\"server\":\"TankWars\"}", "application/json");
}

void handle_aim(const httplib::Request& req, httplib::Response& res) {

    GameRequest g = make_request(req, RequestType::AIM);

    enqueueRequest(g);

    res.set_content("{\"aim\":\"queued\"}", "application/json");
}

void handle_undo(const httplib::Request& req, httplib::Response& res) {
    GameRequest g = make_request(req, RequestType::UNDO);

    enqueueRequest(g);
    
    res.set_content("{\"undo\":\"queued\"}", "application/json");
}

void handle_fire(const httplib::Request& req, httplib::Response& res) {

    GameRequest g = make_request(req, RequestType::FIRE);

    enqueueRequest(g);

    res.set_content("{\"fire\":\"queued\"}", "application/json");
}

void handle_room_state(const httplib::Request& req, httplib::Response& res) {
    std::string room_code = "TEST1";

    if (req.has_param("room")) {

        room_code = req.get_param_value("room");
    }

    if (activeRooms.find(room_code) == activeRooms.end()) {

        res.set_content("Room not found", "text/plain");
        return;
    }

    Room& room = activeRooms[room_code];

    std::string output = "Room: " + room.code + " | Turn: " + std::to_string(room.current_turn) + "\n";

    for (int i = 0; i < (int)room.players.size(); i++) {

        Tank& tank = room.players[i];

        output += tank.name + " | HP: " + std::to_string(tank.health) + " | Angle: " + std::to_string(tank.current_aim.angle)    + " | Power: " + std::to_string(tank.current_aim.power) + "\n";
    }
    res.set_content(output, "text/plain");
}

int main() {
    initDummyRoom();
    startWorkerThread();

    httplib::Server svr;

    svr.set_default_headers({{"Access-Control-Allow-Origin", "*"}});

    svr.Get("/health", handle_health);
    svr.Post("/aim", handle_aim);

    svr.Post("/undo", handle_undo);
    svr.Post("/fire", handle_fire);

    svr.Get("/room/state", handle_room_state);

    std::cout << "Server running at http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);

    return 0;
}