# The native build of Dragon Seeds: the game C and the platform layer.
#
#   cmake -S native -B build/native/gcc -G Ninja -DCMAKE_C_COMPILER=gcc
#   cmake --build build/native/gcc
#   build/native/gcc/dragon-seeds --prepare --disc <cue> --home build/native/home
#   build/native/gcc/dragon-seeds --home build/native/home --window
#
# It makes one x86-64 program for the two discs. The program has the exe and the seven
# overlays of US and of JP, and the disc of the player selects the game.
# The build needs Python 3.8, a C compiler (GCC or clang), json-c and SDL3, and
# no disc. The program holds no game data: --prepare makes the data files and copies the
# game files from your disc, and the program loads them (docs/native-data.md). Some library
# functions are not ready (psyq_not_ready.c), and the program stops at these.
#
# json-c is the pinned release with our patch, and SDL3 is the pinned release. On Linux and on
# Windows, "sh tools/setup.sh native" makes them in $DS_TOOLS/json-c and $DS_TOOLS/sdl3. For
# another place, give -DJSONC_ROOT=<folder> and -DSDL3_ROOT=<folder>. On Windows it also gets the
# compiler (docs/windows-build.md).

cmake_minimum_required(VERSION 3.20)
project(DragonSeeds C)
if(WIN32)
  enable_language(RC)
endif()

if(NOT CMAKE_C_COMPILER_ID MATCHES "^(GNU|Clang)$")
  message(FATAL_ERROR "Use GCC or clang. This compiler is ${CMAKE_C_COMPILER_ID}.")
endif()
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "The build type." FORCE)
endif()
if(CMAKE_CONFIGURATION_TYPES OR NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
  message(WARNING "Only the Debug build is compared with the PS1 game. The game C can read past the "
                  "end of an object, and an optimized build can then give another result. "
                  "Use -DCMAKE_BUILD_TYPE=Debug.")
endif()

get_filename_component(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)

# The rename headers and the lists of the C files (tools/native/names.py), and the loader
# tables and the code map of the text (tools/native/nativedata.py), for each disc. CMake
# runs the tools again when a config or a C file changes.
set(GAME_DISCS us jp)
file(GLOB GAME_HEADERS "${ROOT}/include/*.h" "${ROOT}/src/main/*.h" "${ROOT}/src/job/*/*.h")
file(GLOB SYMBOL_MAPS "${ROOT}/config/*symbol_addrs*.txt" "${ROOT}/config/job/*symbol_addrs*.txt")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${GAME_HEADERS} ${SYMBOL_MAPS}
  "${ROOT}/tools/native/names.py" "${ROOT}/tools/native/spike.py" "${ROOT}/tools/native/nativedata.py"
  "${ROOT}/tools/native/gendata.py" "${ROOT}/tools/native/textcodec.py")

if(DEFINED ENV{DS_TOOLS})
  set(TOOLS_DEFAULT "$ENV{DS_TOOLS}")
else()
  set(TOOLS_DEFAULT "$ENV{HOME}/.local/share/dragonseeds/tools")
endif()
set(JSONC_DEFAULT "${TOOLS_DEFAULT}/json-c")
set(JSONC_ROOT "${JSONC_DEFAULT}" CACHE PATH "The folder where the pinned json-c is installed.")
find_package(json-c CONFIG PATHS "${JSONC_ROOT}" NO_DEFAULT_PATH)
if(NOT json-c_FOUND)
  message(FATAL_ERROR "json-c is not in ${JSONC_ROOT}. Run: sh tools/setup.sh native. Or give -DJSONC_ROOT=<folder>.")
endif()
set(SDL3_ROOT "${TOOLS_DEFAULT}/sdl3" CACHE PATH "The folder where the pinned SDL3 is installed.")
find_package(SDL3 CONFIG COMPONENTS SDL3-static PATHS "${SDL3_ROOT}" NO_DEFAULT_PATH)
if(NOT SDL3_FOUND)
  message(FATAL_ERROR "SDL3 is not in ${SDL3_ROOT}. Run: sh tools/setup.sh native. Or give -DSDL3_ROOT=<folder>.")
endif()

set(GAME_PROGRAM dragon-seeds)
add_executable(${GAME_PROGRAM}
  platform/main.c
  platform/stop.c
  platform/data_load.c
  platform/data_check.c
  platform/data_make.c
  platform/wdc_names.c
  platform/shared_names.c
  platform/home.c
  platform/settings.c
  platform/rule_select.c
  platform/wide_select.c
  platform/launcher.c
  platform/ui.c
  platform/text_codes.c
  platform/libc2.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/libsnd.c
  platform/sound.c
  platform/sound_log.c
  platform/spu.c
  platform/xa.c
  platform/gpu.c
  platform/libgpu.c
  platform/libgpu_font.c
  platform/display.c
  platform/wide.c
  platform/wide_strip.c
  platform/wide_field.c
  platform/smooth_battle.c
  platform/sort_log.c
  platform/picture_jobs.c
  platform/workers.c
  platform/wide_text.c
  platform/window.c
  platform/refresh.c
  platform/window_drag.c
  platform/crt.c
  platform/fine_card.c
  platform/gte.c
  platform/libgte.c
  platform/libgs.c
  platform/libgs_2d.c
  platform/libgs_3d.c
  platform/controller.c
  platform/input_file.c
  platform/libpad.c
  platform/card_file.c
  platform/card_bios.c
  platform/libmcrd.c
  platform/libapi.c
  platform/disc_image.c
  platform/disc_files.c
  platform/disc_version.c
  platform/libcd.c
  platform/cd_stream.c
  platform/libpress.c
  platform/overlay.c
  platform/gallery.c
  platform/gallery_view.c
  platform/jukebox.c
  platform/tracks.c
  platform/picture_text.c
  platform/state_file.c
  platform/media_file.c
  platform/sha1.c
  platform/ps1_addr.c
  platform/psyq_data.c
  platform/psyq_not_ready.c)
target_include_directories(${GAME_PROGRAM} PRIVATE platform "${ROOT}/include" "${ROOT}/tools/native")
target_link_libraries(${GAME_PROGRAM} PRIVATE json-c::json-c SDL3::SDL3-static)
if(NOT WIN32)
  target_link_libraries(${GAME_PROGRAM} PRIVATE m)
endif()
target_compile_options(${GAME_PROGRAM} PRIVATE -std=gnu99 -Wall -Wextra)
# The check of the disc reads 257 MB. This file has no game C, so the compiler can optimize it.
set_source_files_properties(platform/sha1.c PROPERTIES COMPILE_OPTIONS -O2)
# The same for the model of the GPU and the picture of the screen. With the smooth battles, the program
# draws two pictures in the time of one (platform/smooth_battle.h).
set_source_files_properties(platform/gpu.c platform/display.c PROPERTIES COMPILE_OPTIONS -O2)

# Each image is one object library, because each one has its own rename header.
#
# -fno-strict-aliasing and -fwrapv: the PS1 compilers did not use these two
# rules of C to change the code, and the game C can break them.
# -fno-common: two definitions of one object are an error of the link.
# -Wno-error=...: clang 22 makes this warning an error, and src/main/80017F34.c
# has it. It stays a warning here, as in the other compilers.
#
# The game C is compiled one time for each disc. Each name gets the prefix of its disc, so
# the two games do not share an object. main.c starts the game of the player's disc.
function(add_game disc)
  set(names_dir "${CMAKE_BINARY_DIR}/names-${disc}")
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${ROOT}/tools/native/names.py"
            --version "${disc}" --cc "${CMAKE_C_COMPILER}" --prefix "${disc}_" --out "${names_dir}"
    RESULT_VARIABLE result)
  if(NOT result EQUAL 0)
    message(FATAL_ERROR "tools/native/names.py stopped. Read its message above.")
  endif()
  include("${names_dir}/files.cmake")
  set(inputs ${GAME_CONFIGS})
  foreach(image IN LISTS GAME_IMAGES)
    list(APPEND inputs ${GAME_FILES_${image}})
  endforeach()
  list(TRANSFORM inputs PREPEND "${ROOT}/")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${inputs})

  set(tables_dir "${CMAKE_BINARY_DIR}/tables-${disc}")
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${ROOT}/tools/native/nativedata.py" tables
            --version "${disc}" --cpp "\"${CMAKE_C_COMPILER}\" -E"
            --functions "${names_dir}/functions.txt" --out "${tables_dir}"
    RESULT_VARIABLE result)
  if(NOT result EQUAL 0)
    message(FATAL_ERROR "tools/native/nativedata.py stopped. Read its message above.")
  endif()
  include("${tables_dir}/tables.cmake")
  target_sources(${GAME_PROGRAM} PRIVATE "${tables_dir}/tables.c" "${tables_dir}/text_map.c")

  string(TOUPPER "${disc}" version_name)
  foreach(image IN LISTS GAME_IMAGES)
    set(game "game_${disc}_${image}")
    set(files ${GAME_FILES_${image}})
    # The table of a data file includes that file, so compile only the table. A
    # data file with no table stops the compiler (include/disc_data.h).
    if(GAME_DATA_FILES_${image})
      list(REMOVE_ITEM files ${GAME_DATA_FILES_${image}})
    endif()
    list(TRANSFORM files PREPEND "${ROOT}/")
    set(tables ${GAME_TABLES_${image}})
    list(TRANSFORM tables PREPEND "${tables_dir}/")
    list(APPEND files ${tables})
    add_library(${game} OBJECT ${files})
    target_include_directories(${game} PRIVATE platform "${ROOT}/include" "${ROOT}/tools/native" "${ROOT}")
    target_compile_definitions(${game} PRIVATE VERSION_${version_name})
    target_compile_options(${game} PRIVATE
      -std=gnu89 -fno-strict-aliasing -fwrapv -fno-common
      -include "${names_dir}/names_${image}.h"
      -Wall -Wno-error=incompatible-pointer-types)
    # The compiler does not always see a change of a file that -include names.
    set_property(SOURCE ${files} TARGET_DIRECTORY ${game}
      APPEND PROPERTY OBJECT_DEPENDS "${names_dir}/names_${image}.h")
    target_link_libraries(${GAME_PROGRAM} PRIVATE ${game})
  endforeach()

  # The parts of the dragon gallery and of the jukebox that use the objects of the main program
  # (platform/gallery.h, platform/jukebox.h).
  set(gallery "gallery_${disc}")
  add_library(${gallery} OBJECT platform/gallery_game.c platform/jukebox_game.c)
  target_include_directories(${gallery} PRIVATE platform "${ROOT}/include" "${ROOT}/tools/native" "${ROOT}")
  target_compile_definitions(${gallery} PRIVATE VERSION_${version_name})
  target_compile_options(${gallery} PRIVATE
    -std=gnu89 -fno-strict-aliasing -fwrapv -fno-common -include "${names_dir}/names_exe.h" -Wall)
  set_property(SOURCE platform/gallery_game.c platform/jukebox_game.c TARGET_DIRECTORY ${gallery}
    APPEND PROPERTY OBJECT_DEPENDS "${names_dir}/names_exe.h")
  target_link_libraries(${GAME_PROGRAM} PRIVATE ${gallery})
endfunction()
foreach(disc IN LISTS GAME_DISCS)
  add_game(${disc})
endforeach()

# The renderer of the pictures between two others (platform/renderer.h). It has its own library, its own GPU and its
# own arena: the same C files, compiled one more time with other names. So it shares no object with the game.
add_library(renderer OBJECT
  platform/renderer.c
  platform/gpu.c
  platform/display.c
  platform/gte.c
  platform/libgte.c
  platform/libgpu.c
  platform/libgs.c
  platform/libgs_2d.c
  platform/libgs_3d.c
  platform/ps1_addr.c
  platform/psyq_data.c
  platform/wide_strip.c)
target_include_directories(renderer PRIVATE platform "${ROOT}/include")
target_compile_options(renderer PRIVATE -std=gnu99 -Wall -Wextra -fno-common
  -include "${CMAKE_CURRENT_SOURCE_DIR}/platform/render_names.h")
# Only the renderer has the fine picture (platform/gpu.h).
target_compile_definitions(renderer PRIVATE GPU_HAS_FINE_PICTURE)
target_link_libraries(${GAME_PROGRAM} PRIVATE renderer)
foreach(disc IN LISTS GAME_DISCS)
  string(TOUPPER "VERSION_${disc}" version_name)
  # The three functions of the game C that draw the arena, and the objects that they use.
  add_library(renderer_arena_${disc} OBJECT
    platform/arena_render.c
    "${ROOT}/src/job/vs/800C0264.c"
    "${ROOT}/src/job/vs/800C276C.c"
    "${ROOT}/src/job/vs/800C4318.c")
  target_compile_options(renderer_arena_${disc} PRIVATE
    -include "${CMAKE_CURRENT_SOURCE_DIR}/platform/render_arena_names.h")
  # The side of the game: it copies the objects of the arena to a record.
  add_library(arena_record_${disc} OBJECT platform/arena_record.c)
  target_compile_options(arena_record_${disc} PRIVATE -include "${CMAKE_BINARY_DIR}/names-${disc}/names_vs.h")
  set_property(SOURCE platform/arena_record.c TARGET_DIRECTORY arena_record_${disc}
    APPEND PROPERTY OBJECT_DEPENDS "${CMAKE_BINARY_DIR}/names-${disc}/names_vs.h")
  foreach(part IN ITEMS renderer_arena_${disc} arena_record_${disc})
    target_include_directories(${part} PRIVATE platform "${ROOT}/include" "${ROOT}/src/job/vs" "${ROOT}")
    target_compile_definitions(${part} PRIVATE ${version_name})
    target_compile_options(${part} PRIVATE -std=gnu89 -fno-strict-aliasing -fwrapv -fno-common -Wall)
    target_link_libraries(${GAME_PROGRAM} PRIVATE ${part})
  endforeach()
endforeach()

# A pilot: the fine picture with a graphics card (tools/native/gpu_bench/README.md). "cmake --build FOLDER --target
# gpu-bench" makes it.
add_executable(gpu-bench EXCLUDE_FROM_ALL "${ROOT}/tools/native/gpu_bench/gpu_bench.c" platform/gpu.c platform/workers.c
  platform/stop.c)
target_include_directories(gpu-bench PRIVATE platform "${ROOT}/include")
target_compile_definitions(gpu-bench PRIVATE GPU_HAS_FINE_PICTURE)
target_compile_options(gpu-bench PRIVATE -std=gnu99 -Wall -Wextra)
target_link_libraries(gpu-bench PRIVATE SDL3::SDL3-static)
if(WIN32)
  target_sources(gpu-bench PRIVATE "${ROOT}/tools/native/gpu_bench/hlsl.c")
  target_link_libraries(gpu-bench PRIVATE d3dcompiler_47)
endif()

# The names of the WDC dragons, for the rule dragon-names (platform/wdc_names.h).
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  "${ROOT}/native/data/wdc-names.json" "${ROOT}/tools/native/wdc_names.py")
execute_process(
  COMMAND "${Python3_EXECUTABLE}" "${ROOT}/tools/native/wdc_names.py" --c "${CMAKE_BINARY_DIR}/wdc_names_table.c"
  RESULT_VARIABLE result)
if(NOT result EQUAL 0)
  message(FATAL_ERROR "tools/native/wdc_names.py stopped. Read its message above.")
endif()
target_sources(${GAME_PROGRAM} PRIVATE "${CMAKE_BINARY_DIR}/wdc_names_table.c")

# The names of the breeding for the two games, for the rule shared-names (platform/shared_names.h).
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  "${ROOT}/native/data/shared-names.json" "${ROOT}/tools/native/shared_names.py")
execute_process(
  COMMAND "${Python3_EXECUTABLE}" "${ROOT}/tools/native/shared_names.py" --c "${CMAKE_BINARY_DIR}/shared_names_table.c"
  RESULT_VARIABLE result)
if(NOT result EQUAL 0)
  message(FATAL_ERROR "tools/native/shared_names.py stopped. Read its message above.")
endif()
target_sources(${GAME_PROGRAM} PRIVATE "${CMAKE_BINARY_DIR}/shared_names_table.c")

# The tests. Most programs test the platform layer of one disc, and their first word is the
# disc. So each of these tests is there two times: us-NAME and jp-NAME.
#
#   ctest --test-dir build/native/win --output-on-failure
#
# The compares with the PS1 need records from the emulator. The tools tools/native/*_record.lua
# make them. Give their folder with -DRECORDS=<folder>. Each record has a fixed name there, with
# the disc in it (add_record_test below). A record that is not there gives no test, and CMake
# prints its name. Some tests also need the disc of the player: give the .cue files with
# -DDISC_US=<file> and -DDISC_JP=<file>.
set(RECORDS "" CACHE PATH "The folder of the records from the emulator, for the tests.")
set(DISC_US "" CACHE FILEPATH "The .cue file of the US disc, for the tests.")
set(DISC_JP "" CACHE FILEPATH "The .cue file of the JP disc, for the tests.")
enable_testing()

# add_disc_test(NAME PROGRAM WORDS...): run "PROGRAM us WORDS" and "PROGRAM jp WORDS". In WORDS,
# @disc@ is the disc.
function(add_disc_test name program)
  foreach(disc IN LISTS GAME_DISCS)
    string(REPLACE "@disc@" "${disc}" words "${ARGN}")
    add_test(NAME ${disc}-${name} COMMAND ${program} ${disc} ${words})
  endforeach()
endfunction()

# expect_message(MESSAGE NAMES...): these tests must print MESSAGE. CTest reads the message then,
# and not the exit code.
function(expect_message message)
  foreach(disc IN LISTS GAME_DISCS)
    foreach(name IN LISTS ARGN)
      set_property(TEST ${disc}-${name} PROPERTY PASS_REGULAR_EXPRESSION "${message}")
    endforeach()
  endforeach()
endfunction()

# add_record_test(NAME RECORD PROGRAM WORDS...): the same as add_disc_test, for each disc that has
# the file RECORD in the folder RECORDS. In WORDS, @record@ is this file and @cue@ is the disc file.
function(add_record_test name record program)
  if(NOT RECORDS)
    return()
  endif()
  foreach(disc IN LISTS GAME_DISCS)
    string(TOUPPER "DISC_${disc}" cue)
    string(REPLACE "@disc@" "${disc}" file "${RECORDS}/${record}")
    if(NOT EXISTS "${file}")
      message(STATUS "No test ${disc}-${name}: there is no record ${file}")
      continue()
    endif()
    if("${ARGN}" MATCHES "@cue@" AND NOT ${cue})
      message(STATUS "No test ${disc}-${name}: it needs -D${cue}=<file>")
      continue()
    endif()
    string(REPLACE "@disc@" "${disc}" words "${ARGN}")
    string(REPLACE "@record@" "${file}" words "${words}")
    string(REPLACE "@cue@" "${${cue}}" words "${words}")
    add_test(NAME ${disc}-${name} COMMAND ${program} ${disc} ${words})
  endforeach()
endfunction()

# The test of the Base part of the platform layer. It needs no game data. rand_record.lua makes
# the record of rand.
add_executable(base-test
  tests/base_test.c
  platform/disc_version.c
  platform/stop.c
  platform/libc2.c
  platform/interrupts.c
  platform/frame_clock.c)
target_include_directories(base-test PRIVATE platform "${ROOT}/include")
target_compile_options(base-test PRIVATE -std=gnu99 -Wall -Wextra)
add_disc_test(base-clock base-test clock)
foreach(case IN ITEMS before-reset interrupts-off in-handler exit-in-handler)
  add_disc_test(base-stop-${case} base-test stop ${case})
endforeach()
# The message of each stop. CTest reads the message, not the exit code, then.
expect_message("called VSync while the interrupts were off" base-stop-before-reset base-stop-interrupts-off base-stop-in-handler)
expect_message("An interrupt handler called ExitCriticalSection" base-stop-exit-in-handler)
add_record_test(base-rand rand-@disc@.txt base-test rand "@record@")

# The test of the sound functions and of the CD sound. It needs no game data,
# because it makes its own VAB headers. The compare with the PS1 library needs a
# record from the emulator, which tools/native/sound_record.lua makes.
add_executable(sound-test
  tests/sound_test.c
  platform/disc_version.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/ps1_addr.c
  platform/libsnd.c
  platform/sound.c
  platform/sound_log.c
  platform/spu.c
  platform/xa.c)
target_include_directories(sound-test PRIVATE platform "${ROOT}/include")
target_compile_options(sound-test PRIVATE -std=gnu99 -Wall -Wextra)
if(NOT WIN32)
  target_link_libraries(sound-test PRIVATE m)
endif()
add_disc_test(sound-state sound-test state)
add_disc_test(sound-music sound-test music)
add_disc_test(sound-cd sound-test cd)
foreach(case IN ITEMS no-table wrong-sequence)
  add_disc_test(sound-stop-${case} sound-test stop ${case})
  expect_message("with the sequence [0-9-]+\\. The table has" sound-stop-${case})
endforeach()
add_record_test(sound-record sound-@disc@.txt sound-test record "@record@")

# The compare of the native LIBSND with the PS1 library: each write to the sound chip.
# tools/native/spu_record.lua makes the records.
add_executable(sound-replay
  tests/sound_replay.c
  platform/disc_version.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/ps1_addr.c
  platform/libsnd.c
  platform/sound_log.c)
target_include_directories(sound-replay PRIVATE platform "${ROOT}/include")
target_compile_options(sound-replay PRIVATE -std=gnu99 -Wall -Wextra)
if(NOT WIN32)
  target_link_libraries(sound-replay PRIVATE m)
endif()
foreach(run IN ITEMS menus demo)
  add_record_test(sound-replay-${run} spu/@disc@-${run}.txt sound-replay "@record@")
endforeach()

# The test of the model of the sound chip. It needs no game data.
add_executable(spu-test tests/spu_test.c platform/spu.c platform/stop.c)
target_include_directories(spu-test PRIVATE platform)
target_compile_options(spu-test PRIVATE -std=gnu99 -Wall -Wextra)
add_test(NAME spu-state COMMAND spu-test state)
function(add_spu_stop case message)
  add_test(NAME spu-stop-${case} COMMAND spu-test stop ${case})
  set_property(TEST spu-stop-${case} PROPERTY PASS_REGULAR_EXPRESSION "${message}")
endfunction()
add_spu_stop(off "but the sound chip is off")
add_spu_stop(interrupt "The interrupt \\(bit 6\\)")
add_spu_stop(register "It is not ready")
add_spu_stop(memory "of the sound memory\\. It has")
add_spu_stop(filter "The sound chip has the filters 0 to 4")

# The test of the picture part: the model of the GPU, LIBGPU, and the start of
# LIBGS and LIBGTE. The compare with the PS1 library needs a record from the
# emulator, which tools/native/picture_record.lua makes.
add_executable(picture-test
  tests/picture_test.c
  platform/disc_version.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/ps1_addr.c
  platform/psyq_data.c
  platform/disc_image.c
  platform/sha1.c
  platform/gpu.c
  platform/display.c
  platform/wide_select.c
  platform/libgpu.c
  platform/gte.c
  platform/libgte.c
  platform/libgs.c
  platform/libgs_2d.c
  platform/libgs_3d.c)
target_include_directories(picture-test PRIVATE platform "${ROOT}/include")
target_compile_options(picture-test PRIVATE -std=gnu99 -Wall -Wextra)
if(NOT WIN32)
  target_link_libraries(picture-test PRIVATE m)
endif()
add_disc_test(picture-state picture-test state)

# The test of the flow of the words of a dialogue in the wide picture (platform/wide_text.h).
add_executable(wide-text-test tests/wide_text_test.c platform/wide_text.c)
target_include_directories(wide-text-test PRIVATE platform)
target_compile_options(wide-text-test PRIVATE -std=gnu99 -Wall -Wextra)
add_test(NAME wide-text COMMAND wide-text-test)
foreach(case IN ITEMS command link-0 loop priority)
  add_disc_test(picture-stop-${case} picture-test stop ${case})
endforeach()
expect_message("sent the command 0x48 to the GPU" picture-stop-command)
expect_message("drew with the priority 9\\. The table has the priorities 0 to 3" picture-stop-priority)
expect_message("has the link 0" picture-stop-link-0)
expect_message("ordering table has a loop" picture-stop-loop)
add_record_test(picture-record picture-@disc@.txt picture-test record "@record@")
# The drawing commands: tools/native/gpu_record.lua makes this record.
add_record_test(picture-draw gpu-@disc@.txt picture-test draw "@record@")
# The packets of the sprite functions: tools/native/sort_record.lua makes this record.
add_record_test(picture-sort sort-@disc@.txt picture-test sort "@record@")
# The game from the boot to the title: picture_record.lua makes this record with DS_END=title.
add_record_test(picture-replay title-@disc@.txt picture-test replay "@record@")

# The test of the CD part. The test makes a small disc with invented files. Two more
# checks need the disc of the player. One reads the record from the emulator, which
# tools/native/files_record.lua makes, and one reads disc-us.txt and disc-jp.txt, the output of
# `python tools/disc.py ls --hash <cue>`.
add_executable(files-test
  tests/files_test.c
  platform/disc_version.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/disc_image.c
  platform/libcd.c
  platform/libapi.c
  platform/overlay.c
  platform/ps1_addr.c
  platform/sound.c
  platform/sound_log.c
  platform/spu.c
  platform/xa.c
  platform/sha1.c)
target_include_directories(files-test PRIVATE platform "${ROOT}/include" "${ROOT}/tools/native")
target_compile_options(files-test PRIVATE -std=gnu99 -Wall -Wextra)
add_disc_test(files-state files-test state files-state-@disc@.tmp)
# Each case has a file of its own, because CTest can run them at the same time.
function(add_files_stop case message)
  add_disc_test(files-stop-${case} files-test stop ${case} files-stop-${case}-@disc@.tmp)
  expect_message("${message}" files-stop-${case})
endfunction()
add_files_stop(position "gave the CD the position C8:00:00\\. This is not a time")
add_files_stop(size "Its size must be a multiple of 2352 bytes")
add_files_stop(header "The sector 50 of the disc file .* is damaged")
add_files_stop(end "read the sector 200\\. The disc file has 200 sectors")
add_files_stop(no-disc "but the program has no disc")
add_files_stop(in-read "the command 0x09 to the CD before the end of a read")
add_files_stop(interrupts-off "called CdReadSync while the interrupts were off")
add_files_stop(command "does not have this command yet")
add_files_stop(stream "has this command only for sound")
add_files_stop(packet "called DsPacket with the command 0x06")
add_files_stop(queue-off "waited for the CD while the interrupts were off")
add_files_stop(device "opened a file on the device bu")
add_files_stop(overlay-sector "No overlay starts there")
add_files_stop(overlay-part "loaded 1 sectors of the overlay dm\\. The file has 3000 bytes")
add_files_stop(overlay-changed "The overlay o1 of this disc is not the one that this program knows")
add_files_stop(overlay-address "used the PS1 address 0x")
add_disc_test(files-stop-tracks files-test stop tracks files-stop-tracks-@disc@.cue)
expect_message("It must name one file with one track" files-stop-tracks)
add_record_test(files-record files-@disc@.txt files-test record "@record@" "@cue@")
add_record_test(files-disc disc-@disc@.txt files-test disc "@record@" "@cue@")

# The test of the movie part. The compare needs the disc of the player and
# a record from the emulator: tools/native/picture_record.lua makes it with DS_END=loading.
add_executable(movie-test
  tests/movie_test.c
  platform/disc_version.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/ps1_addr.c
  platform/disc_image.c
  platform/libcd.c
  platform/cd_stream.c
  platform/libpress.c
  platform/sound.c
  platform/sound_log.c
  platform/spu.c
  platform/xa.c)
target_include_directories(movie-test PRIVATE platform "${ROOT}/include")
target_compile_options(movie-test PRIVATE -std=gnu99 -Wall -Wextra)
if(NOT WIN32)
  target_link_libraries(movie-test PRIVATE m)
endif()
add_disc_test(movie-state movie-test state)
function(add_movie_stop case message)
  add_disc_test(movie-stop-${case} movie-test stop ${case})
  expect_message("${message}" movie-stop-${case})
endfunction()
add_movie_stop(version "a frame of version 3")
add_movie_stop(damaged "A frame of the movie is damaged")
add_movie_stop(no-codes "the movie decoder has no more codes")
add_movie_stop(interrupts-off "called StGetNext while the interrupts were off")
add_movie_stop(mode "called CdRead2 with the mode 0x80")
add_record_test(movie-record loading-@disc@.txt movie-test record "@record@" "@cue@")

# The test of the input part: the controllers, LIBPAD, the input file, and the memory card
# functions with no card. tools/native/pad_record.lua makes the records in PCSX-Redux, one with
# each type of controller.
add_executable(input-test
  tests/input_test.c
  platform/disc_version.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/controller.c
  platform/input_file.c
  platform/libpad.c
  platform/card_file.c
  platform/card_bios.c
  platform/libmcrd.c)
target_include_directories(input-test PRIVATE platform "${ROOT}/include")
target_compile_options(input-test PRIVATE -std=gnu99 -Wall -Wextra)
add_disc_test(input-state input-test state input-state-@disc@.tmp)
add_disc_test(input-cards input-test cards input-cards-@disc@.tmp)
# Each case has a file of its own, because CTest can run them at the same time.
function(add_input_stop case message)
  add_disc_test(input-stop-${case} input-test stop ${case} input-stop-${case}-@disc@.tmp)
  expect_message("${message}" input-stop-${case})
endfunction()
add_input_stop(missing "The program cannot read the input file")
add_input_stop(button "The line 2 of the input file .* has a button that this program does not know")
add_input_stop(order "The line 3 of the input file .* must be a number larger than the one before")
add_input_stop(port "Give each port one time, before the first pass")
add_input_stop(type "A controller is digital or dualshock")
add_input_stop(no-controller "It has buttons for a port with no controller")
add_input_stop(words "It has too many words")
add_input_stop(after-end "The end must be the last line")
add_input_stop(card "A card goes out or in")
add_input_stop(no-card "The memory card slot 1 has no card that can go out or come back")
add_input_stop(command "sent the command 0x44 to the controller")
add_record_test(input-digital pad-@disc@.txt input-test record digital "@record@")
add_record_test(input-dualshock pad-@disc@-dualshock.txt input-test record dualshock "@record@")

# The test of the memory card part. The compare with the PS1 library needs the records and the
# cards from the emulator, which tools/native/card_record.lua makes. For each case (a and b) it has the record card-<disc>-<case>.txt, and
# the folder emu-<disc>-<case> with memcard1.mcd and memcard2.mcd as the emulator left them.
add_executable(card-test
  tests/card_test.c
  platform/disc_version.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/card_file.c
  platform/card_bios.c
  platform/libmcrd.c)
target_include_directories(card-test PRIVATE platform "${ROOT}/include")
target_compile_options(card-test PRIVATE -std=gnu99 -Wall -Wextra)
add_disc_test(card-state card-test state card-state-@disc@)
add_disc_test(card-saves card-test saves card-saves-@disc@)
if(WIN32)
  # Another program that has the file open stops a write on Windows only.
  add_disc_test(card-busy card-test busy card-busy-@disc@)
endif()
# Each case has files of its own, because CTest can run them at the same time.
function(add_card_stop case message)
  add_disc_test(card-stop-${case} card-test stop ${case} card-stop-${case}-@disc@)
  expect_message("${message}" card-stop-${case})
endfunction()
add_card_stop(size "is not a memory card\\. A card file has 131072 bytes")
add_card_stop(kind "is not a memory card\\. A card file has 131072 bytes")
add_card_stop(same "The two slots have the same memory card file")
add_card_stop(folder "The program cannot make the memory card file")
add_card_stop(changed "Another program changed the memory card file")
add_card_stop(removed "Another program changed the memory card file")
add_card_stop(damaged "The directory of the memory card in slot 1 is damaged")
if(WIN32)
  add_card_stop(busy "cannot write the memory card file .* The file has its old state")
endif()
add_card_stop(place "It needs this file to save the memory card")
add_card_stop(save-size "is not a save\\. The size of a save file is 8192 bytes")
add_card_stop(save-name "The name of the save file .* is not correct")
add_card_stop(save-count "has more than 15 saves")
add_card_stop(save-space "The saves in the folder .* are too large")
add_card_stop(save-changed "Another program changed the save file")
add_card_stop(channel "used the memory card channel 0x1")
add_card_stop(end "used the bytes 0x(1F80|2000) to 0x2080 of a memory card file\\. The file has 0x2000 bytes")
add_card_stop(cut "gave a cut address for the data")
add_card_stop(blocks "made a memory card file with 0 blocks")
add_card_stop(interrupts-off "waited for a memory card while the interrupts were off")
foreach(case IN ITEMS a b)
  add_record_test(card-record-${case} card-@disc@-${case}.txt card-test record ${case} "@record@"
    "${RECORDS}/emu-@disc@-${case}" card-record-${case}-@disc@)
endforeach()

# The test of the window. It uses the drivers of SDL that need no screen and no controller.
add_executable(window-test
  tests/window_test.c
  platform/disc_version.c
  platform/stop.c
  platform/gpu.c
  platform/display.c
  platform/controller.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/window.c
  platform/refresh.c
  platform/window_drag.c
  platform/crt.c
  platform/fine_card.c
  platform/settings.c
  platform/rule_select.c
  platform/wide_select.c
  platform/sound.c
  platform/spu.c
  platform/xa.c)
target_include_directories(window-test PRIVATE platform "${ROOT}/include")
target_link_libraries(window-test PRIVATE SDL3::SDL3-static)
target_compile_options(window-test PRIVATE -std=gnu99 -Wall -Wextra)
add_test(NAME window-state COMMAND window-test state)
# It measures the time of 60 frames, so no other test runs at the same time.
set_tests_properties(window-state PROPERTIES RUN_SERIAL TRUE)
add_test(NAME window-wide-16-10 COMMAND window-test wide 16:10)
add_test(NAME window-wide-16-9 COMMAND window-test wide 16:9)
add_test(NAME window-wide-21-9 COMMAND window-test wide 21:9)
add_test(NAME window-whole COMMAND window-test whole)
add_test(NAME window-full COMMAND window-test full)
add_test(NAME window-drag COMMAND window-test drag)
if(WIN32) # it needs a real window, so it is on the screen for a short time
  add_test(NAME window-drag-steps COMMAND window-test drag-steps)
  add_test(NAME window-drag-shape COMMAND window-test drag-shape)
endif()
add_test(NAME window-smooth COMMAND window-test smooth)
add_test(NAME window-no-crt COMMAND window-test no-crt)
set_property(TEST window-no-crt PROPERTY FAIL_REGULAR_EXPRESSION "ERROR")
add_test(NAME window-crt COMMAND window-test crt)
add_test(NAME window-crt-options COMMAND window-test crt-options)
set_property(TEST window-crt window-crt-options PROPERTY SKIP_RETURN_CODE 77) # a computer with no graphics card
foreach(graphics IN ITEMS vulkan direct3d12)
  foreach(case IN ITEMS card card-smooth card-crt)
    add_test(NAME window-${case}-${graphics} COMMAND window-test ${case} ${graphics})
    set_property(TEST window-${case}-${graphics} PROPERTY SKIP_RETURN_CODE 77)
  endforeach()
endforeach()
add_test(NAME crt-shaders COMMAND "${Python3_EXECUTABLE}" "${ROOT}/tools/native/shaders.py" --check)
add_test(NAME window-controls COMMAND window-test controls)
add_test(NAME window-speed COMMAND window-test speed)
set_tests_properties(window-speed PROPERTIES RUN_SERIAL TRUE) # it measures the time too
foreach(sync IN ITEMS vsync mailbox immediate)
  add_test(NAME window-sync-${sync} COMMAND window-test sync ${sync})
  set_tests_properties(window-sync-${sync} PROPERTIES RUN_SERIAL TRUE)
endforeach()
add_test(NAME window-entry COMMAND window-test entry)
add_test(NAME window-stop COMMAND window-test stop)
set_property(TEST window-stop PROPERTY PASS_REGULAR_EXPRESSION "The game called the library function Test")
add_test(NAME window-close COMMAND window-test close)

# The test of the fine pictures on the graphics card: the commands of the PS1, drawn by gpu.c and by the card. It needs no disc.
add_executable(fine-card-test tests/fine_card_test.c platform/fine_card.c platform/gpu.c platform/workers.c platform/stop.c)
target_include_directories(fine-card-test PRIVATE platform "${ROOT}/include")
target_compile_definitions(fine-card-test PRIVATE GPU_HAS_FINE_PICTURE)
target_compile_options(fine-card-test PRIVATE -std=gnu99 -Wall -Wextra)
target_link_libraries(fine-card-test PRIVATE SDL3::SDL3-static)
if(NOT WIN32)
  target_link_libraries(fine-card-test PRIVATE m)
endif()
foreach(graphics IN ITEMS vulkan direct3d12)
  add_test(NAME fine-card-${graphics} COMMAND fine-card-test ${graphics})
  set_tests_properties(fine-card-${graphics} PROPERTIES SKIP_RETURN_CODE 77) # a computer with no such interface
endforeach()

# The test of the names of the music.
add_executable(tracks-test tests/tracks_test.c platform/tracks.c platform/stop.c)
target_include_directories(tracks-test PRIVATE platform)
target_link_libraries(tracks-test PRIVATE SDL3::SDL3-static)
target_compile_options(tracks-test PRIVATE -std=gnu99 -Wall -Wextra)
add_test(NAME tracks COMMAND tracks-test "${CMAKE_BINARY_DIR}")

# The test of the 3D part: the GTE, the points of LIBGTE, and the models of LIBGS. The
# compare needs a record from the emulator: tools/native/model_record.lua makes it.
add_executable(model-test
  tests/model_test.c
  platform/disc_version.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/ps1_addr.c
  platform/psyq_data.c
  platform/gpu.c
  platform/libgpu.c
  platform/gte.c
  platform/libgte.c
  platform/libgs.c
  platform/libgs_3d.c)
target_include_directories(model-test PRIVATE platform "${ROOT}/include")
target_compile_options(model-test PRIVATE -std=gnu99 -Wall -Wextra)
if(NOT WIN32)
  target_link_libraries(model-test PRIVATE m)
endif()
add_disc_test(model-state model-test state)
function(add_model_stop case message)
  add_disc_test(model-stop-${case} model-test stop ${case})
  expect_message("${message}" model-stop-${case})
endfunction()
add_model_stop(command "sent the command 0x170000C to the GTE")
add_model_stop(register "set the GTE register 28")
add_model_stop(primitive "a primitive with the code 0x41")
add_model_stop(memory "a model that is not in the memory of the PS1")
add_model_stop(divide "a model with divided primitives")
add_model_stop(depth "The ordering table has no entry for it")
add_model_stop(not-linked "a model that GsLinkObject4 did not prepare")
add_model_stop(path "more than 32 systems above it")
add_record_test(model-record model-@disc@.txt model-test record "@record@")

# The renderer uses no object of the game (platform/renderer.h). The test reads the names in its object files.
add_test(NAME renderer-border COMMAND "${Python3_EXECUTABLE}" "${ROOT}/native/tests/renderer_test.py"
  --nm "${CMAKE_NM}" $<TARGET_OBJECTS:renderer> $<TARGET_OBJECTS:renderer_arena_us> $<TARGET_OBJECTS:renderer_arena_jp>
  COMMAND_EXPAND_LISTS)

# The tests below write to a folder of their own. run_test.py deletes that folder if the test passes.
# To keep it, set DS_KEEP_TEST_OUTPUT=1.
set(RUN_TEST "${Python3_EXECUTABLE}" "${ROOT}/native/tests/run_test.py")
add_test(NAME run-test COMMAND "${Python3_EXECUTABLE}" "${ROOT}/native/tests/run_test_test.py")

# The test of the compare of the game objects (tools/native/state.py). It makes its own state
# files, so it needs no disc and no record.
foreach(disc IN LISTS GAME_DISCS)
  add_test(NAME ${disc}-state-compare COMMAND ${RUN_TEST} "${ROOT}/native/tests/state_test.py"
    --version ${disc} --cpp "\"${CMAKE_C_COMPILER}\" -E" --out "${CMAKE_BINARY_DIR}/state-test-${disc}")
endforeach()

# The test of the compare of the picture and the sound (tools/native/media.py). It makes its own
# files, so it needs no disc. With no numpy, CTest skips it.
add_test(NAME media-compare COMMAND ${RUN_TEST} "${ROOT}/native/tests/media_test.py"
  --out "${CMAKE_BINARY_DIR}/media-test")
set_tests_properties(media-compare PROPERTIES SKIP_RETURN_CODE 77)

# The test of file names with letters of other languages. It makes its own disc.
foreach(disc IN LISTS GAME_DISCS)
  add_test(NAME ${disc}-paths COMMAND ${RUN_TEST} "${ROOT}/native/tests/path_test.py"
    --version ${disc} --program "$<TARGET_FILE:${GAME_PROGRAM}>" --card-test "$<TARGET_FILE:card-test>"
    --out "${CMAKE_BINARY_DIR}/path-test-${disc}")
endforeach()

# The test of the disc check and of the preparation of the game data. The first form makes its own
# discs. The second one needs the disc of the player and `make extract`: it compares the data files of
# the program with those of nativedata.py.
foreach(disc IN LISTS GAME_DISCS)
  set(test "${ROOT}/native/tests/prepare_test.py" --version ${disc} --program "$<TARGET_FILE:${GAME_PROGRAM}>")
  add_test(NAME ${disc}-prepare-stop COMMAND ${RUN_TEST} ${test}
    --out "${CMAKE_BINARY_DIR}/prepare-stop-${disc}")
  string(TOUPPER "DISC_${disc}" cue)
  if(${cue})
    add_test(NAME ${disc}-prepare COMMAND ${RUN_TEST} ${test} --disc "${${cue}}"
      --cpp "\"${CMAKE_C_COMPILER}\" -E" --out "${CMAKE_BINARY_DIR}/prepare-${disc}")
  else()
    message(STATUS "No test ${disc}-prepare: it needs -D${cue}=<file>")
  endif()
endforeach()

# The test of the folder of saves in the game itself. It plays to a save two times, with a memory
# card file and with the folder, and it compares the saves.
foreach(disc IN LISTS GAME_DISCS)
  string(TOUPPER "DISC_${disc}" cue)
  if(${cue})
    add_test(NAME ${disc}-saves COMMAND ${RUN_TEST} "${ROOT}/native/tests/save_test.py"
      --version ${disc} --program "$<TARGET_FILE:${GAME_PROGRAM}>" --disc "${${cue}}"
      --out "${CMAKE_BINARY_DIR}/saves-${disc}")
  else()
    message(STATUS "No test ${disc}-saves: it needs -D${cue}=<file>")
  endif()
endforeach()

# The test of the launcher and of the settings file. The first form makes its own disc. The second one
# needs the disc of the player: it prepares the game data and starts the game from the launcher.
foreach(disc IN LISTS GAME_DISCS)
  set(test "${ROOT}/native/tests/launcher_test.py" --version ${disc} --program "$<TARGET_FILE:${GAME_PROGRAM}>")
  add_test(NAME ${disc}-launcher COMMAND ${RUN_TEST} ${test} --out "${CMAKE_BINARY_DIR}/launcher-${disc}")
  string(TOUPPER "DISC_${disc}" cue)
  if(${cue})
    add_test(NAME ${disc}-launcher-game COMMAND ${RUN_TEST} ${test} --disc "${${cue}}"
      --out "${CMAKE_BINARY_DIR}/launcher-game-${disc}")
  else()
    message(STATUS "No test ${disc}-launcher-game: it needs -D${cue}=<file>")
  endif()
endforeach()

# The change of the language in the launcher needs the two discs.
if(DISC_US AND DISC_JP)
  add_test(NAME launcher-languages COMMAND ${RUN_TEST} "${ROOT}/native/tests/launcher_test.py" --version us
    --program "$<TARGET_FILE:${GAME_PROGRAM}>" --disc "${DISC_US}" --other-disc "${DISC_JP}"
    --out "${CMAKE_BINARY_DIR}/launcher-languages")
endif()

# The tests below play the game from the disc with the data files of one home folder, and they only read it. The first
# test of each disc makes the folder, or finds that it is ready. The two discs use the same folder, as in the home folder
# of a player: most game files are the same. JP waits for US, because the two write to cache/shared (platform/home.h).
# Each build folder has its own: another build of the program can need other data files. The tests of the preparation,
# of the saves and of the launcher change their home folders, so each one makes its own.
set(TEST_HOME "${CMAKE_BINARY_DIR}/test-home")
foreach(disc IN LISTS GAME_DISCS)
  string(TOUPPER "DISC_${disc}" cue)
  if(${cue})
    add_test(NAME ${disc}-test-home COMMAND ${GAME_PROGRAM} --prepare --disc "${${cue}}" --home "${TEST_HOME}")
    set_tests_properties(${disc}-test-home PROPERTIES FIXTURES_SETUP test-home-${disc})
  endif()
endforeach()
if(DISC_US AND DISC_JP)
  set_tests_properties(jp-test-home PROPERTIES DEPENDS us-test-home)
endif()
function(use_test_home disc)
  set_tests_properties(${ARGN} PROPERTIES FIXTURES_REQUIRED test-home-${disc})
endfunction()

# The test of the names of the breeding for the two games (native/data/shared-names.json). The second one needs
# `make extract` for the two discs: it compares the file with the name lists of the discs.
set(test "${ROOT}/native/tests/shared_names_test.py")
add_test(NAME shared-names COMMAND "${Python3_EXECUTABLE}" "${test}")
if(EXISTS "${ROOT}/build/us/baserom/JOB/SM.X" AND EXISTS "${ROOT}/build/jp/baserom/JOB/SM.X")
  add_test(NAME shared-names-discs COMMAND "${Python3_EXECUTABLE}" "${test}" --discs "${ROOT}/build")
else()
  message(STATUS "No test shared-names-discs: it needs `make extract` for US and for JP")
endif()

# The test of the rules of play (include/rules.h). It needs the disc of the player. The ending of the JP
# game is a test of its own, because the way to it is long.
foreach(disc IN LISTS GAME_DISCS)
  string(TOUPPER "DISC_${disc}" cue)
  if(${cue})
    set(test "${ROOT}/native/tests/rules_test.py" --version ${disc} --program "$<TARGET_FILE:${GAME_PROGRAM}>"
      --home "${TEST_HOME}" --disc "${${cue}}" --cpp "\"${CMAKE_C_COMPILER}\" -E")
    add_test(NAME ${disc}-rules COMMAND ${RUN_TEST} ${test} --out "${CMAKE_BINARY_DIR}/rules-${disc}")
    add_test(NAME ${disc}-rules-dragons COMMAND ${RUN_TEST} ${test} --dragons
      --out "${CMAKE_BINARY_DIR}/rules-dragons-${disc}")
    add_test(NAME ${disc}-rules-names COMMAND ${RUN_TEST} ${test} --names
      --out "${CMAKE_BINARY_DIR}/rules-names-${disc}")
    use_test_home(${disc} ${disc}-rules ${disc}-rules-dragons ${disc}-rules-names)
    if(disc STREQUAL "jp")
      add_test(NAME jp-rules-ending COMMAND ${RUN_TEST} ${test} --ending
        --out "${CMAKE_BINARY_DIR}/rules-ending-jp")
      use_test_home(jp jp-rules-ending)
    endif()
  else()
    message(STATUS "No test ${disc}-rules: it needs -D${cue}=<file>")
  endif()
endforeach()

# The test of the wide picture (platform/wide_select.h). It needs the disc of the player, and numpy for
# tools/native/media.py.
foreach(disc IN LISTS GAME_DISCS)
  string(TOUPPER "DISC_${disc}" cue)
  if(${cue})
    add_test(NAME ${disc}-wide COMMAND ${RUN_TEST} "${ROOT}/native/tests/wide_test.py" --version ${disc}
      --program "$<TARGET_FILE:${GAME_PROGRAM}>" --home "${TEST_HOME}" --disc "${${cue}}" --out "${CMAKE_BINARY_DIR}/wide-${disc}")
    use_test_home(${disc} ${disc}-wide)
    # The scenes of the town. 21:9 has the places of 16:9 there, so only the shops play all ratios.
    foreach(input shops shops-poor breeding nursery biobank training tournament bets forest home lab)
      set(ratios --ratios 16:9)
      if(input STREQUAL "shops")
        set(ratios)
      endif()
      add_test(NAME ${disc}-wide-${input} COMMAND ${RUN_TEST} "${ROOT}/native/tests/wide_shops_test.py"
        --input ${input} ${ratios} --version ${disc} --program "$<TARGET_FILE:${GAME_PROGRAM}>" --home "${TEST_HOME}" --disc "${${cue}}"
        --out "${CMAKE_BINARY_DIR}/wide-${input}-${disc}")
      use_test_home(${disc} ${disc}-wide-${input})
    endforeach()
  else()
    message(STATUS "No test ${disc}-wide: it needs -D${cue}=<file>")
  endif()
endforeach()

# The tests of the smooth battles and the smooth scenes (platform/smooth_battle.h). They need the disc of the player,
# and numpy.
foreach(disc IN LISTS GAME_DISCS)
  string(TOUPPER "DISC_${disc}" cue)
  if(${cue})
    add_test(NAME ${disc}-smooth COMMAND ${RUN_TEST} "${ROOT}/native/tests/smooth_test.py" --version ${disc}
      --program "$<TARGET_FILE:${GAME_PROGRAM}>" --home "${TEST_HOME}" --disc "${${cue}}" --out "${CMAKE_BINARY_DIR}/smooth-${disc}")
    use_test_home(${disc} ${disc}-smooth)
    foreach(run demo prologue)
      add_test(NAME ${disc}-double-speed-${run} COMMAND ${RUN_TEST} "${ROOT}/native/tests/double_speed_test.py"
        --version ${disc} --run ${run} --program "$<TARGET_FILE:${GAME_PROGRAM}>" --home "${TEST_HOME}" --disc "${${cue}}"
        --out "${CMAKE_BINARY_DIR}/double-speed-${run}-${disc}" --cpp "\"${CMAKE_C_COMPILER}\" -E")
      use_test_home(${disc} ${disc}-double-speed-${run})
    endforeach()
    foreach(run prologue training breeding forest shops home lab wager)
      add_test(NAME ${disc}-smooth-${run} COMMAND ${RUN_TEST} "${ROOT}/native/tests/smooth_scenes_test.py"
        --version ${disc} --run ${run} --program "$<TARGET_FILE:${GAME_PROGRAM}>" --home "${TEST_HOME}" --disc "${${cue}}"
        --out "${CMAKE_BINARY_DIR}/smooth-${run}-${disc}")
      use_test_home(${disc} ${disc}-smooth-${run})
    endforeach()
    add_test(NAME ${disc}-resolution COMMAND ${RUN_TEST} "${ROOT}/native/tests/resolution_test.py" --version ${disc}
      --program "$<TARGET_FILE:${GAME_PROGRAM}>" --home "${TEST_HOME}" --disc "${${cue}}" --out "${CMAKE_BINARY_DIR}/resolution-${disc}")
    use_test_home(${disc} ${disc}-resolution)
    foreach(scene IN ITEMS demo evade tanks)
      add_test(NAME ${disc}-graphics-${scene} COMMAND ${RUN_TEST} "${ROOT}/native/tests/graphics_test.py"
        --version ${disc} --scene ${scene} --program "$<TARGET_FILE:${GAME_PROGRAM}>" --home "${TEST_HOME}" --disc "${${cue}}"
        --out "${CMAKE_BINARY_DIR}/graphics-${scene}-${disc}")
      use_test_home(${disc} ${disc}-graphics-${scene})
      set_property(TEST ${disc}-graphics-${scene} PROPERTY SKIP_RETURN_CODE 77) # a computer with no graphics card
    endforeach()
  else()
    message(STATUS "No tests ${disc}-smooth*, ${disc}-resolution and ${disc}-graphics-*: they need -D${cue}=<file>")
  endif()
endforeach()

# Each program uses UTF-8 for its paths on Windows (platform/windows_utf8.rc).
if(WIN32)
  get_property(programs DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
  foreach(program IN LISTS programs)
    get_target_property(type ${program} TYPE)
    if(type STREQUAL "EXECUTABLE")
      target_sources(${program} PRIVATE platform/windows_utf8.rc)
    endif()
  endforeach()
  set_property(SOURCE platform/windows_utf8.rc APPEND PROPERTY OBJECT_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/platform/windows_utf8.manifest")
endif()

# The icon of the program on Windows (tools/native/icon.py).
if(WIN32)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${ROOT}/tools/native/icon.py")
  execute_process(COMMAND "${Python3_EXECUTABLE}" "${ROOT}/tools/native/icon.py" --out "${CMAKE_BINARY_DIR}/dragon-seeds.ico"
    RESULT_VARIABLE result)
  if(NOT result EQUAL 0)
    message(FATAL_ERROR "tools/native/icon.py stopped. Read its message above.")
  endif()
  file(WRITE "${CMAKE_BINARY_DIR}/icon.rc" "1 ICON \"${CMAKE_BINARY_DIR}/dragon-seeds.ico\"\n")
  set_property(SOURCE "${CMAKE_BINARY_DIR}/icon.rc" APPEND PROPERTY OBJECT_DEPENDS "${CMAKE_BINARY_DIR}/dragon-seeds.ico")
  target_sources(${GAME_PROGRAM} PRIVATE "${CMAKE_BINARY_DIR}/icon.rc")
endif()
