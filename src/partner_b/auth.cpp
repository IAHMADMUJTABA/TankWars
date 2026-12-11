#include "../../include/storage.h"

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