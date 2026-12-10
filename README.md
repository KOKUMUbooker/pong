# A simple pong game
Current state : 
  
<img src="resources/cur-state.png" width='400px'>

## Usage

To compile the example, use one of the following depending on your build target...

### Desktop
Ensure you have cmake and ninja installed in your computer.

Run these in the project root

```bash
cmake -S . -B build -G Ninja
cmake --build build --config Release
```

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
mkdir build
cd build
emcmake cmake .. -DPLATFORM=Web -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXECUTABLE_SUFFIX=".html"
emmake make
```
