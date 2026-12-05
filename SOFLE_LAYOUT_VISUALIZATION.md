# Sofle Keyboard - Layout Visualization

This document shows the Sofle layout that is in [`current-sofle.vil`](current-sofle.vil).
The Sofle uses Vial firmware. To put the layout on the keyboard, load the file in Vial with **File > Load saved layout**.

The images show the characters that the Finnish OS keyboard layout makes.
On a different OS layout, the symbol keys make different characters.

## How to read the images

- A white key sends the character or the function on its legend.
- A light gray key is a modifier or an editing key.
- A light blue key changes the layer. The dark blue key is the key that you hold for the layer in the image.
- A gray key with a dashed outline has no assignment on that layer. It does the same as on the base layer.

## Layers

| Layer | Name | How to get to it |
|-------|------|------------------|
| 0 | Base | Default layer |
| 1 | Symbols | Hold `L1` on the left thumb |
| 2 | Function and navigation | Hold `L2` on the right thumb |
| 3 | Numbers and math | Hold `L3` on the right thumb. Double tap `L3` to lock the layer. |
| 4 | Game shift | Hold `L4` on the left thumb while layer 9 is on |
| 5 | Game numpad | Hold `L5` on the left thumb while layer 9 is on |
| 9 | Game | Press Esc + § + 1 + 0 at the same time. Do it again to go back. |

Layers 6 to 8 are empty.

### Layer 0: Base

![Layer 0: Base](images/sofle/layer-0.svg)

- QWERTY with a number row.
- `Esc` is on the two top keys of the left outer column.
- The two inner keys next to the bottom row are `Vol−` and `Vol+`. This keyboard has switches in these positions, not encoders.
- `L1` and `L2` change the layer only while you hold them. They send nothing when you tap them.
- `L3` is a tap dance key. Hold it for layer 3, or double tap it to lock layer 3. Double tap it again to go back.
- The base layer has no `å` key.

### Layer 1: Symbols

![Layer 1: Symbols](images/sofle/layer-1.svg)

- The left hand has the brackets in pairs: `{ }`, `[ ]`, `( )`, and `< >`.
- The right hand has punctuation on the home row and operators on the bottom row.
- `^`, `~`, and `` ` `` are dead keys in the Finnish OS layout. Press `Space` after them to get the character alone.

### Layer 2: Function and navigation

![Layer 2: Function and navigation](images/sofle/layer-2.svg)

- `F1` to `F10` are on the top letter row. `F11` and `F12` are on the left home row.
- The arrow keys are on the right home row in the order left, down, up, right.
- `Home`, `End`, `Undo`, `Again`, and Shift+Tab are below the arrow keys.
- `PgUp`, `PgDn`, and `Del` are in the two right outer columns.
- The left hand has `? : ;`, the quote characters, and `< >`.

### Layer 3: Numbers and math

![Layer 3: Numbers and math](images/sofle/layer-3.svg)

- The numbers are on the top letter row, one row below the number row.
- The left home row has the numeric keypad operators.
- The right home row has `% ^ & | ( )`.

### Layer 4: Game shift

![Layer 4: Game shift](images/sofle/layer-4.svg)

- The left hand sends the keys of the right hand, so that you can bind them in a game without releasing the mouse.
- The number row sends `6` to `0`. `Q E R T` send `Y I O P`. `F G` send `L Ö`. `Z X C V B` send `N M , . -`.
- `W A S D` do not change, so that you can move while you hold `L4`.
- `Shift`, `Ctrl`, and `Alt` work together with `L4`. For example, `Shift` + `L4` + `1` sends `Shift` + `6`.

### Layer 5: Game numpad

![Layer 5: Game numpad](images/sofle/layer-5.svg)

- The left hand sends numeric keypad keys. A game sees them as different keys from the number row.
- The number row sends numpad `1` to `5`. `Q E R T` send numpad `6` to `9`. `F G` send numpad `0` and `.`. `Z X C V` send numpad `/ * - +`.
- `W A S D` and `B` do not change.
- Num Lock must be on. If Num Lock is off, the numpad keys send navigation keys (`End`, `↓`, and others) instead of numbers.

### Layer 9: Game

![Layer 9: Game](images/sofle/layer-9.svg)

- All keys are the same as on the base layer, except two on the left thumb: `L1` becomes `L4`, and `GUI` becomes `L5`. Hold them for layers 4 and 5.
- `L2` and `L3` on the right thumb continue to work.

## Combos and tap dances

- **Combo 0:** Esc + § + 1 + 0 toggles layer 9. These are the four corner keys of the number row.
- **Tap dance 3:** hold for layer 3 (`MO(3)`), double tap to toggle layer 3 (`TG(3)`). The tapping term is 200 ms. The `L3` key on the right thumb uses it.

## Firmware and lighting

The Sofle uses custom Vial firmware from [`sofle/keymap`](sofle/keymap). It is the Keebart Vial keymap with a lighting color for each layer ([`layer_lights.c`](sofle/keymap/layer_lights.c)):

| Layer | Lighting |
|-------|----------|
| 0 Base | All keys white |
| 1 Symbols | Purple |
| 2 Function and navigation | Green |
| 3 Numbers and math | Blue |
| 4 Game shift | Yellow |
| 5 Game numpad | Cyan |
| 9 Game | The RGB effect that is set in Vial |

On layers 1 to 5, only the keys that have a keycode on that layer are lit. A held layer shows its color also when the game layer is on.
The brightness setting in Vial controls all colors. The firmware limits the brightness to 50 of 255, the same as the firmware that came on the keyboard.

The workflow **Build Sofle firmware** builds the firmware when `sofle/` changes. Get the `.uf2` file from the `sofle-firmware` artifact of the run.

### Flash the firmware

Flashing a new firmware build resets the keymap. Make sure that `current-sofle.vil` is up to date before you start.

1. Disconnect the cable between the halves.
2. Hold the outer key of the top row (`Esc` on the left half, `§` on the right half) and connect that half to the computer. A drive with the name `RPI-RP2` appears. This also erases the keymap and the lighting settings on that half.
   If the drive does not appear, use the two holes on the bottom of the half: hold **BOOT**, push and release **RESET**, then release **BOOT**.
3. Copy the `.uf2` file to the drive. The half restarts when the copy is complete.
4. Do steps 2 and 3 for the other half.
5. Connect the halves again and connect the left half to the computer.
6. In Vial, load `current-sofle.vil` with **File > Load saved layout**. If Vial asks you to unlock the keyboard, hold the outer keys of the top row on the two halves.
7. Make sure that the RGB effect in Vial is correct. The game layer uses it.

## Update the images

The script [`scripts/render_sofle_layout.py`](scripts/render_sofle_layout.py) makes the images from `current-sofle.vil`.
It needs Python 3 and no other packages.

1. Save the layout in Vial to `current-sofle.vil`.
2. Run `python scripts/render_sofle_layout.py`.
3. If the layers changed, update the layer names in `LAYERS` at the top of the script and the notes in this document.
4. Commit the `.vil` file and the files in `images/sofle/`.

The script stops with an error if the layout has a keycode that the script cannot name.
Add the keycode to the tables at the top of the script.
