#include "../../include/storage.h"
#include "../../include/leaderboard.h"
#include <algorithm>
static bool cmp_rating(const Usr_rec& a, const Usr_rec& b)
{
    if (a.rating != b.rating)
    {
        return a.rating > b.rating;
    }
    return a.win_ct > b.win_ct;
}
bool get_top_users(const string& usr_pth, vector<Usr_rec>& rs, int tp)
{
    unordered_map<string, Usr_rec> mp;
    bool ok = loadAllUsersIntoMemory(usr_pth, mp);
    if (!ok)
    {
        return false;
    }
    vector<Usr_rec> qt;
    for (auto it = mp.begin(); it != mp.end(); it++)
    {
        qt.push_back(it->second);
    }
    sort(qt.begin(), qt.end(), cmp_rating);
    rs.clear();
    int sz = qt.size();
    for (int ae = 0; ae < sz && ae < tp; ae++)
    {
        rs.push_back(qt[ae]);
    }
    return true;
}
