# Carry Dismembered Ped for PengVIn

Pick up and carry dismembered bodies in GTA VI on Linux, with the game's own **Pick Up** prompt and carry animations.

This is an unofficial PengVIn port of **[Carry Dismembered Ped](https://github.com/TG-guy/CarryDismemberedPed) by [TG-guy](https://github.com/TG-guy)**. The idea, the patch and the research are theirs. If you are on Windows, use the original.

## Install

1. Download **`carry-dismembered-ped-pengvin.zip`** from [Releases](../../releases/latest).
2. Close the game and extract the zip into your mods folder, usually `~/.local/share/PengVIn/mods`. You should end up with `mods/carry-dismembered-ped/mod.toml`.
3. Turn on **Carry Dismembered Ped** in the **Mods** tab of the PengVIn launcher.
4. Start the game, walk up to a dismembered body and use the normal pick up prompt.

Nothing needs to be built. The mod has no settings and no keys of its own.

**To remove it:** delete the `carry-dismembered-ped` folder.

## Requirements

- PengVIn with native mods (mod ABI 1.1 or newer)
- Game version 1.0.2.1

On any other game version the mod changes nothing and says so in its log: `mods/.pengvin/logs/carry-dismembered-ped.log`.

## What it does

The game refuses to let you pick up a body that has lost a limb. The mod changes one 6-byte jump in memory (RVA `0x00D0DA6E`) so that check always passes. It first makes sure the game version and the original bytes match, and it puts the original bytes back when it unloads. No game files are touched.

It doesn't cut anyone up by itself: it works with whatever the game or a gore mod leaves behind.

## Build it yourself

Needs `gcc` and `zip`:

    bash build.sh

The zip ends up in `dist/`. The whole mod is [one C file](src/carry_dismembered_ped.c).

## Credits

- **[TG-guy](https://github.com/TG-guy)**: the original [Carry Dismembered Ped](https://github.com/TG-guy/CarryDismemberedPed) (MIT)
- **swackamole**: PengVIn port, written with AI help (Claude)
- **PengVIn contributors**: the mod header in `include/` (MIT)

## Licence

MIT, the same as the original. See [LICENSE](LICENSE). Not affiliated with Rockstar Games.
