
# Project description
Ever had to open the Skyrim Magic Effect screen to see what is going on with your character?
Ever overlooked a notification message that flashed by but was important for gameplay?

This project takes SkyrimNet and adds some additional triggers to trigger player-thoughts that should resolve that.
The idea is to make Skyrim basically messageless, because the player character notices all changes in-game and reflects on them.
So that in an ideal scenario, all widgets and all fonts could be removed from the screen for better immersion.

The idea is, not to change anything about what you do in game.  The only change should be more immersion and more responsiveness concerning SkyrimNet player-thoughts, which in turn should be enough to make all other prompts also aware of relevant proceedings.
So everything should play the same, just with an potentially messageless and widgetless interface if you want it that way.

# Compatibility

The current build uses CommonLibSSE-NG 9.1.0 and has been tested successfully on the Steam version of Skyrim 1.6.1170 with SKSE 2.2.6. It is built as an Address Library-compatible, version-independent SKSE plugin. Skyrim 1.7.104, GOG, and Skyrim VR remain untested; the CommonLib upgrade alone does not confirm compatibility with those runtimes.

NOTE:  All testing is done for Sexlab P+.  This one is not a hard requirement or anything, but it's API and responses might be slightly different from the older Sexlab 1.66b, so maybe some deterioration of quality or some missing features might happen on systems still running the old 1.66b version.  Sorry for any inconvenience this may cause.

# Installation and requirements

SkyrimNet is the only direct mod requirement. Its own requirements must also be installed and working:

* [Skyrim Script Extender (SKSE)](https://skse.silverlock.org/)
* [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)
* [powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854)
* [PapyrusUtil SE](https://www.nexusmods.com/skyrimspecialedition/mods/13048)
* [Latest Microsoft Visual C++ Redistributable](https://learn.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist?view=msvc-170)
* [Native EditorID Fix](https://www.nexusmods.com/skyrimspecialedition/mods/85260)
* [Prisma UI](https://www.nexusmods.com/skyrimspecialedition/mods/148718)

The other mods mentioned below are optional. SNMI does not modify them; it listens for their events or reads their state when they are present.

Version 0.6.12 and later supports both the legacy SkyrimNet trigger layout used through beta25 RC6 and the external content-plugin layout introduced in beta25 RC7. Both layouts are included in the same archive; no installer choice or manual migration is required.

# Recent changes

Version 0.7.4 includes null-caster crash fixes, SLO Aroused NG thoughts with contributor attribution, additional Devious Devices effects, and thoughts delayed until a period of silence. See the [0.7.4 release notes](docs/release-notes/0.7.4.md) for changes since 0.7.3.

* Migrated from the obsolete CommonLib vcpkg port to upstream CommonLibSSE-NG 9.1.0, pinned as a Git submodule for reproducible builds and future Skyrim 1.7.x support.
* Important and normal thoughts that occur during player dialogue are queued and played afterwards. Queued literal and background thoughts are discarded. Individual call sites may instead discard a thought or process it immediately, and the queues are cleared when a game is loaded or started.
* Recent player thoughts from the preceding five minutes are included as context to improve continuity between successive SkyrimNet responses.
* Added HUD-notification handling for events that do not expose a more useful native event, including gag restrictions, surrender, missing pickaxes, fishing failures, insufficient gold, and supported arousal notifications.
* Added player worn-equipment tracking, including immediate AND transparency/flashing observations and better identification of relevant worn items.
* Expanded YPS handling for hair, cosmetics, stockings, nails, care products, fashion addiction, foot conditions, and heel-training status. YPS thoughts are suppressed during SexLab scenes.
* Expanded SLAC handling for player-involved scene starts, stage changes, scene endings, and approaching creatures, with filtering and cooldowns to reduce unrelated or repeated thoughts.
* Expanded active-magic-effect handling, including additional restraint, hood, bimbo-corruption, and cum-effect cases.

# How does it work?  

It's a simple project.  It just hooks into magic effect changes and mod broadcasts from other mods (or the base game), and if something
relevant shows up, we trigger a player-thought response.  
Any other prompts from SkyrimNet are aware of the player-thoughts.  So SkyrimNet might pick up on the additional
information as well, without extra code.  Minimal invasiveness and a gentle conflict-free and overwrite-free presence in your load order is the goal.


# Supported mods

Support is intentionally selective rather than complete. SNMI does not modify these mods; it observes their exposed events, state, equipment, or magic effects and turns selected changes into SkyrimNet player thoughts.

* [YPS Fashion](https://www.loverslab.com/files/file/2583-immersive-hair-growth-and-styling-yps-devious-immersive-fashion-2025-06-08/): relays YPS's own thoughts, and comments on hair length and dye changes, makeup, nail polish, stockings, piercings, fashion addiction, foot conditions, heel training, and YPS movement penalties. YPS thoughts are suppressed during SexLab scenes. To avoid duplicate voice lines, set YPS's built-in thought volume to zero and reduce its thought frequency.
* [Milk Mod Economy (MME)](https://www.loverslab.com/files/file/6103-milk-mod-economy-se/): reports milk fullness changes, Lactacid changes, milk-pump use, and Maid-level progress.
* SLO Aroused NG: reports selected increases in arousal and a return to low arousal, with available contributor information and separate 180-second cooldowns for each thought type. The current implementation also displays an arousal breakdown on the HUD after each completed periodic sample, including when debug logging is disabled. Other arousal implementations are not supported by this polling integration.
* [Advanced Nudity Detection (AND)](https://www.nexusmods.com/skyrimspecialedition/mods/165289): reports changes to nudity, partial nudity, modesty, and flashing-risk states; worn equipment is also scanned to identify relevant transparent and flash-risk items.
* [SexLab Sexual Fame Reloaded (SLSF)](https://www.loverslab.com/files/file/35874-sexlab-sexual-fame-reloaded/): monitors significant increases and decreases in the tracked fame categories and produces a combined response when appropriate.
* [Battle Fuck](https://www.loverslab.com/files/file/18241-battle-fuck/): comments on player struggle events.
  - Compatibility has been tested only with SexLab P+ and [this new 2026-11-15 version of the SLP+ patch](https://www.loverslab.com/topic/171298-battle-fuck/page/34/#findComment-7445207).
* [SexLab Body Search](https://www.loverslab.com/files/file/9318-sexlab-body-search/): comments when a player body-search scene begins.
* Devious Devices, Unforgiving Devices, and Unforgiving Skyrim: reacts to supported device equip/remove events, sentient-device dialogue, device struggles and falls, and blocked inventory, magic, or quick-access hotkeys. Selected restraint, gag, drool, tear, and similar magic effects are also recognized.
* [SexLab Aroused Creatures (SLAC)](https://www.loverslab.com/files/file/6022-sexlab-aroused-creatures-se-2026-02-20/): handles player-involved scene starts, stage changes, scene endings, and approaching-creature events, with player filtering and cooldowns to limit repeated thoughts.
* [SL Survival](https://www.loverslab.com/blogs/entry/20175-sl-survival/): comments on becoming barefoot or shod again, and on Bikini Curse and related out-of-breath effects.
* [Spank That Ass (STA)](https://www.loverslab.com/blogs/entry/20176-spank-that-ass/): reacts to the run-up-and-spank broadcast.
* [The Ancient Profession](https://www.loverslab.com/files/file/11556-the-ancient-profession-2024-06-24/): comments on the generic freelance-work scene.
* [SexLab Jail Rape](https://www.loverslab.com/files/file/9111-sexlab-jail-rape/): reacts to player scene starts, position changes, and later stages, with a short stage-thought cooldown.
* [Devious Followers](https://www.loverslab.com/files/file/44435-devious-followers-203-2025/): comments when the player's resistance is reduced.
* [Licenses - Player Oppression](https://www.nexusmods.com/skyrimspecialedition/mods/110418?tab=description): reacts to guard bounty pursuit and resolution, license or permit acquisition, and the application or removal of the magic-suppression effect. License thoughts can be disabled in the SNMI INI.
* iNeed: monitors hunger, thirst, and fatigue level changes; reacts to refilling waterskins and entering or leaving water.
* Bathing in Skyrim: comments when the player becomes very dirty, is partially cleaned by swimming, or becomes fully clean after bathing. Dirt-status thoughts can be disabled in the SNMI INI. The separate bathing-start thought has no dedicated configuration switch.
* Creature Summoner: comments when the player summons a supported creature.
* Some basic support for the SE Version of the Apropos 2 mod (from the LL forum:  https://www.loverslab.com/topic/136768-apropos-2-for-sse/),
* SexLab P+: tracks player-involved scene boundaries to avoid out-of-place clothing and fashion thoughts, and recognizes supported cum-effect application and removal.
* Vanilla Skyrim: comments on selected diseases and cures (currently including Stomach Rot), and on using supported furniture such as blacksmith forges, tanning racks, and grindstones. Furniture thoughts use type-specific cooldowns.

Note, that as said, there are only minimal gentle changes, nothing big or invasive.  And none of them are required in any form.  I add more stuff, as I play along and find something is missing and more response from SkyrimNet would be appropriate here and there.  Not a very systematic or completionist approach, but rather picking up stuff here and there.



# Usage/Configuration

The mod includes a configuration file at `SKSE/Plugins/SkyrimNetMessagelessImmersion.ini`. Settings are read when the plugin loads; restart the game after editing them. Section and key names are case-insensitive. There is no MCM.

The following switches in `[Thoughts]` work and accept `1` (enabled) or `0` (disabled). All are enabled in the supplied INI:

| Setting | Controls |
| --- | --- |
| `EnableMilkThoughts` | Milk Mod Economy thoughts. |
| `EnableLicensesPlayerOppressionThoughts` | Supported Licenses - Player Oppression event thoughts. |
| `EnablePlayerDirtThoughts` | Dirt-status changes and spontaneous dirt complaints; does not disable the separate bathing-start thought. |
| `EnableANDNudityThoughts` | AND nudity and modesty thoughts. |
| `EnableDirectPushOfYPSThoughtsToSkyrimNetPlayerThoughts` | Relaying YPS's own `YPS_ThoughtEvent` text; does not disable all SNMI fashion observations. |
| `enableSLSFthoughts` | SLSF Reloaded fame thoughts. |
| `EnableConstantWhining` | Spontaneous status complaints after silence; does not disable event-driven thoughts or the separate queue of delayed thoughts. |

Additional working settings:

| Section | Setting | Supplied value and behavior |
| --- | --- | --- |
| `[General]` | `ConfigVersion` | SNMI release that shipped the INI. Versions below `0.7.5` and missing or invalid values show a startup warning. Recognized settings still load. |
| `[General]` | `EnablePlugin` | `1` enables SNMI and is the default when omitted. `0` disables gameplay functionality while retaining startup logging, config loading, and no-op Papyrus bindings. Restart the game after editing. |
| `[General]` | `DebugLogging` | `1` enables verbose native logging and the bridge's guarded Papyrus traces. `0` limits native logging to warnings/errors after startup configuration and disables those traces. If omitted, defaults to `0`. It does not disable HUD reports or character-name-dependent debug popups. |
| `[Thoughts]` | `SLSFthoughtThreshold` | `5`: minimum absolute fame change per category since the previous check. `0` allows any change; negative values fall back to `5`. |
| `[Thoughts]` | `SLSFthoughtCooldown` | `300`: shared cooldown between fame thoughts, in seconds. `0` disables it; negative values fall back to `300`. |
| `[Timing]` | `UpdateInterval` | `5`: periodic check interval in whole seconds. Values below `1` are treated as `1`. |
| `[Timing]` | `SilenceRequiredBeforeSpontaneousStatusWhining` | `90`: seconds since the last SNMI thought submission or periodic dialogue check before spontaneous complaints are eligible. Accepts non-negative whole numbers; invalid values fall back to `90`. The character name `Lillith` currently overrides this to `20`. |

`EnableAproposThoughts` under `[Thoughts]` controls thoughts about worsening or healing Apropos2 wear and defaults to `1`. Recurring wear complaints have their own switch, `EnableConstantWhiningAboutApropos`.

Most other behavior remains hard-coded, including character-name-dependent debug behavior for `Lillith`. The silence setting does not change fixed delays such as the 19-second delay for YPS style-change thoughts.

If you want, you can disable e.g. the background thought channel. On SkyrimNet beta25 RC7 or later, disable or edit it through the `johnsonjoe1.snmi` external plugin in SkyrimNet's dashboard. On RC6 or earlier, delete or edit `SKSE/Plugins/SkyrimNet/config/triggers/SNMI_Pump_BACKGROUNDCHANNEL_PlayerThought.yaml`.

# Contributing guidelines
You really want to help?  Great!  There are no rules.  Do what you want and can.  

# License
SkyrimNet Messageless Immersion is licensed under `GPL-3.0-or-later`. See [LICENSE](LICENSE) for the complete license text. Third-party components, including CommonLibSSE-NG, remain subject to their respective licenses and exceptions.

# Credits
I took the template from https://github.com/Monitor221hz/CommonLibSSE-NG-Template-Plugin
So all credit goes to whoever contributes there and is credited there.

# Technical information for mod developers on how to compile this stuff

CommonLibSSE-NG 9.1.0 (commit `a898f469851c464d05137bb74b069dd234897643`) is pinned as a Git submodule. After cloning or updating this repository, initialize it and its nested OpenVR submodule before configuring the project:

```powershell
git submodule update --init --recursive
cmake --preset build-release-msvc
cmake --build --preset release-msvc
```

The build requires Visual Studio 2022 with Desktop development with C++, CMake, Ninja, and a `VCPKG_ROOT` environment variable pointing to vcpkg. The vcpkg manifest installs the remaining build dependencies from the baseline pinned in `vcpkg-configuration.json`.

Thanks!
