#pragma once

#include <cstdint>
#include <string>
#include <vector>

const int GRID_WIDTH = 400;
const int GRID_HEIGHT = 200;

#pragma pack(push, 1)

struct FileHeader {
    char magic[4];       
    uint32_t version;    
    uint32_t recordSize;
};

struct UserRecord {      
    uint32_t id;
    char username[24];
    char password_hash[16];
    uint32_t wins;
    uint32_t games;
    uint32_t total_damage;
    int32_t rating;
    uint32_t window_start;
};

struct WeaponRecord {    
    char name[16];
    uint16_t damage;
    uint16_t radius;
    uint8_t uses_per_window;
    uint8_t window_turns;
    uint8_t padding[10];
};

struct ShotRecord {      
    uint32_t match_id;
    uint16_t turn;
    uint8_t player_index;
    uint8_t weapon_id;
    int16_t angle;
    int16_t power;
    int16_t hitX;
    int16_t hitY;
    uint32_t time_stamp;
};

struct MatchIndexRecord {
    uint32_t match_id;
    char room_code[6];
    uint32_t winner_id;
    uint32_t terrain_seed;
    uint64_t log_offset;
    uint32_t shot_count;
    uint16_t likes;
};

struct GameConfig {
    int big_bomb_uses_per_window = 1;
    int big_bomb_window_turns = 3;
    int turn_seconds = 30;
    int max_players_per_room = 4;
    int max_rooms = 12;
    int start_health = 100;
    int wind_max = 10;
    float gravity = 9.8f;
    int normal_damage = 20;
    int big_damage = 45;
    int crater_radius_normal = 20;
    int crater_radius_big = 45;
    bool terrain_fallon = true;
    int leaderboard_size = 10;
    int gallery_size = 20;
    bool games_locked = false;
    bool bots_on = true;
    int bot_fill_seconds = 20;
    int bot_force_level = 0;
};

#pragma pack(pop)


struct AimState {
    int angle = 45;
    int power = 50;
    int weapon_id = 0;
};

struct Tank {
    uint32_t user_id = 0;
    std::string name;
    bool is_bot = false;
    int bot_difficulty = 1;
    int x = 0;
    int y = 0;
    int health = 100;
    int damage_dealt = 0;
    bool is_alive = true;
    AimState current_aim;
};

struct Room {
    std::string code;
    std::string name;
    bool is_public = true;
    bool is_started = false;
    uint32_t terrain_seed = 0;
    int wind = 0;
    int current_turn = 0;
    std::vector<Tank> players;
    std::vector<std::vector<uint8_t>> terrain; 
};

enum class RequestType { AIM,    UNDO,  FIRE,   JOIN,  BOT_TURN};

struct GameRequest {
    RequestType type;
    std::string room_code;
    uint32_t user_id = 0;
    int angle = 45;
    int power = 50;
    int weapon_id = 0;
};