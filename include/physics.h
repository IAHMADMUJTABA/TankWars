#pragma once
#include "models.h"


struct shot_result{

    int hitx=0;
    int hity=0;
    int radius=20;

    int damage=20;

    bool hit_something=false;


};

void save_aim_for_undo(uint32_t user_id,AimState old_aim);

bool undo_aim(uint32_t user_id,AimState &out_aim);

shot_result fire_shot(Room& room, int shooter_index);
