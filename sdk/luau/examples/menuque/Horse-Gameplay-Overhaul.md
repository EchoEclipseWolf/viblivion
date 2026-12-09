# Horse Gameplay Overhaul 1.03

This setup runs qwerty’s original Horse Gameplay Overhaul ESP with Viblivion’s portable AddActorValues and MenuQue addons. Maskar’s LINK 1.4 supplies the in-game settings page.

## Install

1. Extract the update into your Viblivion game directory on Windows or Linux. On Switch, extract the Switch archive at the SD card root. The Switch game directory is `/switch/oblivion/`.
2. Check that the game directory contains `native-mods/add-actor-values/mod.ini` and `native-mods/menuque/mod.ini`. The `res/` directories belong beside those manifests. Keep all three original Horse Gameplay Overhaul directories under `Data/` (`ini/`, `menus/`, and `meshes/`) together with the mod's ESP and BSA. LINK's ESP, BSA, CFG and INI also belong under `Data/`.
3. Enable `LINK.esp` and `Horse Gameplay Overhaul.esp` in the active `Plugins.txt`, one filename per line. Preserve your other enabled plugins. Load your game, open **Options**, choose **Mods** and select **Horse Gameplay Overhaul**.

## Use

Horsemanship starts at 5 on a character without existing Horsemanship experience. The Skills page shows it among your minor skills. Ride a horse you own, then use **H** on foot to whistle for your last-ridden horse. A second whistle within range dismisses the follow package. The mod restricts calling to an exterior area and, by default, to Tamriel. **Left Ctrl** slows a mounted horse. The horse's settings page lets you change the two keys, toggle teleporting and adjust saddlebag capacity.

For a controller, these optional settings bind two button combinations to the mod's default keys in your active `Oblivion.ini`. Merge the entry into the existing Controls section.

```ini
[Controls]
sOBSEGamepadKeys=LB+UP=35,LB+DOWN=29
```

Hold the left shoulder button and press D-pad Up to whistle or interact. Hold the left shoulder button and press D-pad Down for the slow-horse key. The numbers are the DirectInput scan codes selected in LINK.

## Verification

The desktop regression uses the original ESP, BSA, configuration, widget and animation files. Run it from the repository with an existing game, game executable, save and an empty destination path.

```text
python toolchain/obse-compat/test_horse_gameplay.py GAME_DIR GAME_EXE SAVE_FILE NEW_TEST_DIR --link LINK_RELEASE_DIR --horse HORSE_RELEASE_DIR
```

Add `--controller` to exercise mounting, gaits and the whistle with a simulated SDL controller.

The release includes the author's scripts for optional OBME enchantments and EnhancedCamera behavior. Those integrations require their respective providers. Full-game Switch compatibility still needs a hardware run through load, mounting and the menus.
