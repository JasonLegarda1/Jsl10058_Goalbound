# Goalbound

Goalbound is a top-down soccer action and puzzle game made with C++ and Raylib for the CS3113 final project.

The player must dribble through three stadium levels, kick the ball into flags to open gates, avoid defenders, and score while protecting three lives.

## Controls

- **WASD:** Move
- **Space:** Kick
- **1 / 2 / 3:** Switch between levels
- **Enter:** Start the game or return to the menu
- **Q:** Quit

## Gameplay

- Kick the ball into green flags to open orange gates.
- Avoid patrollers, chasers, and goalkeepers.
- A defender tackle removes one life.
- Score in the goal to advance to the next level.
- Complete all three levels to win.

## Build and Run

Raylib and `pkg-config` must be installed.

```bash
make
make run
```

To remove the compiled executable:

```bash
make clean
```

## Project Structure

- `main.cpp`: Application loop, input, rendering, camera, and scene switching
- `CS3113/`: Entity, Map, Scene, levels, shader, and effects code
- `assets/`: Character, map, audio, and interface assets
- `shaders/`: Spotlight vertex and fragment shaders

## Author

Jason Legarda
