/* SPDX-License-Identifier: MIT
 *
 * Carry Dismembered Ped for PengVIn (GTA VI 1.0.2.1 on Linux).
 *
 * Port of Carry Dismembered Ped by TG-guy (https://github.com/TG-guy/CarryDismemberedPed, MIT):
 * the address, the bytes and how it works are theirs; only the loader side is new here.
 *
 * The game's check for "can this body be picked up" (RVA 0x00D0DA54) looks for severed limbs and
 * refuses with reason 0x4C when there are any. One conditional jump becomes an unconditional one:
 *   0x00D0DA6E: je 0x00D0D987   (0F 84 13 FF FF FF)
 *            -> jmp 0x00D0D987; nop   (E9 14 FF FF FF 90)
 * Only in memory. With another game version or other bytes there, nothing is changed.
 */
#include "pengvin_mod.h"

#include <stdio.h>
#include <string.h>

#define TAG "[CarryDismemberedPed] "
#define GAME_VERSION 0x6AF783D4u
#define JUMP_RVA 0x00D0DA6Eu

static const uint8_t ORIGINAL[6] = { 0x0F, 0x84, 0x13, 0xFF, 0xFF, 0xFF };
static const uint8_t PATCHED[6] = { 0xE9, 0x14, 0xFF, 0xFF, 0xFF, 0x90 };

static pengvin_host_api_t host;
static uintptr_t site;

static void say(pengvin_log_level_t level, const char *text)
{
    pengvin_utf8_t msg = { (const uint8_t *)text, strlen(text) };
    host.log(host.ctx, level, msg);
}

/* The game's own bytes back when the mod goes, if they are still ours. */
static void on_shutdown(uintptr_t user)
{
    (void)user;
    uint8_t now[6];
    if (host.memory.read(site, now, sizeof now) && memcmp(now, PATCHED, sizeof now) == 0
        && host.memory_ext.patch_live(host.memory_ext.ctx, site, PATCHED, ORIGINAL, sizeof ORIGINAL))
        say(PENGVIN_LOG_INFO, TAG "Patch reverted.");
}

__attribute__((visibility("default")))
bool pengvin_mod_entry(const pengvin_host_api_t *api, pengvin_mod_callbacks_t *callbacks)
{
    char text[200];
    if (!api || !callbacks || api->abi_version != PENGVIN_MOD_ABI_VERSION
        || api->size < offsetof(pengvin_host_api_t, memory_ext) + sizeof api->memory_ext
        || callbacks->size < sizeof *callbacks)
        return false;
    memcpy(&host, api, api->size < sizeof host ? api->size : sizeof host);

    if (host.title_timestamp != GAME_VERSION) {
        snprintf(text, sizeof text, TAG "Unsupported game version 0x%08X (expected 0x%08X); patch skipped.",
                 host.title_timestamp, GAME_VERSION);
        say(PENGVIN_LOG_ERROR, text);
        return false;
    }
    site = host.title_base + JUMP_RVA;

    uint8_t now[6];
    if (!host.title_base || !host.memory.read(site, now, sizeof now)) {
        say(PENGVIN_LOG_ERROR, TAG "Target address unreadable; patch skipped.");
        return false;
    }
    if (memcmp(now, PATCHED, sizeof now) == 0) {
        say(PENGVIN_LOG_INFO, TAG "Patch already applied by something else; nothing to do.");
        return true;
    }
    if (memcmp(now, ORIGINAL, sizeof now) != 0) {
        snprintf(text, sizeof text, TAG "Byte mismatch at RVA 0x%08X (%02X %02X %02X %02X %02X %02X); patch skipped.",
                 JUMP_RVA, now[0], now[1], now[2], now[3], now[4], now[5]);
        say(PENGVIN_LOG_ERROR, text);
        return false;
    }

    /* Mods load before the game runs: PengVIn puts staged patches in once all mods are loaded. */
    if (!host.hooks.stage_patch(host.hooks.ctx, site, ORIGINAL, PATCHED, sizeof PATCHED)
        && !host.memory_ext.patch_live(host.memory_ext.ctx, site, ORIGINAL, PATCHED, sizeof PATCHED)) {
        say(PENGVIN_LOG_ERROR, TAG "PengVIn refused the patch; nothing was changed.");
        return false;
    }
    callbacks->shutdown = on_shutdown;
    say(PENGVIN_LOG_INFO, TAG "Dismembered bodies can be picked up now (RVA 0x00D0DA6E).");
    return true;
}
