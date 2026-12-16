# Silence Trim Finder

This a local-only web tool for finding silence armor trim. It uses cubiomes library with experimental bedrock support. 

code in cubiomes directory is from https://github.com/Notenlish/cubiomes `silence-experimental` branch.

Windows and WASM builds can be produced with `build.py`:

```bash
python build.py --native  # MinGW/CMake library + silence.exe
python build.py --wasm    # Emscripten module, copied into frontend/public
python build.py           # both
```

The wasm build requires an activated Emscripten SDK with `emcc`/`emcmake` on
`PATH`. Minecraft 26.3 (`MC_26_3`, enum value 35) is supported by the current
module. Its ancient-city loot tables, structure config, template pools and
templates are semantically unchanged from 26.2/1.21.11 (only the JSON/NBT schema
changed), so the existing 26.2 loot table and 1.21.11 jigsaw data are reused.

## Development
Select **World Type → Large Biomes** in the finder for a Java Edition Large
Biomes world. Default remains selected for normal worlds. The choice changes
the biome generator used to check ancient-city locations; searches still run
locally in your browser.

The WASM entry point `find_silence_trims_with_biomes(seed, centerX, centerZ,
rangeX, rangeZ, mc, output, largeBiomes)` accepts `0` for Default and `1` for
Large Biomes. The same function also accepts Bedrock release values
(`MCBE_1_19_0` through `MCBE_1_26_50`), in which case `largeBiomes` is ignored
and the Bedrock ancient-city/chest-loot model is used. Bedrock searches filter
candidate cities with the experimental Deep Dark climate estimate and model
chest loot seeds from earlier modeled city chests in the same chunk; other
structures can shift the population stream, so results remain estimates. The
dedicated `find_silence_trims_bedrock` / `find_ward_trims_bedrock` entry points
are also exported. The original `find_silence_trims` entry point keeps its
default-world behavior. Rebuild with `python build.py --wasm` after changing the
C source.

The frontend includes an Edition selector. Bedrock releases (1.19.0, 1.20.0,
1.21.0, 1.21.90, 1.21.130, 1.26.10, 1.26.30, 1.26.50) use the experimental
Bedrock ancient-city model; World Type is only applied to Java Edition.

this uses emscripten to compile to WASM

https://emscripten.org/docs/getting_started/downloads.html

follow this

on windows, after installing and configuring env variables it might not work in your terminal
thats because windows has like 3 different profiles on VSC for the terminal(powershell, bash and cmd)

I chose bash, as that seemed to cause the least amount of problems.

https://emscripten.org/docs/compiling/Building-Projects.html#cmake-based-projects

this is for building the cubiomes library:

```bash
export CFLAGS="-sALLOW_MEMORY_GROWTH=1"
export LDFLAGS="-sALLOW_MEMORY_GROWTH=1"
emcmake cmake -B build
cmake --build build
```

and then you need to compile ancient_city_silence_find.c with emcc and load the compiled cubiomes library too.

stack size needs to be bigger bcuz cubiomes initializes a bunch of things and 64kb isnt enough

67108864 bytes = 64mb

8388608 bytes = 8mb

```
emcc ancient_city_silence_find.c -L build -lcubiomes_static -fwrapv -lm -sEXPORTED_FUNCTIONS=_find_silence_trims,_find_silence_trims_with_biomes,_find_ward_trims,_searchAncientCityForTrims,_malloc,_free -sEXPORTED_RUNTIME_METHODS=ccall,cwrap,HEAP64 -sINITIAL_MEMORY=67108864 -sSTACK_SIZE=8388608 -sALLOW_MEMORY_GROWTH=1 -sMAXIMUM_MEMORY=2147483648 -O3 -Wall -Wextra -Wpedantic -o ancient.js
```


emcc ancient_city_silence_find.c -L build -lcubiomes_static \
     -fwrapv -lm \
     -sEXPORTED_FUNCTIONS=_find_silence_trims,_find_silence_trims_with_biomes,_find_ward_trims,_searchAncientCityForTrims,_malloc,_free \
     -sEXPORTED_RUNTIME_METHODS=ccall,cwrap,HEAP64 \
     -sALLOW_MEMORY_GROWTH=1 \
     -sMAXIMUM_MEMORY=2147483648 \
     -sSTACK_SIZE=8388608 \
     -Wall -Wextra -Wpedantic \
     -O3 \
     -o ancient.js


run webserver to test index.html with py -m http.server 8000

after that, take the wasm and js files and copy them to frontend/public directory.

run `pnpm install` and `pnpm run dev` to start dev server

to build run `pnpm run build`

## License

MIT


