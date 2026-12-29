# Pong game
Current state : 
  
<img src="resources/cur-state.png" width='400px'>

## Usage

To compile the example, use one of the following depending on your build target...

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
