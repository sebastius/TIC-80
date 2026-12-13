// MIT License (as TIC-80)
//
// Lua state for the Tanmatsu and the WHY2025 badge, with its memory in PSRAM.
// ESP-IDF's malloc keeps blocks below CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL in
// internal RAM, and Lua's objects are nearly all that small: a cart that builds
// a lot of them, or the Fennel compiler, used up internal RAM and the WiFi
// driver's receive path (ESP-Hosted) then asserted. Internal RAM stays for the
// drivers; Lua falls back to it only when PSRAM is full.

#include <stdlib.h>

#include "esp_heap_caps.h"
#include "lauxlib.h"
#include "lua.h"

static void* tic_tanmatsu_lua_alloc(void* ud, void* ptr, size_t osize, size_t nsize)
{
    (void)ud;
    (void)osize;
    if(nsize == 0)
    {
        heap_caps_free(ptr);
        return NULL;
    }
    void* p = heap_caps_realloc(ptr, nsize, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if(p == NULL)
        p = heap_caps_realloc(ptr, nsize, MALLOC_CAP_8BIT);
    return p;
}

static int tic_tanmatsu_lua_panic(lua_State* L)
{
    const char* msg = lua_tostring(L, -1);
    lua_writestringerror("PANIC: unprotected error in call to Lua API (%s)\n", msg ? msg : "error object is not a string");
    return 0;
}

lua_State* tic_tanmatsu_lua_newstate(void)
{
    lua_State* L = lua_newstate(tic_tanmatsu_lua_alloc, NULL);
    if(L != NULL)
        lua_atpanic(L, tic_tanmatsu_lua_panic);
    return L;
}
