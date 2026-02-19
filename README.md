# CHIP-8 Emulator

A CHIP-8 interpreter written in C++. [CHIP-8](https://en.wikipedia.org/wiki/CHIP-8) is an interpreted programming language from the mid-1970s, originally designed for the COSMAC VIP and Telvision DREAM microcomputers. It was made to allow simple game development and is a popular project for learning emulator fundamentals.

![Tetris](resources/tetris.gif)

## References

- **Guide followed:** [Austin Morlan – Building a CHIP-8 Emulator](https://austinmorlan.com/posts/chip8_emulator/)
- **Technical specification:** [Cowgod's CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)

## Dependencies

- [SDL2](https://www.libsdl.org/)

## Build & Run

```bash
make
./chip8 10 <delay> <rom>
```

`<delay>` is an integer controlling the cycle delay (clock speed). Lower values = faster execution.

**Example:**

```bash
./chip8 10 3 tetris.ch8
```

## ROMs

A collection of CHIP-8 games is available [here](https://github.com/dmatlack/chip8/tree/aebb1ae08505d129e56ae61ee08d3193a29a2e1a/roms/games).

## Testing

Tested with [chip8-test-rom](https://github.com/corax89/chip8-test-rom/tree/master) — all opcodes pass.

```bash
./chip8 10 1 test_opcode.ch8
```

![Test Results](resources/opcodes_tested.png)
