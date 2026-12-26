#pragma once
#include "models.h"
#include <vector>
bool write_Hdr(ofstream& out, uint32_t rcrdS);
bool verifyHeader(ifstream& rd, uint32_t rcd_sz);
bool ensure_fileHdr(const string& file_path, uint32_t rcrd_sz);
bool init_storage();
void put_wpns(const string& wpn_pth);
void write_cfg(const string& cfg_pth);
bool read_user(const string& usr_pth, uint32_t idx, Usr_rec& out_rec);
bool append_usr(const string& usr_pth, const Usr_rec& rec);
bool update_user(const string& usr_pth, uint32_t idx, const Usr_rec& rec);
bool append_shot(const string& sht_pth, const Shot_rec& rec);
bool read_shot(const string& sht_pth, uint32_t idx, Shot_rec& out_rec);
bool append_match(const string& mtc_pth, const Match_rec& rec);
bool read_match(const string& mtc_pth, uint32_t idx, Match_rec& out_rec);
bool read_wpn(const string& wpn_pth, uint32_t idx, Wpn_rec& out_wpn);
bool read_cfg(const string& cfg_pth, Game_cfg& out_cfg);
bool loadAllUsersIntoMemory(const string& usr_pth, unordered_map<string, Usr_rec>& out_map);
bool appendShotToLog(const Shot_rec& shot);
bool saveMatchIndex(const Match_rec& idx);
bool get_match_shots(uint32_t mtc_id, vector<Shot_rec>& out_vec);
extern Game_cfg crnt_cfg;
bool cfg_load(const string& pth);
bool cfg_update(float gv, int wn, int dm, int bt);