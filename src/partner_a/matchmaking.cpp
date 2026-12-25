#include <iostream>
#include <queue>
#include <mutex>
#include <thread>
#include <chrono>
#include "matchmaking.h"
#include "terrain.h"
#include "physics.h"

std::unordered_map<std::string, Room> activeRooms;

std::queue<GameRequest> requestQueue;
std::mutex queueMutex;

void initDummyRoom() {
    Room r;
    r.code = "TEST1";
    r.name = "Test Arena";
    r.is_public = true;
    r.is_started = true;
    r.terrain_seed = 42;
    r.wind = 2;
    r.current_turn = 0;

    Tank t1;
    t1.user_id = 101;
    t1.name = "Ahmed";
    t1.x = 60;
    t1.y = 100;
    t1.health = 100;

    Tank t2;
    t2.user_id = 102;
    t2.name = "Jamal";
    t2.x = 320;
    t2.y = 100;
    t2.health = 100;

    r.players.push_back(t1);
    r.players.push_back(t2);

    generate_terrain(r);

    activeRooms["TEST1"] = r;

    std::cout << "Dummy room TEST1 ready with 2 tanks.\n";
}


void enqueueRequest(GameRequest req) {
    queueMutex.lock();
    requestQueue.push(req);
    queueMutex.unlock();
}
int findPlayerIndex(Room& room, uint32_t userId) {

    for (int i = 0; i < (int)room.players.size(); i++) {

        if (room.players[i].user_id == userId) {
            return i;
        }
    }
    return -1;
}


void nextTurn(Room& room) {

    int total = (int)room.players.size();
    if (total == 0) return;

    for (int i = 1; i <= total; i++) {
        int nextIdx = (room.current_turn + i) % total;
        if (room.players[nextIdx].is_alive) {
            room.current_turn = nextIdx;
            std::cout << "[TURN] : " << room.players[nextIdx].name << "\n";
            return;
        }
    }
}
void processRequest(GameRequest req) {

  if (activeRooms.find(req.room_code) == activeRooms.end()) {

        std::cout << "[ERROR] Room not found: " << req.room_code << "\n";
        return;
    }

    Room& room = activeRooms[req.room_code];
    int pIdx = findPlayerIndex(room, req.user_id);
    if (pIdx == -1) {
        std::cout << "[ERROR] Player not found: " << req.user_id << "\n";
        return;
    }

    Tank& player = room.players[pIdx];

    if (req.type == RequestType::AIM) {
        save_aim_for_undo(player.user_id, player.current_aim);

        player.current_aim.angle = req.angle;
        player.current_aim.power = req.power;

        player.current_aim.weapon_id = req.weapon_id;

        std::cout << "[AIM] " << player.name << " -> Angle: " << req.angle   << ", Power: " << req.power << "\n";
    }
    else if (req.type == RequestType::UNDO) {

        AimState prevaim;

        if (undo_aim(player.user_id, prevaim)) {

            player.current_aim =prevaim;

            std::cout << "[UNDO] " << player.name << " restored -> Angle: "
                      << prevaim.angle << ", Power: " << prevaim.power << "\n";
        } 
        else {
            std::cout << "[UNDO] " << player.name << " ke paas koi purana aim nahi hai.\n";
        }
    }
    else if (req.type == RequestType::FIRE) {

        player.current_aim.angle = req.angle;

        player.current_aim.power = req.power;

        player.current_aim.weapon_id = req.weapon_id;

        shot_result res = fire_shot(room, pIdx);

        std::cout << "[FIRE] " << player.name << " hit (" << res.hitx << ", " << res.hity << ")\n";

        if (res.hit_something) {

            make_crater(room, res.hitx, res.hity, res.radius);

            int fallen = collapse_floating_land(room);

            std::cout << "[TERRAIN] Crater made (r=" << res.radius << "), Floating pixels fallen: " << fallen << "\n";
        }

        nextTurn(room);
    }
}

void workerLoop() {
    while (true) {

        GameRequest req;

        bool hasRequest = false;

        queueMutex.lock();

        if (!requestQueue.empty()) {

            req = requestQueue.front();
            requestQueue.pop();
            hasRequest = true;
        }
        queueMutex.unlock();

        if (hasRequest) {
            processRequest(req);
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
}

void startWorkerThread() {

    std::thread worker(workerLoop);

    worker.detach();
}