# The graphics card pilot

`gpu-bench` draws the pictures of a run with the graphics card, and not with the CPU. It gives the time of the card with
Vulkan and with Direct3D 12. It also compares each picture with the picture of the CPU. The game does not use this code: its renderer on the card is `native/platform/fine_card.c`.
[`docs/picture-pilots.md`](../../../docs/picture-pilots.md), "The graphics card", has the results.

| File | It has |
|---|---|
| `gpu_bench.c` | The program. It makes triangles from the commands of the PS1, and it draws them with the GPU interface of SDL3. |
| `fine.hlsl` | The shader. The two interfaces use the same source. |
| `hlsl.c` | The compiler of Windows for the shader of Direct3D 12. |

## Use it

Do these steps in the root folder of the repo. `build/native/win` is a build folder of the native program.

1. Make a capture. It has data of your disc, so keep it in `build/`.

   ```
   build/native/win/dragon-seeds --data DATA --disc "DISC" --input native/tests/demo-us.txt --frames 4600 --ratio 21:9 --resolution 9 --render-capture build/demo.cap
   ```

2. Copy the shader to a folder in `build/`, and compile it for Vulkan. `glslangValidator` is in the package
   `glslang-tools` of Ubuntu.

   ```
   mkdir -p build/shaders && cp tools/native/gpu_bench/fine.hlsl build/shaders/
   glslangValidator -D -V --target-env vulkan1.0 -e main -S vert -DVERTEX=1 -o build/shaders/fine.vert.spv build/shaders/fine.hlsl
   glslangValidator -D -V --target-env vulkan1.0 -e main -S frag -DFRAGMENT=1 -o build/shaders/fine.frag.spv build/shaders/fine.hlsl
   ```

3. Build the program: `cmake --build build/native/win --target gpu-bench`.
4. Run it one time for each interface. Do not run other programs at the same time.

   ```
   build/native/win/gpu-bench build/demo.cap --shaders build/shaders --driver vulkan
   build/native/win/gpu-bench build/demo.cap --shaders build/shaders --driver direct3d12
   ```

`--scale` sets the resolution, from 1 to 9. `--step 4` takes each fourth picture. `--low-power` selects the graphics part of the
processor. `--picture NAME` writes the two pictures as BMP files.

## The columns

| Column | Meaning |
|---|---|
| `model_ms` | The time of the CPU renderer, with all threads. It is the best of 5. |
| `make_ms` | The time to make the triangles from the commands |
| `card_ms` | The time of one picture on the card, as the mean of 60. It includes the copy of the VRAM to the card. |
| `one_ms` | The time of one picture alone, from the first command to the end. It is the best of 5. |
| `wrong_percent` | The part of the pixels with a color that is more than one step (of 32) from the color of the CPU |
| `not_drawn` | The count of lines and of commands with a mask bit. The pilot does not draw them correctly. |

## Limits

- It does not draw lines, and it does not use the mask bits.
- If a picture copies a part of the VRAM, the program writes a message and goes to the next picture.
- It draws whole pictures only. The pictures of an evade that start from an old picture take the old picture from the VRAM.
