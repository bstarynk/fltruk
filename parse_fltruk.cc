/****************************************************************
 * file fltruk/parse_fltruk.cc
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Description:
 *      This file is the parse_fltruk.cc file of fltruk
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

extern "C" const char parse_fltruk_git[] = FLTRUK_SHORTGIT;
extern "C" const char parse_fltruk_base[] = FLTRUK_BASE;

const struct fltruk_Value*
fltruk_parse_val(std::istream&ins, const std::string path, const int lin)
{
    if (!ins)
        return nullptr;
    int pby = ins.peek();
    if (!pby)
        return nullptr;
#warning fltruk_parse_val needs more thinking
    if (isdigit(pby) || pby=='+' || pby=='-') {
        intptr_t i= 0;
        ins >> i;
        return fltruk_make_int(i);
    }
} // end fltruk_parse_val
