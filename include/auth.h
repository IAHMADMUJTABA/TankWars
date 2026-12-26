#pragma once
#include "models.h"
#include <unordered_map>
#include <deque>
#include <string>
#include <cstdint>
using namespace std;
extern unordered_map<string, Usr_rec> usr_map;
extern unordered_map<string, uint32_t> sess_map;
extern unordered_map<uint32_t, deque<long long>> req_q_map;
void hash_pas(const string& pass_str, uint32_t slt_val, uint8_t hsh_out[16]);
bool auth_strt(const string& use_path);
bool usr_register(const string& usr_pth, const string& usr_nm, const string& pass_str, uint32_t& id_out);
bool login_usr(const string& usr_nm, const string& pass_str, string& tok_out, Usr_rec& usr_out);
bool chk_rtLimit(uint32_t uid_val);
bool upd_winner(const string& usr_pth, uint32_t win_id);
bool upd_loser(const string& usr_pth, uint32_t los_id);