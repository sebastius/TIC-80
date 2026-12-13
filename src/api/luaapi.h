// MIT License

// Copyright (c) 2017 Vadim Grigoruk @nesbox // grigoruk@gmail.com

// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:

// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.

// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#pragma once

#include <stdlib.h>
#include <string.h>
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>

#if defined(__TANMATSU__)
// Lua allocates many small blocks, which ESP-IDF's malloc puts in internal RAM.
// A big cart (or the Fennel compiler) used that up and the WiFi driver, which
// needs it, then failed. The port's allocator keeps Lua in PSRAM.
lua_State* tic_tanmatsu_lua_newstate(void);
#define luaL_newstate tic_tanmatsu_lua_newstate
#endif
#include <ctype.h>

void luaapi_init(tic_core* core);
void luaapi_tick(tic_mem* tic);
void luaapi_boot(tic_mem* tic);
void luaapi_scn(tic_mem* tic, s32 row, void* data);
void luaapi_bdr(tic_mem* tic, s32 row, void* data);
void luaapi_menu(tic_mem* tic, s32 index, void* data);
void luaapi_close(tic_mem* tic);
void luaapi_open(lua_State* lua);
