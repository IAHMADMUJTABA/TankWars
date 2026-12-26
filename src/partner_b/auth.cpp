#include "../../include/storage.h"
#include "../../include/auth.h"
#include <cstring>
#include <ctime>
unordered_map<string, Usr_rec> usr_map;
unordered_map<string, uint32_t> sess_map;
unordered_map<uint32_t, deque<long long>> req_q_map;
bool read_user(const string& usr_pth, uint32_t idx, Usr_rec& out_rec)
{
    ifstream rd_fl(usr_pth, ios::binary);
    if (!rd_fl.is_open())
    {
        return false;
    }

    long off_set = (long)sizeof(File_hdr) + (long)idx * (long)sizeof(Usr_rec);
    rd_fl.seekg(off_set, ios::beg);
    if (!rd_fl)
    {
        rd_fl.close();
        return false;
    }
    char* ptr = (char*)&out_rec;
    rd_fl.read(ptr, sizeof(Usr_rec));
    bool got_ok = (bool)rd_fl;
    rd_fl.close();

    if (got_ok)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool append_usr(const string& usr_pth, const Usr_rec& rec)
{
    ofstream wrt(usr_pth, ios::binary | ios::app);
    if (!wrt.is_open())
    {
        return false;
    }
    const char* ptr = (const char*)&rec;
    wrt.write(ptr, sizeof(Usr_rec));
    bool is_true = (bool)wrt;
    wrt.close();
    if (is_true)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool update_user(const string& usr_pth, uint32_t idx, const Usr_rec& rec)
{
    fstream rw_fl(usr_pth, ios::binary | ios::in | ios::out);
    if (!rw_fl.is_open())
    {
        return false;
    }

    long off_set = (long)sizeof(File_hdr) + (long)idx * (long)sizeof(Usr_rec);
    rw_fl.seekp(off_set, ios::beg);
    if (!rw_fl)
    {
        rw_fl.close();
        return false;
    }
    const char* ptr = (const char*)&rec;
    rw_fl.write(ptr, sizeof(Usr_rec));
    bool yess = (bool)rw_fl;
    rw_fl.close();
    if (yess)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool loadAllUsersIntoMemory(const string& usr_pth, unordered_map<string, Usr_rec>& out_map)
{
    ifstream rd_fl(usr_pth, ios::binary);
    if (!rd_fl.is_open())
    {
        return false;
    }
    rd_fl.seekg((long)sizeof(File_hdr), ios::beg);

    Usr_rec rec;
    while (rd_fl.read((char*)&rec, sizeof(Usr_rec)))
    {
        string nm(rec.u_nm, strnlen(rec.u_nm, sizeof(rec.u_nm)));
        out_map[nm] = rec;
    }
    rd_fl.close();
    return true;
}
void hash_pas(const string& pass_str, uint32_t slt_val, uint8_t hsh_out[16])
{
    string mix_str = "TankWars" + to_string(slt_val) + pass_str;
    for (int a = 0; a < 16; a++)
    {
        hsh_out[a] = (uint8_t)(a * 31 + slt_val);
    }
    for (size_t i = 0; i < mix_str.size(); i++)
    {
        hsh_out[i % 16] = (uint8_t)(hsh_out[i % 16] * 33 + (uint8_t)mix_str[i]);
    }
}
bool auth_strt(const string& use_path)
{
    usr_map.clear();
    bool ok = loadAllUsersIntoMemory(use_path, usr_map);
    if (ok)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool usr_register(const string& usr_pth, const string& usr_nm, const string& pass_str, uint32_t& id_out)
{
    if (usr_nm.size() == 0 || usr_nm.size() > 23 || pass_str.size() == 0)
    {
        return false;
    }
    if (usr_map.find(usr_nm) != usr_map.end())
    {
        return false;
    }
    Usr_rec rec;
    memset(&rec, 0, sizeof(Usr_rec));
    rec.u_id = (uint32_t)usr_map.size();
    strncpy(rec.u_nm, usr_nm.c_str(), 23);
    rec.rating = 1000;
    rec.salt = (uint32_t)time(nullptr) ^ ((uint32_t)usr_map.size() * 2654435761u);
    hash_pas(pass_str, rec.salt, rec.pw_hash);
    bool wrote = append_usr(usr_pth, rec);
    if (!wrote)
    {
        return false;
    }
    usr_map[usr_nm] = rec;
    id_out = rec.u_id;
    return true;
}
bool login_usr(const string& usr_nm, const string& pass_str, string& tok_out, Usr_rec& usr_out)
{
    unordered_map<string, Usr_rec>::iterator it = usr_map.find(usr_nm);
    if (it == usr_map.end())
    {
        return false;
    }
    uint8_t chk_h[16];
    hash_pas(pass_str, it->second.salt, chk_h);
    if (memcmp(chk_h, it->second.pw_hash, 16) != 0)
    {
        return false;
    }
    tok_out = "TOK_" + to_string(it->second.u_id) + "_" + to_string((long long)time(nullptr));
    sess_map[tok_out] = it->second.u_id;
    usr_out = it->second;
    return true;
}
bool chk_rtLimit(uint32_t uid_val)
{
    long long now_tm = (long long)time(nullptr);
    deque<long long>& q_ref = req_q_map[uid_val];
    while (!q_ref.empty() && (now_tm - q_ref.front()) >= 10)
    {
        q_ref.pop_front();
    }
    if (q_ref.size() >= 20)
    {
        return false;
    }
    q_ref.push_back(now_tm);
    return true;
}
bool upd_winner(const string& usr_pth, uint32_t win_id)
{
    Usr_rec rec;
    bool got_ok = read_user(usr_pth, win_id, rec);
    if (!got_ok)
    {
        return false;
    }
    rec.win_ct = rec.win_ct + 1;
    rec.rating = rec.rating + 25;
    bool wrote = update_user(usr_pth, win_id, rec);
    if (!wrote)
    {
        return false;
    }
    string nm_str(rec.u_nm, strnlen(rec.u_nm, sizeof(rec.u_nm)));
    usr_map[nm_str] = rec;
    return true;
}
bool upd_loser(const string& usr_pth, uint32_t los_id)
{
    Usr_rec rec;
    bool got_ok = read_user(usr_pth, los_id, rec);
    if (!got_ok)
    {
        return false;
    }
    rec.los_ct = rec.los_ct + 1;
    if (rec.rating >= 25)
    {
        rec.rating = rec.rating - 25;
    }
    else
    {
        rec.rating = 0;
    }
    bool wrote = update_user(usr_pth, los_id, rec);
    if (!wrote)
    {
        return false;
    }
    string nm_str(rec.u_nm, strnlen(rec.u_nm, sizeof(rec.u_nm)));
    usr_map[nm_str] = rec;
    return true;
}