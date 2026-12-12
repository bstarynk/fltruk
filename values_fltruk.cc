/****************************************************************
 * file fltruk/values_fltruk.cc
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Description:
 *      This file is the values_fltruk.cc file of fltruk
 *      © Copyright (C) 2026, Basile Starynkevitch, France
 *       <basile@starynkevitch.net>
 * It is GPLv3+ licensed (or CeCILL in France)
 *
 * Source code on https://github.com/bstarynk/fltruk
 *
 * License: GPLv3+ (file COPYING-GPLv3)
 *    This software is free software: you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation, either version 3 of the License, or
 *    (at your option) any later version.
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details
 *
 *    You should have received a copy of the GNU General Public License
 *    along with this program.  If not, see <http://www.gnu.org/licenses/>.
 ***/
#include "fltruk.hh"

extern "C" const char values_fltruk_git[] = FLTRUK_SHORTGIT;
extern "C" const char values_fltruk_base[] = FLTRUK_BASE;

extern "C" const uint64_t fltruk_primes_tab[];

static std::recursive_mutex fltruk_scalar_mtx;
static std::vector<std::list<fltruk_Value*>> fltruk_scalar_vect;
static std::atomic<unsigned> fltruk_nb_scalars;

static std::recursive_mutex fltruk_composite_mtx;
static std::vector<std::list<fltruk_Value*>> fltruk_composite_vect;
static std::atomic<unsigned> fltruk_nb_composites;


const uint64_t fltruk_primes_tab[] = {
    2, 3, 5, 7,
    11, 13, 17, 19,
    23, 29, 31, 37,
    41, 47, 53, 59,
    67, 73, 79, 89,
    97, 107, 127, 137,
    149, 163, 179, 191,
    211, 227, 251, 269,
    293, 313, 337, 367,
    397, 431, 461, 499,
    541, 587, 631, 677,
    727, 787, 853, 911,
    977, 1049, 1123, 1201,
    1283, 1373, 1471, 1571,
    1693, 1811, 1933, 2063,
    2203, 2351, 2521, 2693,
    2879, 3079, 3299, 3527,
    3767, 4019, 4289, 4583,
    4889, 5227, 5581, 5981,
    6389, 6823, 7283, 7789,
    8311, 8867, 9461, 10093,
    10771, 11491, 12263, 13093,
    13967, 14923, 15919, 16981,
    18119, 19333, 20627, 22003,
    23473, 25057, 26729, 28513,
//#100 of 3101 (p:28513)
    30427, 32467, 34649, 36973,
    39439, 42071, 44879, 47881,
    51109, 54517, 58153, 62039,
    66179, 70607, 75323, 80347,
    85711, 91433, 97547, 104053,
    111029, 118453, 126359, 134789,
    143779, 153371, 163601, 174527,
    186163, 198589, 211859, 225983,
    241049, 257123, 274271, 292561,
    312071, 332881, 355087, 378761,
    404017, 430957, 459691, 490339,
    523031, 557903, 595097, 634793,
    677113, 722257, 770417, 821801,
    876593, 935059, 997427, 1063927,
    1134863, 1210523, 1291229, 1377317,
    1469141, 1567087, 1671577, 1783037,
    1901917, 2028713, 2163971, 2308237,
    2462123, 2626277, 2801363, 2988143,
    3187397, 3399899, 3626561, 3868357,
    4126261, 4401347, 4694773, 5007791,
    5341649, 5697761, 6077629, 6482837,
    6915043, 7376051, 7867789, 8392327,
    8951819, 9548653, 10185257, 10864313,
    11588627, 12361211, 13185301, 14064371,
    15002017, 16002163, 17068981, 18206917,
//#200 of 1163623 (p:1.82069e+07)
    19420721, 20715473, 22096507, 23569613,
    25140923, 26816987, 28604809, 30511813,
    32545951, 34715693, 37030073, 39498757,
    42132017, 44940821, 47936887, 51132689,
    54541621, 58177747, 62056283, 66193423,
    70606351, 75313457, 80334391, 85690021,
    91402699, 97496219, 103996003, 110929111,
    118324391, 126212689, 134626873, 143602027,
    153175499, 163387199, 174279683, 185898353,
    198291617, 211511071, 225611821, 240652631,
    256696163, 273809243, 292063199, 311534141,
    332303099, 354456643, 378087103, 403292941,
    430179161, 458857793, 489448319, 522078229,
    556883447, 594009041, 633609649, 675850363,
    720907067, 768967541, 820232057, 874914199,
    933241831, 995457959, 1061821837, 1132609987,
    1208117321, 1288658479, 1374569071, 1466207011,
    1563954149, 1668217763, 1779432293, 1898061119,
    2024598539, 2159571809, 2303543269, 2457112831,
    2620920373, 2795648423, 2982025069, 3180826763,
    3392881901, 3619074031, 3860345639, 4117702019,
    4392215549, 4685029957, 4997365301, 5330523007,
    5685891217, 6064950649, 6469280711, 6900566093,
    7360603847, 7851310771, 8374731493, 8933046943,
    9528583469, 10163822369, 10841410537, 11564171261,
//#300 of 522761453 (p:1.15642e+10)
    12335116033, 13157457107, 14034621011, 14970262453,
    15968279959, 17032831973,
/// end, read 762939111 primes, printed 306 primes
    0
}; // end fltruk_primes_tab


int64_t
fltruk_prime_ranked (int rk)
{
    constexpr unsigned numprimes = sizeof (fltruk_primes_tab)
                                   / sizeof (fltruk_primes_tab[0]);
    if (rk < 0)
        return 0;
    if (rk < (int)numprimes)
        return fltruk_primes_tab[rk];
    return 0;
} // end of fltruk_prime_ranked

int64_t
fltruk_prime_above (uint64_t n)
{
    constexpr unsigned numprimes = sizeof (fltruk_primes_tab)
                                   / sizeof (fltruk_primes_tab[0]);
    int lo = 0, hi = numprimes;
    if (n >= fltruk_primes_tab[numprimes - 1])
        return 0;
    if (n < 2)
        return 2;
    while (lo + 8 < hi)
    {
        int md = (lo + hi) / 2;
        if (fltruk_primes_tab[md] > n)
            hi = md;
        else
            lo = md;
    };
    if (hi < (int) numprimes - 1)
        hi++;
    if (hi < (int) numprimes - 1)
        hi++;
    for (int ix = lo; ix < hi; ix++)
        if (fltruk_primes_tab[ix] > n)
            return fltruk_primes_tab[ix];
    return 0;
}

int64_t
fltruk_prime_greaterequal_ranked (uint64_t n, int*prank)
{
    constexpr unsigned numprimes = sizeof (fltruk_primes_tab)
                                   / sizeof (fltruk_primes_tab[0]);
    if (prank) *prank = -1;
    int lo = 0, hi = numprimes;
    if (n >= fltruk_primes_tab[numprimes - 1])
        return 0;
    if (n < 2)
        return 2;
    while (lo + 8 < hi)
    {
        int md = (lo + hi) / 2;
        if (fltruk_primes_tab[md] > n)
            hi = md;
        else
            lo = md;
    };
    if (hi < (int) numprimes - 1)
        hi++;
    if (hi < (int) numprimes - 1)
        hi++;
    for (int ix = lo; ix < hi; ix++)
        if (fltruk_primes_tab[ix] >= n)
        {
            if (prank)
                *prank =  ix;
            return fltruk_primes_tab[ix];
        }
    return 0;
} // end of fltruk_prime_greaterequal_ranked



int64_t
fltruk_prime_below (uint64_t n)
{
    constexpr unsigned numprimes =
        sizeof (fltruk_primes_tab) / sizeof (fltruk_primes_tab[0]);
    int lo = 0, hi = numprimes;
    if (n >= fltruk_primes_tab[numprimes - 1])
        return 0;
    if (n < 2)
        return 2;
    while (lo + 8 < hi)
    {
        int md = (lo + hi) / 2;
        if (fltruk_primes_tab[md] > n)
            hi = md;
        else
            lo = md;
    };
    if (hi < (int) numprimes - 1)
        hi++;
    if (hi < (int) numprimes - 1)
        hi++;
    for (int ix = hi; ix >= 0; ix--)
        if (fltruk_primes_tab[ix] < n)
            return fltruk_primes_tab[ix];
    return 0;
} // end fltruk_prime_below


int64_t
fltruk_prime_lessequal_ranked (uint64_t n, int*prank)
{
    constexpr unsigned numprimes =
        sizeof (fltruk_primes_tab) / sizeof (fltruk_primes_tab[0]);
    if (prank) *prank = -1;
    int lo = 0, hi = numprimes;
    if (n >= fltruk_primes_tab[numprimes - 1])
        return 0;
    if (n < 2)
        return 2;
    while (lo + 8 < hi)
    {
        int md = (lo + hi) / 2;
        if (fltruk_primes_tab[md] > n)
            hi = md;
        else
            lo = md;
    };
    if (hi < (int) numprimes - 1)
        hi++;
    if (hi < (int) numprimes - 1)
        hi++;
    for (int ix = hi; ix >= 0; ix--)
        if (fltruk_primes_tab[ix] <= n)
        {
            if (prank)
                *prank = ix;
            return fltruk_primes_tab[ix];
        }
    return 0;
} // end fltruk_prime_lessequal_ranked


fltruk_MethodDict fltruk_IntV::meth_int_dict("Int");


const fltruk_IntV*
fltruk_make_int(intptr_t i)
{
    fltruk_IntV*res = nullptr;
    uint32_t h = fltruk_IntV::hash_int(i);
    assert (h > 0);
    std::lock_guard gu(fltruk_scalar_mtx);
    size_t vlen = fltruk_scalar_vect.size();
    assert (vlen > 0 && vlen<USHRT_MAX);
    uint16_t num = h % vlen;
    std::list<fltruk_Value*>& lis = fltruk_scalar_vect.at(num);
    for (auto it: lis) {
        const fltruk_Value* p = it;
        assert (p != nullptr);
        if (p->valtype() == fltruk_Vtype::IntTy) {
            const fltruk_IntV* pi = reinterpret_cast<const fltruk_IntV*>(p);
            if (pi->int_val() == i)
                return pi;
        }
    }
    res = new fltruk_IntV(i, num, h);
    lis.push_back(res);
    fltruk_nb_scalars.fetch_add(1);
    res->_vnum = h % vlen;
    return res;
} // end fltruk_make_int


////////////////
fltruk_MethodDict fltruk_DoubleV::meth_double_dict("Double");

const fltruk_DoubleV*
fltruk_make_double(double x)
{
    fltruk_DoubleV*res = nullptr;
    uint32_t h = fltruk_DoubleV::hash_double(x);
    assert (h > 0);
    std::lock_guard gu(fltruk_scalar_mtx);
    size_t vlen = fltruk_scalar_vect.size();
    assert (vlen > 0 && vlen<USHRT_MAX);
    uint16_t num = h % vlen;
    std::list<fltruk_Value*>& lis = fltruk_scalar_vect.at(num);
    for (auto it: lis) {
        const fltruk_Value* p = it;
        assert (p != nullptr);
        if (p->valtype() == fltruk_Vtype::DoubleTy) {
            const fltruk_DoubleV* pd = reinterpret_cast<const fltruk_DoubleV*>(p);
            if (pd->double_val() == x)
                return pd;
        }
    };
    res = new fltruk_DoubleV(x, num, h);
    lis.push_back(res);
    fltruk_nb_scalars.fetch_add(1);
    return res;
} // end fltruk_make_double



////////////////
fltruk_MethodDict fltruk_StringV::meth_string_dict("String");


uint32_t
fltruk_StringV::hash_string(const std::string str)
{
    uint32_t h=0;
    const char* ps = str.c_str();
    size_t bytsiz = str.size();
    const char* pend = ps + bytsiz;
    if (u8_check ((const uint8_t*)ps, bytsiz))
    {
        FLTRUK_WARNING("bad (non UTF8) string %s", ps);
        return 0;
    };
    while (ps && ps < pend && *ps) {
        ucs4_t uc = 0xfffd;
        int nb = u8_mbtouc (&uc, (const uint8_t*)ps, pend-ps);
        if (nb<0 || uc==0xffffd)
            return 0;
        assert (nb>0);
        h = (349 * uc) ^ (h+11+7*(pend - ps));
        ps += nb;
    };
    if (h == 0)
        h = (bytsiz&0xffff)+11;
    return h;
} // end fltruk_StringV::hash_string


const fltruk_StringV*
fltruk_make_string(const std::string&str)
{
    fltruk_StringV*res = nullptr;
    uint32_t h = fltruk_StringV::hash_string(str);
    if (h == 0) // invalid UTF8
        return nullptr;
    assert (h > 0);
    std::lock_guard gu(fltruk_scalar_mtx);
    size_t vlen = fltruk_scalar_vect.size();
    assert (vlen > 0 && vlen<USHRT_MAX);
    uint16_t num = h % vlen;
    std::list<fltruk_Value*>& lis = fltruk_scalar_vect.at(num);
    for (auto it: lis) {
        const fltruk_Value* p = it;
        assert (p != nullptr);
        if (p->valtype() == fltruk_Vtype::StringTy) {
            const fltruk_StringV* ps = reinterpret_cast<const fltruk_StringV*>(p);
            if (ps->valhash() == h) {
                if (0 == ps->str_val().compare(str))
                    return ps;
            }
        }
    }
    res = new fltruk_StringV(str, num, h);
    lis.push_back(res);
    fltruk_nb_scalars.fetch_add(1);
    return res;
} // end fltruk_make_string

////////////////

extern "C" fltruk_marksig_t fltruk_mark_scalar;
constexpr unsigned fltruk_nb_scalar_mtx = 256;
extern "C" std::recursive_mutex fltruk_scalar_array_mtx[fltruk_nb_scalar_mtx];
std::recursive_mutex fltruk_scalar_array_mtx[fltruk_nb_scalar_mtx];
bool
fltruk_mark_scalar(struct fltruk_Value* val, struct fltruk_GarbCollData*gcd)
{
    assert (val);
    assert (gcd);
    uint16_t vnum = val->valnum();
    assert (vnum < fltruk_nb_scalar_mtx);
    std::lock_guard<std::recursive_mutex> gu(fltruk_scalar_array_mtx[vnum]);
    uint8_t vgc = val->gc_fetch_mark_or(1);
    return bool(vgc & 1);
} // end fltruk_mark_scalar

extern "C" fltruk_marksig_t fltruk_mark_composite;

constexpr unsigned fltruk_nb_composite_mtx = 256;

extern "C" std::recursive_mutex fltruk_composite_array_mtx[fltruk_nb_composite_mtx];
std::recursive_mutex fltruk_composite_array_mtx[fltruk_nb_composite_mtx];

fltruk_MethodDict fltruk_NodeV::meth_node_dict("Node");

uint32_t
fltruk_NodeV::initial_hash_for_conn(const fltruk_ObjectV*conn) {
    assert(conn!=nullptr && conn->valtype()==fltruk_Vtype::ObjectTy);
    return 3*conn->valhash() ^ 31;
} // end fltruk_NodeV::initial_hash_for_conn


uint32_t
fltruk_NodeV::combine_hash_for_son(uint32_t h, const fltruk_Value*son, int ix)
{
    uint32_t rh= 0;
    if (son)
        rh = (h*313) ^ (ix + 7*son->valhash());
    else
        rh = (h*233) ^ (ix*137);
    if (rh == 0)
        rh = (ix&0xfff) + 13;
    assert(rh>0);
    return rh;
} // end fltruk_NodeV::combine_hash_for_son


const struct fltruk_NodeV*
fltruk_make_node_arr(const struct fltruk_ObjectV*conn, unsigned nbsons, const struct fltruk_Value**arrv)
{
    struct fltruk_NodeV*res = nullptr;
    if (!conn || conn->valtype() != fltruk_Vtype::ObjectTy)
        return nullptr;
    uint32_t h = fltruk_NodeV::initial_hash_for_conn(conn);
    if (arrv == nullptr)
        nbsons = 0;
    const struct fltruk_Value**sonarr = nullptr;
    if (nbsons > 0) {
        sonarr = new const struct fltruk_Value*[nbsons];
    }
    for (int ix=0; ix<(int)nbsons; ix++) {
        sonarr[ix] = arrv[ix];
        h = fltruk_NodeV::combine_hash_for_son(h, sonarr[ix], ix);
    };
    std::lock_guard gu(fltruk_composite_mtx);
    size_t vlen = fltruk_composite_vect.size();
    assert (vlen > 0 && vlen<USHRT_MAX);
    assert(h != 0);
    uint16_t num = h % vlen;
    std::list<fltruk_Value*>& lis = fltruk_composite_vect.at(num);
    for (auto it: lis) {
        const fltruk_Value* p = it;
        assert (p != nullptr);
        if (p->valtype() == fltruk_Vtype::NodeTy) {
            const fltruk_NodeV* pn = reinterpret_cast<const fltruk_NodeV*>(p);
            if (pn->conn() != conn)
                continue;
            if (pn->arity() != nbsons)
                continue;
            if (pn->valhash() != h)
                continue;
            for (unsigned i=0; i<nbsons; i++)
                if (pn->son_ranked(i) != arrv[i])
                    continue;
            if (sonarr)
                delete sonarr;
            return pn;
        }
    }
    res = new fltruk_NodeV(conn, nbsons&USHRT_MAX, h, sonarr, nbsons);
    lis.push_back(res);
    fltruk_nb_composites.fetch_add(1);
    return res;
} // end fltruk_make_node_arr


extern "C" constexpr const unsigned fltruk_small_size= 256;

const struct fltruk_NodeV*
fltruk_make_node_vlis(const struct fltruk_ObjectV*conn, unsigned nbsons, ...)
{
    va_list al;
    if (!conn || conn->valtype() != fltruk_Vtype::ObjectTy)
        return nullptr;
    const fltruk_Value* smallarr[fltruk_small_size];
    if (nbsons < fltruk_small_size) {
        for (unsigned i=0; i<nbsons; i++)
            smallarr[i] = nullptr;
        va_start(al, nbsons);
        for (unsigned i=0; i<nbsons; i++)
            smallarr[i] = va_arg(al, fltruk_Value*);
        va_end(al);
        return fltruk_make_node_arr(conn, nbsons, smallarr);
    }
    else { /* big */
        const struct fltruk_NodeV*res = nullptr;
        const fltruk_Value**bigarr = new const fltruk_Value* [nbsons];
        for (unsigned i=0; i<nbsons; i++)
            bigarr[i] = nullptr;
        va_start(al, nbsons);
        for (unsigned i=0; i<nbsons; i++)
            bigarr[i] = va_arg(al, fltruk_Value*);
        va_end(al);
        res = fltruk_make_node_arr(conn, nbsons, bigarr);
        delete[] bigarr;
        return res;
    }
} // end fltruk_make_node_vlis


const struct fltruk_NodeV*
fltruk_make_node_ended(const struct fltruk_ObjectV*conn, ...)
{
    const fltruk_NodeV*res = nullptr;
    if (!conn || conn->valtype() != fltruk_Vtype::ObjectTy)
        return nullptr;
    va_list al;
    const fltruk_Value* curval = nullptr;
    const fltruk_Value* smallarr[fltruk_small_size];
    unsigned nbsons = 0;
    va_start(al, conn);
    do {
        curval = va_arg(al, const fltruk_Value*);
        if (curval) {
            if (nbsons<fltruk_small_size)
                smallarr[nbsons] = curval;
            nbsons++;
        }
    } while(curval);
    va_end(al);
    if (nbsons < fltruk_small_size)
        return fltruk_make_node_arr(conn, nbsons, smallarr);
    const fltruk_Value**bigarr = new const fltruk_Value* [nbsons];
    va_start(al, conn);
    for (unsigned ix=0; ix<nbsons; ix++) {
        bigarr[ix] = va_arg(al, const fltruk_Value*);
    }
    va_end(al);
    res = fltruk_make_node_arr(conn, nbsons, bigarr);
    delete[] bigarr;
    return res;
} // end fltruk_make_node_ended


////////////////
fltruk_MethodDict fltruk_ObjectV::meth_object_dict("Object");

const struct fltruk_ObjectV*
fltruk_make_object(void)
{
    struct fltruk_ObjectV*res = nullptr;
#warning fltruk_make_object incomplete
    FLTRUK_WARNING("incomplete fltruk_make_object");
    abort();
    return res;
} // end fltruk_make_object


bool
fltruk_mark_composite(struct fltruk_Value* val, struct fltruk_GarbCollData*gcd)
{
    assert (val);
    assert (gcd);
    uint16_t vnum = val->valnum();
    assert (vnum < fltruk_nb_composite_mtx);
    std::lock_guard<std::recursive_mutex> gu(fltruk_composite_array_mtx[vnum]);
    uint8_t vgc = val->gc_fetch_mark_or(1);
    return bool(vgc & 1);
} // end fltruk_mark_composite

void
fltruk_initialize_values(void)
{
    static bool inited;
    assert (!inited);
    fltruk_scalar_vect.reserve(4096);
    fltruk_composite_vect.reserve(2048);
    inited = true;
} // end fltruk_initialize_values

/********
 ** for GNU emacs...
 ** Local-Variables: ;;
 ** compile-command: "make -j3" ;;
 ** End: ;;
 *********/
// end of file fltruk/values_fltruk.cc
