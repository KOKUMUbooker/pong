# Pong game

A single and two-player arcade game inspired by the original Pong.
Challenge a friend or AI, master your timing, and be the first to reach the winning score.
A full game consists of 5 rounds where.
A player wins a round if they hit the ball out of reach of the opponent.
After completing the 5 rounds, the player with the highest points wins.

## Compiled targets
- You can get native builds in the release section for both windows and linux - https://github.com/KOKUMUbooker/pong/releases
- The wasm target can be accessed from this site - https://pong.bkokumu.com

## Screenshots

|                                      |                                      |
| -------------------------------------| -------------------------------------|
| **Home screen** <br> <img src="readme-assets/home-screen.png" width="400px">      |  **Game screen** <br> <img src="readme-assets/game-screen.png" width="400px">
| **About screen.** <br> <img src="readme-assets/about-screen.png" width="400px">      |  **Help screen.** <br> <img src="readme-assets/help-screen.png" width="400px">
| **Pause menu.** <br> <img src="readme-assets/pause-menu.png" width="400px">     


## Desktop Demo
https://github.com/user-attachments/assets/5720af03-6bb1-4054-8a7e-ec2dfe7739bd

## Wasm Demo
https://github.com/user-attachments/assets/8cca7b19-e236-49ba-bff6-f8bf425fee7b


## Usage

To compile the game, use one of the following depending on your build target...

### Desktop
Ensure you have cmake and ninja installed in your computer.

Run these in the project root

#### For release builds
```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

#### For debug builds
```bash
cmake -S . -B build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
```

### Executable location
`/build/pong.exe` or `/build-debug/pong.exe`

#### Misc : 
The reason for using ninja is to allow creation of `compile_commands.json` in \build that allows for better IDE support in vs code when coupled with these extensions : CMake Tools, C/C++, Cmake

#### Alternatively : (Using visual studio on windows - You'll likely need to have installed "Desktop development with c++" workload in visual studio)
create `build/ ` folder and open terminal from it then run : 
```
cmake ..
```

Once done, open the file with the .sln or .slnx file and make pong the startup project and run it from there.

### Web

Compiling for the web requires the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html):

``` bash
emcmake cmake -S . -B build-wasm -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-wasm
python -m http.server 8000 -d build-wasm
```
