#pragma once
#include <string>
#include <unordered_map>
#include "models.h"

extern std::unordered_map<std::string, Room> activeRooms;

void initDummyRoom();
void enqueueRequest(GameRequest req);
void startWorkerThread();