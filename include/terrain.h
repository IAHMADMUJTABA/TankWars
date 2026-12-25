#pragma once
#include "models.h"

void generate_terrain(Room & room);

void make_crater(Room & room,int hitx,int hity,int radius);

int collapse_floating_land(Room &room);
