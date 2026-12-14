# TesseraGrid for SerenityOS

A native LibGUI cellular automata workbench. Start with a glider, build a
Wireworld clock, or try a rule of your own. The 96 × 32 board scales with
the window. The application works offline.

This experimental port lives alongside SerenityOS Game of Life. It reuses
the MIT-licensed simulation engine from [TesseraGrid Pocket](https://github.com/HoneyBadgerUniverseLLC/TesseraGrid_HP620LX)
and adds rules, editing, history, snapshots and exports.

![Wireworld with twelve independent circuits at generation six](docs/screenshots/wireworld.png)

In Wireworld, the blue head and red tail travel around each circuit.
The number of occupied cells stays constant.

## On the SerenityOS desktop

![TesseraGrid’s Model menu open on the SerenityOS desktop](docs/screenshots/models.png)

The Model menu offers ten presets and a custom rule editor. Here’s
Brian’s Brain six generations after pressing Random and Run. Green cells
are firing and blue cells are recovering.

![Brian’s Brain with firing and recovering cells](docs/screenshots/brain.png)

## First experiment

1. Open Games → TesseraGrid. Press Space to run the glider, then Space to pause.
2. Choose HighLife in Model. Press Ctrl+G and enter 12 to watch a replicator split.
3. Undo, then choose Wireworld. The blue electron head moves around the diamond and returns after 32 steps.
4. Select Conway's Life and clear the board. Pick Gosper glider gun from Patterns.
   Move the pointer to preview the pattern, click to place it, and press Space.

## Models

| Model | Rule or behavior |
| --- | --- |
| Conway's Life | B3/S23 |
| HighLife | B36/S23 |
| Brian's Brain | Quiet, firing and refractory states |
| Wireworld | Empty, conductor, electron head and tail |
| Langton's Ant | Turn, flip the cell and move. Always wraps |
| Seeds | B2/S |
| Day & Night | B3678/S34678 |
| Replicator | B1357/S1357 |
| Maze | B3/S12345 |
| DryLife | B37/S23 |

Ctrl+U applies a custom birth/survival rule to the current board. For example,
B36/S23 creates cells with three or six neighbors and keeps live cells with
two or three. Each digit from 0 to 8 can appear once in each group.
Nonzero cells become live when converting a multistate model.

## Controls

| Input | Effect |
| --- | --- |
| Click or drag | Cycle the first cell and paint that state |
| Right drag | Erase |
| T / M / Esc | Rotate the stamp, mirror it or return to pencil mode |
| Space / F2 | Run or pause / advance one step |
| Ctrl+G | Advance 1 to 1,000 generations |
| Ctrl+Z / Ctrl+Y | Undo / redo. Each continuous run is one history entry |
| Ctrl+R / R / Ctrl+N | Restore model seed / randomize / clear |
| B | Switch fixed and wrapping edges |
| G / L | Toggle grid / change board colors |
| F1 | Show controls |

In Wireworld, Random creates twelve separate circuits with moving pulses.
Watch the blue heads and red tails travel around the wires. The occupied
cell count stays constant as the signal moves.

Patterns stay selected for repeated placement. Stamps clip at the edge.
Speed offers seven timer intervals from 10 to 1,000 ms. Actual timing
depends on the machine. The status bar counts all nonzero cells.

## Files

The File menu writes to your guest home folder. Saving over a slot or
repeating an export replaces its previous contents.

* TesseraGrid-1.tg through TesseraGrid-3.tg store cells, model, custom rule,
  generation, boundaries, ant position and direction. Loading can be undone.
* TesseraGrid-experiment.csv contains the current population and 500 more
  generations computed on a copy of the board.
* TesseraGrid-board.ppm is a plain PPM image with one pixel per cell.

## Build

Use a separate [SerenityOS](https://github.com/SerenityOS/serenity) checkout.
The port was developed against cd5a471acb6ef15e03f5ebe5526ee5670f5a43b8.
Follow its host prerequisites first. From this directory run

```sh
./check.sh
./integrate.sh ../serenity
cd ../serenity
Meta/serenity.sh run x86_64
```

The integration script copies sources, launcher metadata and both icon sizes,
and adds one Games subdirectory. Repeating it refreshes those files.
Run the host tests with Clang or GCC and sanitizer support. Passing the
SerenityOS source path to check.sh also compiles the GUI with host Clang.
Guest testing requires the SerenityOS build.

## License

MIT. Copyright © 2026 Honey Badger Universe LLC.
