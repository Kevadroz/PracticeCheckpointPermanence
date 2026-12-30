## 2.0.0-prerelease.9 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-prerelease.9) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-prerelease.9) )
- The export and import buttons now start the file picker in the home directory (also fixed a crash on mac when pressing the export buttons due to a Geode bug)
- Fixed the "Reset on Switch" setting causing a softlock when switching from the End Screen

## 2.0.0-prerelease.8 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-prerelease.8) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-prerelease.8) )
- Fixed level attempts getting wiped for some people

## 2.0.0-prerelease.7 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-prerelease.7) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-prerelease.7) )
- Fixed some GD settings being overriden by the persistent checkpoints
- Added an experimental setting to update the player colors stored in a checkpoint to the current ones by recreating all colors from a startpos

## 2.0.0-prerelease.6 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-prerelease.6) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-prerelease.6) )
- Fixed exiting practice mode while a degraded checkpoint is active restarting from the checkpoint.
- Degraded checkpoint improvements (restart stuff + camera position)
- Enable fallback mode for load errors caused by level ID mismatches

## 2.0.0-prerelease.5 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-prerelease.5) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-prerelease.5) )
- Added links for a website (not up yet) and the discord server
- Fixed the Save Manager causing a desync if it deletes the current level

## 2.0.0-prerelease.4 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-prerelease.4) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-prerelease.4) )
- Fixed attempt count being lowered incorrectly when switching checkpoints while dead \[[Issue #77](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/77)\]
- Remove redundant code that created trouble for mod compatibility

## 2.0.0-prerelease.3 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-prerelease.3) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-prerelease.3) )
- Fixed practice checkpoints being cleared when starting from a startpos \[[Issue #82](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/82)\]

## 2.0.0-prerelease.2 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-prerelease.2) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-prerelease.2) )
- Fixed levels that start at a startpos crashing the game \[[Issue #81](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/81)\]

## 2.0.0-prerelease.1 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-prerelease.1) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-prerelease.1) )
- Fix save importing placing the save file with the wrong level id
- Add compatibility with start pos switchers (including the vanilla one)
- Fix attempt count being lowered incorrectly when switching checkpoints without restarting the attempt \[[Issue #77](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/77)\]

## 2.0.0-beta.5 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-beta.5) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-beta.5) )
- Fix editor levels failing to export from the checkpoint manager \[[Issue #76](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/76)\]

## 2.0.0-beta.4 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-beta.4) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-beta.4) )
- Fix 32 bit Android support \[[Issue #75](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/75)\]
- Fix ghost activated checkpoints not being removable with the ui buttons \[[Issue #75](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/75)\]
- Fix broken practice button opacity on some platforms \[[Issue #75](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/75)\]

## 2.0.0-beta.3 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-beta.3) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-beta.3) )
- Fix startposes loading twice \[[Issue #73](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/73)\]
- Improvements to degraded checkpoints

## 2.0.0-beta.2 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-beta.2) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-beta.2) )
- Fix some incomplete verifications causing some layers to not load at all

## 2.0.0-beta.1 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-beta.1) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-beta.1) )
- Implement ldm <--> hdm save layer transfer \[[Issue #15](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/15)\]
- Improve Save format and fallback data

## 2.0.0-alpha.6 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-alpha.6) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-alpha.6) )
- Improve error handling on import / export

## 2.0.0-alpha.5 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-alpha.5) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-alpha.5) )
- Added Save sharing (import and export layers) \[[Issue #57](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/57)\]
- Fixed disabling practice mode on Integrated Normal Mode increasing the attempt count twice \[[PR #66](https://github.com/Kevadroz/PracticeCheckpointPermanence/pull/66), by [0x5abe](https://github.com/0x5abe)\]

## 2.0.0-alpha.4 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-alpha.4) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-alpha.4) )
- Added settings to control immediate restart on checkpoint switch \[[Issue #63](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/63)\]
- Set missing Node IDs \[[Issue #61](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/61)\]
- Migrated all labels to `geode::Label`

## 2.0.0-alpha.3 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v2.0.0-alpha.3) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v2.0.0-alpha.3) )
- Ported to GD 2.2091 and Geode 6
- Switched versioning to a propper MAJOR.MINOR.PATCH
- It's now possible to modify layers in fallback mode (also removed fallback resaving)
- Checkpoints loaded in fallback mode now become "degraded", having a distinctive icon
- Added the ability to color the checkpoints (manually and automatically)
- Fixed the keybinds being able to desynchronize the Checkpoint Manager \[[Issue #60](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/60)\]
- Switcher labels can now be individually disabled and move closer to the center when the icon and arrows have 0 opacity (both active and inactive) \[[Issue #46](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/46)\]
- The Checkpoint Manager and Pause Menu now hide for a bit when switching checkpoints \[[Issue #59](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/59)\]
- Added an option to move the practice buttons away from the vanilla buttons \[[Issue #10](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/10)\]
- Split Showing checkpoints in the progress bar in Intergrated Normal Mode into it's own setting

## 1.4.5 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.4.5) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.4.5) )
- Fix Incompatibility with "Labeled Checkpoints" \[[Issue #54](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/54)\]
- Added the ability to switch checkpoints on the Level End Screen \[[Issue #41](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/41)\]
- The "Reset Attempts" option now also resets jumps \[[Issue #49](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/49)\]

## 1.4.4 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.4.4) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.4.4) )
- Disabled iOS Support.
- Readded editor level support \[[Issue #37](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/37)\]
- Disable switcher keybinds when there are no checkpoints in the current save layer \[[Issue #40](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/40)\]
- Updated BPUI Integration \[[PR #48](https://github.com/Kevadroz/PracticeCheckpointPermanence/pull/48), by [Naxrin](https://github.com/Naxrin)\]

## 1.4.3 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.4.3) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.4.3) )
- Changed the "Delete Saved Checkpoints with the level" setting to be off by default
- Fix Checkpoint Manager button not appearing in the Pause Menu with QOLMod's Level Edit Hack \[[Issue #33](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/33)\]

## 1.4.2 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.4.2) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.4.2) )
- Fix saved lists screen crashing on load \[[Issue #32](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/32)\]
- Marked "Checkpoint Switcher" as incompatible \[[Issue #31](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/31)\]
- Reenable iOS support with a warning (crash NOT fixed)
- Changed the format of the changelog a bit

## 1.4.1 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.4.1) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.4.1) )
- Updated mod description
- Added a donation link

## 1.4.0 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.4.0) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.4.0) )
- Migrate to Geometry Dash 2.2081 and Geode v5
- Added a Save Manager, me is hapi \[[Issue #5](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/5)\]
- Added experimental Fallback Mode, it's a bit broken sometimes right now \[[Issue #17](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/17)\]
- Added the ability to swap between normal mode and practice mode by swapping checkpoints \[[Issue #22](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/22)\]
- Added the ability to name checkpoints \[[Issue #24](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/24)\]
- Added the load error and the current checkpoint name to the switcher menu
- Disabled the mod for editor levels since it wasn't really usable (this also changes the location of the other save files)
- Newly placed checkpoints are now fully opaque to help with placement \[[Issue #27](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/27)\]
- Now when you delete a level the checkpoint saves of that level are also deleted (configurable) \[[Issue #25](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/25)\]
- Added handling for invalid save files
- When placing a persistent checkpoint the auto checkpoints will be supressed for a configurable amount of time (default 3 seconds)
- Fixed the buttons in the Checkpoint Manager list being clickable outside the list
- Keep level attempt count the same when swapping between persistent checkpoints \[[Issue #21](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/21)\]
- Make the active checkpoint be on top of the others on the progress bar
- Changed the default value of the setting "Reset Attempts" to false
- Add an option to disable the switcher \[[Issue #23](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/23)\]
- Changed the default keybinds to use Shift instead of Alt to reduce conflicts with external programs such as Nvidia overlay (suggesetd by elniel on Discord)
- Rearranged some settings

## 1.3.3 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.3.3) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.3.3) )
- Make the last placed persistent checkpoint be "ghost" active until switching to another checkpoint or placing a regular checkpoint \[[Issue #20](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/20)\]
- Added an option to change the position of the practice buttons to above and below the vanilla ones \[[Issue #16](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/16)\]
- The "Reset Attempts" now also resets the attempts when restarting from the last checkpoint in the Level End Screen \[[Issue #18](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/18)\]
- Added an option to change the opacity of the active checkpoint \[[Issue #19](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/19)\]
- Switching between checkpoints no longer incements the attempt counter \[[Issue #21](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/21)\]

## 1.3.2 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.3.2) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.3.2) )
- You can now force load checkpoints in the Checkpoint Manager if there's an error \[[Issue #13](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/13)\]
- The attempts are no longer saved in the checkpoints, now the attempt counter is reset to one (configurable) \[[Issue #14](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/14)\]

## 1.3.1 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.3.1) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.3.1) )
- Fixed the switcher not using the opacity settings if the active and inactive values were the same \[[Issue #12](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/12)\]

## 1.3.0 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.3.0) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.3.0) )
- Better Platform & Practice Config UI compatibility \[[PR #9](https://github.com/Kevadroz/PracticeCheckpointPermanence/pull/9), by [Naxrin](https://github.com/Naxrin), [requested here](https://github.com/Naxrin/Better-PUI/issues/2)\]
- Added a setting for decimal precision for percentages
- Added an option to disable auto checkpoints when a persistent checkpoint is active (enabled by default)
- Fixed crash on playing an editor level on some setups \[[Issue #8](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/8)\]
- Fix Checkpoint Manager button not updating the menu layout in the pause menu
- Fix Mod Previews
- Improved memory usage a bit

## 1.2.3 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.2.3) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.2.3) )
- Added support for Mod Previews
- Fix crash with Platformer Saves \[[Issue #3](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/3)\]
- Fixed compat with mods that start levels in practice mode

## 1.2.2 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.2.2) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.2.2) )
- Add Mod tags
- Replace `path::string()` with `string::pathToString()`

## 1.2.1 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.2.1) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.2.1) )
- Fix crash on online levels

## 1.2.0 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.2.0) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.2.0) )
- Added Mac and iOS support \[[PR #2](https://github.com/Kevadroz/PracticeCheckpointPermanence/pull/2) by [hiimjasmine00](https://github.com/hiimjasmine00) and [RayDeeUx
](https://github.com/RayDeeUx)\]
- Added Persistent Checkpoints to the Progress bar
- When a save cannot be loaded the switcher will turn red with a short message and the pcp manager will now have a description of the problem
- Fixed new checkpoints not getting inserted in the correct position on classic mode on some conditions

## 1.1.0 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.1.0) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.1.0) )
- Added Android support
- Added scale options for the switcher in the Practice Options menu
- Added opacity options for the switcher \[[Issue #1](https://github.com/Kevadroz/PracticeCheckpointPermanence/issues/1)\]
- Fix practice buttons not following the opacity setting properly
- Fixed a potential crash with mods that start levels in practice mode

## 1.0.2 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.0.2) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.0.2) )
Fix Practice UI Config dragging the layer instead of the switcher

## 1.0.1 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.0.1) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.0.1) )
- Removed Android from the supported versions

## 1.0.0 ( [Release](https://github.com/Kevadroz/PracticeCheckpointPermanence/releases/tag/v1.0.0) | [Source](https://github.com/Kevadroz/PracticeCheckpointPermanence/tree/v1.0.0) )
- Released!!! 🥳 🥳 🥳
