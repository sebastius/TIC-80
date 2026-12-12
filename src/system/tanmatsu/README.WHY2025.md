# TIC-80 on the WHY2025 badge

This branch builds the Tanmatsu port for the WHY2025 badge as well: the same
ESP32-P4 and the same launcher, but a 720x720 panel and no radio power switch.

```sh
cd project
make build DEVICE=why2025
```

The build uses the badge-bsp with the WHY2025 fixes from
[sebastius/why2025-tanmatsu](https://github.com/sebastius/why2025-tanmatsu)
(`components/badge-bsp`), so it builds from that repository, where this
checkout is the `apps/tanmatsu-tic80` submodule. The app keeps the slug
`com.annejan.tic80`, so carts published as script apps run on it.

## What differs from the Tanmatsu build

- `display.c`: the 720 pixel panel takes TIC-80 at 3x only without the 8 pixel
  side border, so that border is left off and the picture is 720x432. The
  pointer stays over the screen (`keymap.c`).
- `net.c`: `bsp_power_set_radio_state()` answers `ESP_ERR_NOT_SUPPORTED` on a
  board whose radio is always on; that is not a failure.
- `project/sdkconfigs/why2025`, the `why2025` device in `project/Makefile`:
  made with `tools/port_app_to_why2025.py` from the Tanmatsu config.
- `autotest_why.c`, built only with `TIC80_AUTOTEST=1` in the environment:
  types into the console through the BSP's input queue and logs screenshots
  (`SHOT` blocks: a palette and run-length coded indices) and frame timings.

## Keys

The symbol keys are F1 to F6: cross is the code editor, triangle sprites,
square the map, circle sfx, cloud music. Esc goes between the console and the
editors. Fn+arrows move the pointer, Fn+left and right space click, Fn+middle
space latches pointer mode, Fn+Esc goes back to the launcher.
