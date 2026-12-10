#include <iostream>
#include <queue>
#include <mutex>
#include <thread>
#include <chrono>
#include "matchmaking.h"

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

    activeRooms["TEST1"] = r;
    std::cout << "Dummy room TEST1 ready with 2 tanks.\n";
}


void enqueueRequest(GameRequest req) {
    queueMutex.lock();
    requestQueue.push(req);
    queueMutex.unlock();
}

void processRequest(GameRequest req) {
    std::cout << "[WORKER] Room: " << req.room_code
              << " | User: " << req.user_id
              << " | Angle: " << req.angle
              << " | Power: " << req.power << "\n";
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