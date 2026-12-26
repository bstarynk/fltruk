#ifndef FLTRUK_INCLUDED
#define FLTRUK_INCLUDED 1
/****************************************************************
 * file fltruk/fltruk.hh
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Description:
 *      This file is the included header file of fltruk
 *      © Copyright (C) 2026, Basile STARYNKEVITCH, France
 *       <basile@starynkevitch.net>
 * It is GPLv3+ licensed (or CeCILL in France)
 *
 * Source code on https://github.com/bstarynk/fltruk/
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



#ifndef FLTRUK_SHORTGIT
#error FLTRUK_SHORTGIT should be defined in compilation command
#endif


#include <dlfcn.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <dirent.h>


#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <cstdarg>
#include <climits>
#include <cmath>
#include <fstream>
#include <ostream>
#include <iostream>
#include <mutex>
#include <variant>
#include <vector>
#include <map>
#include <list>
#include <atomic>

#include <unistr.h>             // GNU libunistring


#include <libgccjit.h>          // see gcc.gnu.org/onlinedocs/jit

/// FLTK, see fltk.org
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>


/// avoid HJSON was from https://github.com/hjson/hjson-cpp
#pragma message "avoid HJSON"


extern "C" void* fltruk_proghdl; // for dlopen
extern "C" int fltruk_prog_arg_cnt(void);

extern "C" const char* fltruk_program_name (void);
extern "C" int fltruk_program_arg_count (void);
extern "C" const char*fltruk_fetch_prog_arg(int rk);

typedef void fltruk_source_file_handler_t (const char*, int, void*);
extern "C" void fltruk_do_every_source_file(fltruk_source_file_handler_t*p, void*data);
extern "C" void fltruk_compile_plugins(void);
extern "C" volatile bool verbose_fltruk;
extern "C" void* fltruk_dlopen(const char*plugin, const char*arg);
extern "C" void* fltruk_dlsym(const char*symname);
extern "C" int fltruk_nb_threads(void);
extern "C" void fltruk_initialize_values(void);

// every dlopened plugin should have a fltruk_init function of signature
typedef bool fltruk_init_rout_t (const char*);

extern "C" void warned_at_fltruk(const char*fil, int lin, const char*fun); // for GDB
#define FLTRUK_WARNING_AT2(Fil,Lin,Func,Fmt,...) do {           \
char*buf##FLTRUK_BASE##Lin = nullptr;                           \
if (asprintf(&buf##FLTRUK_BASE##Lin,Fmt,##__VA_ARGS__)<0)       \
  abort();                                                      \
 assert(buf##FLTRUK_BASE##Lin);                                 \
 Fl::warning("Fltruk WARNING (%s:%d <%s>) %s",                  \
             (Fil), (Lin), (Func),                              \
             buf##FLTRUK_BASE##Lin);                            \
 warned_at_fltruk(Fil,Lin,Func);                                \
 free(buf##FLTRUK_BASE##Lin);                                   \
} while(0)

#define FLTRUK_WARNING_AT(Fil,Lin,Func,Fmt,...) \
  FLTRUK_WARNING_AT2(Fil,Lin,Func,Fmt,##__VA_ARGS__)

#define FLTRUK_WARNING(Fmt,...) \
  FLTRUK_WARNING_AT(__FILE__,__LINE__,__func__,Fmt,##__VA_ARGS__)


extern "C" void fatal_at_fltruk(const char*fil, int lin, const char*fun) __attribute__((noreturn)); // for GDB
#define FLTRUK_FATAL_AT2(Fil,Lin,Func,Fmt,...) do {             \
char*buf##FLTRUK_BASE##Lin = nullptr;                           \
if (asprintf(&buf##FLTRUK_BASE##Lin,Fmt,##__VA_ARGS__)<0)       \
  abort();                                                      \
 assert(buf##FLTRUK_BASE##Lin);                                 \
 Fl::fatal("Fltruk FATAL (%s:%d <%s>) %s",                      \
             (Fil), (Lin), (Func),                              \
             buf##FLTRUK_BASE##Lin);                            \
 fatal_at_fltruk(Fil,Lin,Func);                                 \
 abort();                                                       \
} while(0)

#define FLTRUK_FATAL_AT(Fil,Lin,Func,Fmt,...) \
  FLTRUK_FATAL_AT2(Fil,Lin,Func,Fmt,##__VA_ARGS__)

#define FLTRUK_FATAL(Fmt,...) \
  FLTRUK_FATAL_AT(__FILE__,__LINE__,__func__,Fmt,##__VA_ARGS__)



extern "C" void verbal_at_fltruk(const char*fil, int lin, const char*fun); // for GDB
#define FLTRUK_VERBOSE_AT2(Fil,Lin,Func,Fmt,...) do {           \
  if (verbose_fltruk) {                                         \
    char*verbuf##FLTRUK_BASE##Lin = nullptr;                    \
    if (asprintf(&verbuf##FLTRUK_BASE##Lin,                     \
                 (Fmt), ##__VA_ARGS__)<0)                       \
      abort();                                                  \
    std::clog << "Fltruk° "                                     \
              << (Fil) << ":" << (Lin) << " ∈(" << Func << ") " \
              << verbuf##FLTRUK_BASE##Lin << std::endl;         \
 verbal_at_fltruk(Fil,Lin,Func);                                \
 fflush (nullptr);                                              \
 free(verbuf##FLTRUK_BASE##Lin);                                \
} } while(0)

#define FLTRUK_VERBOSE_AT(Fil,Lin,Func,Fmt,...) \
  FLTRUK_VERBOSE_AT2(Fil,Lin,Func,Fmt,##__VA_ARGS__)

#define FLTRUK_VERBOSE(Fmt,...) \
  FLTRUK_VERBOSE_AT(__FILE__,__LINE__,__func__,Fmt,##__VA_ARGS__)

enum class fltruk_Vtype: uint8_t {
    _Notype = 0,
    IntTy,
    DoubleTy,
    StringTy,
    NodeTy,
    FltkTy,
    ObjectTy,
    _LastTy
};

struct fltruk_IntV;
struct fltruk_DoubleV;
struct fltruk_StringV;
struct fltruk_NodeV;
struct fltruk_FltkV;
struct fltruk_ObjectV;
struct fltruk_Value;
struct fltruk_GarbCollData;


enum class fltruk_Selector: uint16_t {
    _NoSel = 0,
    DestroySel,
    OutSel,
    InputSel,
    StringSel,
    ConstValSel,
    _LastSel
};

typedef std::variant<void*,
        std::uintptr_t,
        std::ostream*,
        std::istream*,
        std::string,
        const fltruk_Value*
        > fltruk_Variant;

typedef void fltruk_methsig_t (uint16_t /*selector*/,
                               struct fltruk_Value*,
                               struct fltruk_Value*,
                               struct fltruk_Value*,
                               fltruk_Variant);

typedef bool fltruk_marksig_t (struct fltruk_Value* val, struct fltruk_GarbCollData*gcd);
typedef bool fltruk_copysig_t (struct fltruk_Value* dest, const struct fltruk_Value&src);
typedef size_t fltruk_sizesig_t (const struct fltruk_Value& val);
struct fltruk_MethodDict {
    mutable std::recursive_mutex _mtx;
    char _mdic_name[64];
    std::map<uint16_t, fltruk_methsig_t*> _dictmeth;
    std::atomic<fltruk_marksig_t*> _markfun;
    std::atomic<fltruk_sizesig_t*> _sizefun;
    std::atomic<fltruk_copysig_t*> _copyfun;
    fltruk_methsig_t* find_meth(uint16_t selnum) const {
        if (selnum == 0)
            return nullptr;
        std::lock_guard<std::recursive_mutex> gu(_mtx);
        auto m = _dictmeth.find(selnum);
        if (m != _dictmeth.end())
            return m->second;
        return nullptr;
    };                            // end find_meth
    fltruk_methsig_t* find_meth_sel(fltruk_Selector sel) const {
        return find_meth((uint16_t)sel);
    };
    void set_marking_fun(fltruk_marksig_t* mfun) {
        std::lock_guard<std::recursive_mutex> gu(_mtx);
        _markfun.store(mfun);
    };
    void set_sizing_function(fltruk_sizesig_t* sfun) {
        std::lock_guard<std::recursive_mutex> gu(_mtx);
        _sizefun.store(sfun);
    };
    void set_copying_function(fltruk_copysig_t* cfun) {
        std::lock_guard<std::recursive_mutex> gu(_mtx);
        _copyfun.store(cfun);
    };
    void set_marking_sizing_copying_functions(fltruk_marksig_t* mfun,
            fltruk_sizesig_t* sfun,
            fltruk_copysig_t* cfun)
    {
        std::lock_guard<std::recursive_mutex> gu(_mtx);
        _markfun.store(mfun);
        _sizefun.store(sfun);
        _copyfun.store(cfun);
    };
    fltruk_MethodDict(const char*name)
        : _mtx(), _dictmeth(), _markfun(nullptr), _sizefun(nullptr), _copyfun(nullptr) {
        memset (_mdic_name, 0, sizeof(_mdic_name));
        assert (name && strlen(name) < sizeof(_mdic_name));
        strncpy (_mdic_name, name, sizeof(_mdic_name));
    };
    ~fltruk_MethodDict() {
        std::lock_guard<std::recursive_mutex> gu(_mtx);
        _dictmeth.clear();
    }
};                              // end fltruk_MethodDict

extern "C" const struct fltruk_Value*fltruk_parse_val(std::istream&ins, const std::string path, const int lin);

struct fltruk_Value {
    friend const struct fltruk_Value*fltruk_parse_val(std::istream&ins, const std::string path, const int lin);
    const fltruk_Vtype _vtype;
protected:
    mutable std::atomic<uint8_t> _vgc;
    mutable uint16_t _vnum;
private:
    const uint32_t _vhash;
    // was: const std::shared_ptr<fltruk_MethodDict> _vmethdict;
    const fltruk_MethodDict* _vmethdict;
protected:
    fltruk_Value(fltruk_Vtype ty, uint16_t num,
                 uint32_t hash, fltruk_MethodDict&mdict)
        : _vtype(ty), _vgc(0), _vnum(num), _vhash(hash),
          _vmethdict(&mdict) {
        assert (ty > fltruk_Vtype::_Notype
                && ty < fltruk_Vtype::_LastTy);
        assert (num > 0);
        assert (hash > 0);
    };
    ~fltruk_Value() {
        fltruk_methsig_t* dm
            = _vmethdict->find_meth_sel(fltruk_Selector::DestroySel);
        if (dm) {
            dm((uint16_t)fltruk_Selector::DestroySel,
               this,nullptr,nullptr,
               fltruk_Variant((void*)nullptr));
        }
    };
    fltruk_Value(const fltruk_Value&v);
    fltruk_Value& operator= (const fltruk_Value&v);
public:
    uint8_t gc_mark(void) const {
        return _vgc.load();
    };
    uint8_t gc_fetch_mark_or(uint8_t u) {
        return _vgc.fetch_or(u);
    };
    uint8_t gc_fetch_mark_xor(uint8_t u) {
        return _vgc.fetch_xor(u);
    };
    uint8_t gc_fetch_mark_and(uint8_t u) {
        return _vgc.fetch_and(u);
    };
    fltruk_Vtype valtype(void) const {
        return _vtype;
    };
    uint16_t valnum(void) const {
        return _vnum;
    };
    uint32_t valhash(void) const {
        return _vhash;
    };
    fltruk_methsig_t* find_meth(uint16_t selnum) const {
        return _vmethdict->find_meth(selnum);
    };
    fltruk_methsig_t* find_meth_sel(fltruk_Selector sel) const {
        return _vmethdict->find_meth_sel(sel);
    };
};                              // end struct fltruk_Value


extern "C" const fltruk_IntV* fltruk_make_int(intptr_t i);

struct fltruk_IntV : fltruk_Value {
    friend const fltruk_IntV* fltruk_make_int(intptr_t i);
    const intptr_t ival;
    // its _vnum relates to the list in fltruk_scalar_vect
    static fltruk_MethodDict meth_int_dict;
    static uint32_t hash_int(intptr_t i) {
        uint32_t h = (uint32_t)((i*4637) ^ (i>>10));
        if (h == 0)
            h = (i & 0xfff) + 11;
        assert (h>0);
        return h;
    }
    intptr_t int_val (void) const {
        return ival;
    };
private:
    fltruk_IntV(intptr_t v, uint16_t n, uint32_t h)
        : fltruk_Value(fltruk_Vtype::IntTy, n, h?h:hash_int(v),
                       meth_int_dict), ival(v) {};
};                              // end struct fltruk_IntV


extern "C" const fltruk_DoubleV* fltruk_make_double(double x);

struct fltruk_DoubleV : fltruk_Value {
    friend  const fltruk_DoubleV* fltruk_make_double(double x);
    // its _vnum relates to the list in fltruk_scalar_vect
    const double  dval;
    static fltruk_MethodDict meth_double_dict;
    static uint32_t hash_double(double d) {
        uint32_t h = 0;
        if (std::isnan(d))
            return 17;
        else if (std::isinf(d)) {
            return (d>0)?13:5641;
        };
        double a = fabs(d);
        if (a < 0.5) {
            h = (uint32_t) log(a);
            if (h==0)
                h = 5639;
            return h;
        }
        else if (a < (double)UINT_MAX/3 && a > -(double)UINT_MAX/3) {
            h = ((intptr_t)sqrt(a)) + (intptr_t) log(a);
            if (h != 0)
                return h;
        }
        if (h == 0)
            h = 5501;
        return h;
    }
    double double_val (void) const {
        return dval;
    };
private:
    fltruk_DoubleV(double v, uint16_t n, uint32_t h)
        : fltruk_Value(fltruk_Vtype::DoubleTy, n, h?h:hash_double(v),
                       meth_double_dict), dval(v) {
    };
};                              // end struct fltruk_DoubleV



extern "C" const struct fltruk_StringV* fltruk_make_string(const std::string);

struct fltruk_StringV : fltruk_Value {
    friend const struct fltruk_StringV* fltruk_make_string(const std::string&);
    const std::string strval;
    // its _vnum relates to the list in fltruk_scalar_vect
    static fltruk_MethodDict meth_string_dict;
    static uint32_t hash_string(const std::string str);
    const std::string& str_val (void) const {
        return strval;
    };
private:
    fltruk_StringV(const std::string&str, uint16_t n, uint32_t h)
        : fltruk_Value(fltruk_Vtype::StringTy, n, h,
                       meth_string_dict), strval(str) {
    };
};                              // end struct fltruk_StringV



extern "C" const struct fltruk_NodeV* fltruk_make_node_arr(const struct fltruk_ObjectV*conn, unsigned nbsons, const struct fltruk_Value**arrv);
extern "C" const struct fltruk_NodeV* fltruk_make_node_vlis(const struct fltruk_ObjectV*conn, unsigned nbsons, ...);
extern "C" const struct fltruk_NodeV* fltruk_make_node_ended(const struct fltruk_ObjectV*conn, ...);

#define FLTRUK_NODE_MAKE(Conn,...) fltruk_make_node_ended((Conn),##__VA_ARGS__,nullptr)


struct fltruk_NodeV : fltruk_Value {
    friend const struct fltruk_NodeV* fltruk_make_node_arr(const struct fltruk_ObjectV*conn, unsigned nbsons, const struct fltruk_Value**arrv);
    friend const struct fltruk_NodeV* fltruk_make_node_vlis(const struct fltruk_ObjectV*conn, unsigned nbsons, ...);
    friend const struct fltruk_NodeV* fltruk_make_node_ended(const struct fltruk_ObjectV*conn, ...);
    const struct fltruk_ObjectV* nodconn;
    const fltruk_Value** nodsons;
    const unsigned nodarity;
    // its _vnum relates to the list in fltruk_composite_vect
    static fltruk_MethodDict meth_node_dict;
    /// to compute the hash
    static uint32_t initial_hash_for_conn(const fltruk_ObjectV*conn);
    static uint32_t combine_hash_for_son(uint32_t h, const fltruk_Value*son, int sonix);
private:
    fltruk_NodeV(const fltruk_ObjectV*conn, uint16_t n, uint32_t h, const fltruk_Value**arr, unsigned arity)
        : fltruk_Value(fltruk_Vtype::NodeTy, n, h,
                       meth_node_dict),
          nodconn(conn), nodsons(arr), nodarity(arity) {
        assert(conn);
    };
    fltruk_NodeV(const fltruk_NodeV&) = delete;
    const fltruk_NodeV& operator = (const fltruk_NodeV&) = delete;
public:
    const struct fltruk_ObjectV*conn() const {
        return nodconn;
    };
    unsigned arity() const {
        return nodarity;
    };
    const fltruk_Value* nth_son(int n) const {
        if (n<0)
            n += nodarity;
        if (n>=0 && n<(int)nodarity)
            return nodsons[n];
        return nullptr;
    };
    const fltruk_Value*son_ranked(unsigned r) const {
        if (r<nodarity)
            return nodsons[r];
        return nullptr;
    }
};                              // end struct fltruk_NodeV



////////////////
extern "C" const struct fltruk_ObjectV* fltruk_make_object(void);

struct fltruk_ObjectV : fltruk_Value {
    friend const struct fltruk_ObjectV* fltruk_make_object(void);
    // its _vnum relates to the list in fltruk_composite_vect
    static fltruk_MethodDict meth_object_dict;
#warning incomplete struct fltruk_ObjectV
};

/********
 ** for GNU emacs...
 ** Local-Variables: ;;
 ** compile-command: "make -j3" ;;
 ** End: ;;
 *********/
// end of file fltruk/fltruk.hh
#endif /*FLTRUK_INCLUDED*/
