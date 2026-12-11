#pragma once
#include <fstream>
#include <cstring>
#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>
#include <filesystem>
using namespace std;
#pragma pack(push, 1)
struct File_hdr
{
    char magic[4];
    uint32_t version;
    uint32_t rcrd_sz;
};
struct Wpn_rec
{
    uint32_t w_id;
    uint32_t dmg_pt;
    uint32_t rad_sz;
    uint32_t use_lm;
    char w_nm[12];
    uint16_t heal;
    uint8_t win_trn;
    uint8_t pad;
};
struct Game_cfg
{
    float grv_val;
    int st_hp;
    int trn_sc;
    int bt_cnt;
    uint16_t wnd_max;
    uint16_t bt_fill;
    uint16_t max_pl;
    uint16_t max_rm;
    uint8_t bomb_x;
    uint8_t bomb_y;
    uint8_t fall_on;
    uint8_t bots_on;
    uint8_t bot_lvl;
    uint8_t game_lock;
};

struct Usr_rec
{
    uint32_t u_id;
    char u_nm[24];
    uint16_t win_ct;
    uint16_t los_ct;
    uint32_t salt;
    uint8_t pw_hash[16];
    uint16_t rating;
    uint16_t flags;
    uint32_t dmg_tot;
    uint32_t win_start;
};
struct Shot_rec
{
    uint32_t m_id;
    uint16_t trn_no;
    uint8_t sh_id;
    uint8_t w_id;
    uint16_t hit_x;
    uint16_t hit_y;
    uint16_t ang;
    uint16_t pwr;
    uint32_t tm_ms;
};
struct Match_rec
{
    uint32_t m_id;
    char room_cd[6];
    uint32_t win_id;
    uint32_t seed;
    uint64_t st_idx;
    uint32_t sh_cnt;
    uint16_t likes;
};
#pragma pack(pop)
static_assert(sizeof(File_hdr) == 12, "File_hdr must be 12 bytes");
static_assert(sizeof(Usr_rec) == 64, "Usr_rec must be 64 bytes");
static_assert(sizeof(Wpn_rec) == 32, "Wpn_rec must be 32 bytes");
static_assert(sizeof(Shot_rec) == 20, "Shot_rec must be 20 bytes");
static_assert(sizeof(Match_rec) == 32, "Match_rec must be 32 bytes");