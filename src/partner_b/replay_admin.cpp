#include "../../include/storage.h"

bool write_Hdr(ofstream& out, uint32_t rcrdS)
{
    File_hdr hd;
    const char tag[4] = { 'T','N','K','W' };
    for (int ae = 0; ae < 4; ae++)
    {
        hd.magic[ae] = tag[ae];
    }
    hd.version = 1;
    hd.rcrd_sz = rcrdS;
    char* pt = (char*)(&hd);
    out.write(pt, sizeof(File_hdr));
    if (!out)
    {
        return false;
    }
    else
    {
        return true;
    }
}
bool verifyHeader(ifstream& rd, uint32_t rcd_sz)
{
    File_hdr hedr;
    char* pt = (char*)(&hedr);
    rd.read(pt, sizeof(File_hdr));
    if (!rd)
    {
        return false;
    }
    const char tag[4] = { 'T', 'N', 'K', 'W' };
    bool hdr_ok = true;
    for (int a = 0; a < 4; a++)
    {
        if (hedr.magic[a] != tag[a])
        {
            hdr_ok = false;
        }
    }
    bool right_vr = (hedr.version == 1);
    bool size_ok = (hedr.rcrd_sz == rcd_sz);
    if (hdr_ok && right_vr && size_ok)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool ensure_fileHdr(const string& file_path, uint32_t rcrd_sz)
{
    ifstream chk_pth(file_path, ios::binary);
    if (chk_pth.is_open())
    {
        bool right = verifyHeader(chk_pth, rcrd_sz);
        chk_pth.close();
        if (!right)
        {
            return false;
        }
        else
        {
            return true;
        }
    }
    ofstream otfile(file_path, ios::binary);
    if (!otfile.is_open())
    {
        return false;
    }
    bool wrote = write_Hdr(otfile, rcrd_sz);
    otfile.close();
    return wrote;
}
bool init_storage()
{
    filesystem::create_directories("data");
    bool usr = ensure_fileHdr("data/users.bin", sizeof(Usr_rec));
    bool wpn = ensure_fileHdr("data/weapons.bin", sizeof(Wpn_rec));
    bool sht = ensure_fileHdr("data/shots.log", sizeof(Shot_rec));
    bool match = ensure_fileHdr("data/matches.idx", sizeof(Match_rec));
    bool conf = ensure_fileHdr("data/config.bin", sizeof(Game_cfg));
    if (usr && wpn && sht && match && conf)
    {
        put_wpns("data/weapons.bin");
        write_cfg("data/config.bin");
        return true;
    }
    else
    {
        return false;
    }
}
void put_wpns(const string& wpn_pth)
{
    ifstream chk_in(wpn_pth, ios::binary);
    if (chk_in.is_open())
    {
        chk_in.seekg(0, ios::end);
        long fl_sz = (long)chk_in.tellg();
        chk_in.close();
        if (fl_sz > (long)sizeof(File_hdr))
        {
            return;
        }
    }
    ofstream otfile(wpn_pth, ios::binary | ios::app);
    if (!otfile.is_open())
    {
        return;
    }
    Wpn_rec ar_w[4];
    memset(ar_w, 0, sizeof(ar_w));
    ar_w[0].w_id = 1;
    ar_w[0].dmg_pt = 20;
    ar_w[0].rad_sz = 20;
    ar_w[0].use_lm = 0;
    strncpy(ar_w[0].w_nm, "Normal", 11);
    ar_w[1].w_id = 2;
    ar_w[1].dmg_pt = 45;
    ar_w[1].rad_sz = 45;
    ar_w[1].use_lm = 1;
    ar_w[1].win_trn = 3;
    strncpy(ar_w[1].w_nm, "Big Bomb", 11);
    ar_w[2].w_id = 3;
    ar_w[2].dmg_pt = 15;
    ar_w[2].rad_sz = 15;
    ar_w[2].use_lm = 2;
    strncpy(ar_w[2].w_nm, "Triple Shot", 11);
    ar_w[3].w_id = 4;
    ar_w[3].dmg_pt = 0;
    ar_w[3].rad_sz = 0;
    ar_w[3].use_lm = 1;
    ar_w[3].heal = 30;
    strncpy(ar_w[3].w_nm, "Repair Kit", 11);
    for (int ae = 0; ae < 4; ae++)
    {
        char* pt = (char*)(&ar_w[ae]);
        otfile.write(pt, sizeof(Wpn_rec));
    }
    otfile.close();
}
void write_cfg(const string& cfg_pth)
{
    ifstream chk_in(cfg_pth, ios::binary);
    if (chk_in.is_open())
    {
        chk_in.seekg(0, ios::end);
        long fl_sz = (long)chk_in.tellg();
        chk_in.close();
        if (fl_sz > (long)sizeof(File_hdr))
        {
            return;
        }
    }
    ofstream otfile(cfg_pth, ios::binary | ios::app);
    if (!otfile.is_open())
    {
        return;
    }
    Game_cfg st_cfg;
    memset(&st_cfg, 0, sizeof(Game_cfg));
    st_cfg.grv_val = 9.8f;
    st_cfg.st_hp = 100;
    st_cfg.trn_sc = 30;
    st_cfg.bt_cnt = 2;
    st_cfg.wnd_max = 10;
    st_cfg.bt_fill = 20;
    st_cfg.max_pl = 4;
    st_cfg.max_rm = 12;
    st_cfg.bomb_x = 1;
    st_cfg.bomb_y = 3;
    st_cfg.fall_on = 1;
    st_cfg.bots_on = 1;
    char* pt = (char*)(&st_cfg);
    otfile.write(pt, sizeof(Game_cfg));
    otfile.close();
}
bool append_shot(const string& sht_pth, const Shot_rec& rec)
{
    ofstream wrt(sht_pth, ios::binary | ios::app);
    if (!wrt.is_open())
    {
        return false;
    }

    const char* ptr = (const char*)&rec;
    wrt.write(ptr, sizeof(Shot_rec));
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

bool read_shot(const string& sht_pth, uint32_t idx, Shot_rec& out_rec)
{
    ifstream rd_fl(sht_pth, ios::binary);
    if (!rd_fl.is_open())
    {
        return false;
    }

    long off_set = (long)sizeof(File_hdr) + (long)idx * (long)sizeof(Shot_rec);
    rd_fl.seekg(off_set, ios::beg);
    if (!rd_fl)
    {
        rd_fl.close();
        return false;
    }
    char* ptr = (char*)&out_rec;
    rd_fl.read(ptr, sizeof(Shot_rec));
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
bool append_match(const string& mtc_pth, const Match_rec& rec)
{
    ofstream wrt(mtc_pth, ios::binary | ios::app);
    if (!wrt.is_open())
    {
        return false;
    }

    const char* ptr = (const char*)&rec;
    wrt.write(ptr, sizeof(Match_rec));
    bool yess = (bool)wrt;
    wrt.close();
    if (yess)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool read_match(const string& mtc_pth, uint32_t idx, Match_rec& out_rec)
{
    ifstream rd_fl(mtc_pth, ios::binary);
    if (!rd_fl.is_open())
    {
        return false;
    }
    long off_set = (long)sizeof(File_hdr) + (long)idx * (long)sizeof(Match_rec);
    rd_fl.seekg(off_set, ios::beg);
    if (!rd_fl)
    {
        rd_fl.close();
        return false;
    }
    char* ptr = (char*)&out_rec;
    rd_fl.read(ptr, sizeof(Match_rec));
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

bool read_wpn(const string& wpn_pth, uint32_t idx, Wpn_rec& out_wpn)
{
    ifstream rd_fl(wpn_pth, ios::binary);
    if (!rd_fl.is_open())
    {
        return false;
    }

    long off_set = (long)sizeof(File_hdr) + (long)idx * (long)sizeof(Wpn_rec);
    rd_fl.seekg(off_set, ios::beg);
    if (!rd_fl)
    {
        rd_fl.close();
        return false;
    }

    char* ptr = (char*)&out_wpn;
    rd_fl.read(ptr, sizeof(Wpn_rec));
    bool wpn_ok = (bool)rd_fl;
    rd_fl.close();

    if (wpn_ok)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool read_cfg(const string& cfg_pth, Game_cfg& out_cfg)
{
    ifstream rd_fl(cfg_pth, ios::binary);
    if (!rd_fl.is_open())
    {
        return false;
    }
    long off_set = (long)sizeof(File_hdr);
    rd_fl.seekg(off_set, ios::beg);
    if (!rd_fl)
    {
        rd_fl.close();
        return false;
    }
    char* ptr = (char*)&out_cfg;
    rd_fl.read(ptr, sizeof(Game_cfg));
    bool cfg_ok = (bool)rd_fl;
    rd_fl.close();
    if (cfg_ok)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool appendShotToLog(const Shot_rec& shot)
{
    bool ok = append_shot("data/shots.log", shot);
    return ok;
}
bool saveMatchIndex(const Match_rec& idx)
{
    bool ok = append_match("data/matches.idx", idx);
    return ok;
}
bool get_match_shots(uint32_t mtc_id, vector<Shot_rec>& out_vec)
{
    Match_rec m_rec;
    bool ok = read_match("data/matches.idx", mtc_id, m_rec);
    if (!ok)
    {
        return false;
    }
    ifstream rd_fl("data/shots.log", ios::binary);
    if (!rd_fl.is_open())
    {
        return false;
    }
    rd_fl.seekg((streamoff)m_rec.st_idx, ios::beg);
    out_vec.clear();
    for (uint32_t ae = 0; ae < m_rec.sh_cnt; ae++)
    {
        Shot_rec sh_tmp;
        rd_fl.read((char*)&sh_tmp, sizeof(Shot_rec));
        if (!rd_fl)
        {
            rd_fl.close();
            return false;
        }
        out_vec.push_back(sh_tmp);
    }
    rd_fl.close();
    return true;
}
Game_cfg crnt_cfg;
bool cfg_load(const string& pth)
{
    bool ok = read_cfg(pth, crnt_cfg);
    return ok;
}
bool cfg_update(float gv, int wn, int dm, int bt)
{
    crnt_cfg.grv_val = gv;
    crnt_cfg.wnd_max = wn;
    crnt_cfg.bots_on = bt;
    fstream fl("data/config.bin", ios::binary | ios::in | ios::out);
    if (!fl.is_open())
    {
        return false;
    }
    fl.seekp(sizeof(File_hdr), ios::beg);
    fl.write((char*)&crnt_cfg, sizeof(Game_cfg));
    bool ok = (bool)fl;
    fl.close();
    if (!ok)
    {
        return false;
    }
    Wpn_rec wp;
    bool gt = read_wpn("data/weapons.bin", 1, wp);
    if (!gt)
    {
        return false;
    }
    wp.dmg_pt = dm;
    fstream wf("data/weapons.bin", ios::binary | ios::in | ios::out);
    if (!wf.is_open())
    {
        return false;
    }
    wf.seekp(sizeof(File_hdr) + sizeof(Wpn_rec), ios::beg);
    wf.write((char*)&wp, sizeof(Wpn_rec));
    bool rs = (bool)wf;
    wf.close();
    return rs;
}
