#include "physics.h"
#include <cmath>
#include <stack>
#include <unordered_map>

std::unordered_map<uint32_t, std::stack<AimState>> undo_stacks;

void save_aim_for_undo(uint32_t user_id, AimState old_aim) {

    undo_stacks[user_id].push(old_aim);

}

bool undo_aim(uint32_t user_id,AimState & out_aim){

    if(undo_stacks[user_id].empty()){
         return true;
    }

     out_aim=undo_stacks[user_id].top();
     undo_stacks[user_id].pop();
     
     return true;
}

shot_result fire_shot(Room& room, int shooter_index){

    shot_result result;

    Tank & shooter= room.players[shooter_index];

    float angle_deg=(float)shooter.current_aim.angle;

    float power=(float)shooter.current_aim.power;

    int weaponid=shooter.current_aim.weapon_id;


    if (weaponid == 1) {

        result.radius = 45;
        result.damage = 45;

    } 
    else {

        result.radius = 20;
        result.damage = 20;
    }
    float rad=angle_deg* 3.14/180.0;

   float x=(float)shooter.x;

   float y=(float)shooter.y;

    float vx = power * std::cos(rad) * 0.8f;
    float vy = -power * std::sin(rad) * 0.8f;


    float gravity=9.8f;
    float dt=0.1f;

    for(int step=0;step<1000;step++){

         x = x + vx * dt;

        y = y + vy * dt;

        vx=vx+(room.wind*0.2f)*dt;
        vy=vy+gravity*dt;

        int ix=(int)x;
        int iy=(int)y;

         if (ix < 0 || ix >= GRID_WIDTH || iy >= GRID_HEIGHT) {
            result.hitx = ix;

            result.hity = iy;
            break;
        }

        if (iy < 0) {

            continue;
        }

         if (room.terrain[iy][ix] == 1) {

            result.hitx = ix;

            result.hity = iy;

            result.hit_something = true;
            break;
        }


    }

     if (result.hit_something) {

        for (int i = 0; i < (int)room.players.size(); i++) {

            if (!room.players[i].is_alive) {

                continue;
            }
            int dx = room.players[i].x - result.hitx;

            int dy = room.players[i].y - result.hity;

            if (dx * dx + dy * dy <= result.radius * result.radius) {

                room.players[i].health -= result.damage;

                shooter.damage_dealt += result.damage;

                if (room.players[i].health <= 0) {

                    room.players[i].health = 0;
                    
                    room.players[i].is_alive = false;
                }
            }
        }
    }

    return result;

}