# The native build of Dragon Seeds: the game C and the platform layer.
#
#   cmake -S native -B build/native/us/gcc -G Ninja -DCMAKE_C_COMPILER=gcc
#   cmake --build build/native/us/gcc
#   python3 tools/native/nativedata.py json --version us
#   build/native/us/gcc/dragon-seeds-us --data build/us/native/data --disc <cue> --window
#
# It makes one x86-64 program from the exe and the seven overlays of one disc.
# The build needs Python 3.8, a C compiler (GCC or clang), json-c and SDL3, and
# no disc. The program holds no game data: nativedata.py makes the data files from
# your disc, and the program loads them (docs/native-data.md). Some library
# functions are not ready (psyq_not_ready.c), and the program stops at these.
#
# json-c is the pinned release with our patch. tools/setup.sh installs it in
# $DS_TOOLS/json-c on Linux. For another place, give -DJSONC_ROOT=<folder>. To
# make it for Windows, unpack the release that tools/setup.sh names, and apply
# tools/patches/json-c-put.patch. Then run:
#
#   cmake -S <source> -B <build> -G Ninja -DCMAKE_BUILD_TYPE=Release ^
#         -DCMAKE_C_COMPILER=clang -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTING=OFF ^
#         -DBUILD_APPS=OFF -DCMAKE_INSTALL_PREFIX=<folder>
#   cmake --build <build> --target install
#
# SDL3 is the pinned release too, with no patch: $DS_TOOLS/sdl3, or -DSDL3_ROOT=<folder>.
# For Windows, unpack the release that tools/setup.sh names, and run the two commands with
# these options:
#
#   -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
#   -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST_LIBRARY=OFF -DCMAKE_INSTALL_PREFIX=<folder>

cmake_minimum_required(VERSION 3.20)
project(DragonSeeds C)
if(WIN32)
  enable_language(RC)
endif()

set(GAME_VERSION "us" CACHE STRING "The disc: us or jp.")
set(GAME_PREFIX "" CACHE STRING "One more prefix for each name of the game C.")
set_property(CACHE GAME_VERSION PROPERTY STRINGS us jp)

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

# The rename headers and the lists of the C files (tools/native/names.py).
# CMake runs the tool again when a config or a C file changes.
set(NAMES_DIR "${CMAKE_BINARY_DIR}/names")
execute_process(
  COMMAND "${Python3_EXECUTABLE}" "${ROOT}/tools/native/names.py"
          --version "${GAME_VERSION}" --cc "${CMAKE_C_COMPILER}"
          --prefix "${GAME_PREFIX}" --out "${NAMES_DIR}"
  RESULT_VARIABLE NAMES_RESULT)
if(NOT NAMES_RESULT EQUAL 0)
  message(FATAL_ERROR "tools/native/names.py stopped. Read its message above.")
endif()
include("${NAMES_DIR}/files.cmake")
file(GLOB GAME_HEADERS "${ROOT}/include/*.h" "${ROOT}/src/main/*.h" "${ROOT}/src/job/*/*.h")
set(NAMES_INPUTS ${GAME_CONFIGS})
foreach(image IN LISTS GAME_IMAGES)
  list(APPEND NAMES_INPUTS ${GAME_FILES_${image}})
endforeach()
list(TRANSFORM NAMES_INPUTS PREPEND "${ROOT}/")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  ${NAMES_INPUTS} ${GAME_HEADERS} "${ROOT}/tools/native/names.py" "${ROOT}/tools/native/spike.py")

# The loader tables and the code map of the text (tools/native/nativedata.py).
set(TABLES_DIR "${CMAKE_BINARY_DIR}/tables")
execute_process(
  COMMAND "${Python3_EXECUTABLE}" "${ROOT}/tools/native/nativedata.py" tables
          --version "${GAME_VERSION}" --cpp "\"${CMAKE_C_COMPILER}\" -E"
          --functions "${NAMES_DIR}/functions.txt" --out "${TABLES_DIR}"
  RESULT_VARIABLE TABLES_RESULT)
if(NOT TABLES_RESULT EQUAL 0)
  message(FATAL_ERROR "tools/native/nativedata.py stopped. Read its message above.")
endif()
include("${TABLES_DIR}/tables.cmake")
file(GLOB SYMBOL_MAPS "${ROOT}/config/*symbol_addrs*.txt" "${ROOT}/config/job/*symbol_addrs*.txt")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${SYMBOL_MAPS}
  "${ROOT}/tools/native/nativedata.py" "${ROOT}/tools/native/gendata.py" "${ROOT}/tools/native/textcodec.py")

if(DEFINED ENV{DS_TOOLS})
  set(TOOLS_DEFAULT "$ENV{DS_TOOLS}")
else()
  set(TOOLS_DEFAULT "$ENV{HOME}/.local/share/dragonseeds/tools")
endif()
set(JSONC_DEFAULT "${TOOLS_DEFAULT}/json-c")
set(JSONC_ROOT "${JSONC_DEFAULT}" CACHE PATH "The folder where the pinned json-c is installed.")
find_package(json-c CONFIG PATHS "${JSONC_ROOT}" NO_DEFAULT_PATH)
if(NOT json-c_FOUND)
  message(FATAL_ERROR "json-c is not in ${JSONC_ROOT}. Run tools/setup.sh, or give -DJSONC_ROOT=<folder>. "
                      "The start of native/CMakeLists.txt tells how to make json-c.")
endif()
set(SDL3_ROOT "${TOOLS_DEFAULT}/sdl3" CACHE PATH "The folder where the pinned SDL3 is installed.")
find_package(SDL3 CONFIG COMPONENTS SDL3-static PATHS "${SDL3_ROOT}" NO_DEFAULT_PATH)
if(NOT SDL3_FOUND)
  message(FATAL_ERROR "SDL3 is not in ${SDL3_ROOT}. Run tools/setup.sh, or give -DSDL3_ROOT=<folder>. "
                      "The start of native/CMakeLists.txt tells how to make SDL3.")
endif()

string(TOUPPER "${GAME_VERSION}" VERSION_NAME)
set(GAME_PROGRAM "dragon-seeds-${GAME_VERSION}")
add_executable(${GAME_PROGRAM}
  platform/main.c
  platform/stop.c
  platform/data_load.c
  platform/data_check.c
  platform/text_codes.c
  "${TABLES_DIR}/tables.c"
  "${TABLES_DIR}/text_map.c"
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
  platform/window.c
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
  platform/libcd.c
  platform/cd_stream.c
  platform/libpress.c
  platform/overlay.c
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
target_compile_definitions(${GAME_PROGRAM} PRIVATE
  VERSION_${VERSION_NAME} GAME_ENTRY=${GAME_PREFIX}Game_Main)

# Each image is one object library, because each one has its own rename header.
#
# -fno-strict-aliasing and -fwrapv: the PS1 compilers did not use these two
# rules of C to change the code, and the game C can break them.
# -fno-common: two definitions of one object are an error of the link.
# -Wno-error=...: clang 22 makes this warning an error, and src/main/80018218.c
# has it. It stays a warning here, as in the other compilers.
foreach(image IN LISTS GAME_IMAGES)
  set(files ${GAME_FILES_${image}})
  # The table of a data file includes that file, so compile only the table. A
  # data file with no table stops the compiler (include/disc_data.h).
  if(GAME_DATA_FILES_${image})
    list(REMOVE_ITEM files ${GAME_DATA_FILES_${image}})
  endif()
  list(TRANSFORM files PREPEND "${ROOT}/")
  set(tables ${GAME_TABLES_${image}})
  list(TRANSFORM tables PREPEND "${TABLES_DIR}/")
  list(APPEND files ${tables})
  add_library(game_${image} OBJECT ${files})
  target_include_directories(game_${image} PRIVATE platform "${ROOT}/include" "${ROOT}/tools/native" "${ROOT}")
  target_compile_definitions(game_${image} PRIVATE VERSION_${VERSION_NAME})
  target_compile_options(game_${image} PRIVATE
    -std=gnu89 -fno-strict-aliasing -fwrapv -fno-common
    -include "${NAMES_DIR}/names_${image}.h"
    -Wall -Wno-error=incompatible-pointer-types)
  # The compiler does not always see a change of a file that -include names.
  set_property(SOURCE ${files} TARGET_DIRECTORY game_${image}
    APPEND PROPERTY OBJECT_DEPENDS "${NAMES_DIR}/names_${image}.h")
  target_link_libraries(${GAME_PROGRAM} PRIVATE game_${image})
endforeach()

# The test of the Base part of the platform layer. It needs no game data:
#
#   ctest --test-dir build/native/us/gcc --output-on-failure
#
# The check of rand needs a record from the emulator. tools/native/rand_record.lua
# makes it. Give its path with -DRAND_RECORD=<file>.
set(RAND_RECORD "" CACHE FILEPATH "The record of rand from the emulator, for the test.")
enable_testing()
add_executable(base-test
  tests/base_test.c
  platform/stop.c
  platform/libc2.c
  platform/interrupts.c
  platform/frame_clock.c)
target_include_directories(base-test PRIVATE platform "${ROOT}/include")
target_compile_options(base-test PRIVATE -std=gnu99 -Wall -Wextra)
target_compile_definitions(base-test PRIVATE VERSION_${VERSION_NAME})
add_test(NAME base-clock COMMAND base-test clock)
foreach(case IN ITEMS before-reset interrupts-off in-handler exit-in-handler)
  add_test(NAME base-stop-${case} COMMAND base-test stop ${case})
endforeach()
# The message of each stop. CTest reads the message, not the exit code, then.
set_property(TEST base-stop-before-reset base-stop-interrupts-off base-stop-in-handler
  PROPERTY PASS_REGULAR_EXPRESSION "called VSync while the interrupts were off")
set_property(TEST base-stop-exit-in-handler
  PROPERTY PASS_REGULAR_EXPRESSION "An interrupt handler called ExitCriticalSection")
if(RAND_RECORD)
  add_test(NAME base-rand COMMAND base-test rand "${RAND_RECORD}")
endif()

# The test of the sound functions and of the CD sound. It needs no game data,
# because it makes its own VAB headers. The compare with the PS1 library needs a
# record from the emulator. tools/native/sound_record.lua makes it. Give its
# path with -DSOUND_RECORD=<file>.
set(SOUND_RECORD "" CACHE FILEPATH "The record of the sound functions from the emulator, for the test.")
add_executable(sound-test
  tests/sound_test.c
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
target_compile_definitions(sound-test PRIVATE VERSION_${VERSION_NAME})
if(NOT WIN32)
  target_link_libraries(sound-test PRIVATE m)
endif()
add_test(NAME sound-state COMMAND sound-test state)
add_test(NAME sound-music COMMAND sound-test music)
add_test(NAME sound-cd COMMAND sound-test cd)
foreach(case IN ITEMS no-table wrong-sequence)
  add_test(NAME sound-stop-${case} COMMAND sound-test stop ${case})
  set_property(TEST sound-stop-${case} PROPERTY PASS_REGULAR_EXPRESSION "with the sequence [0-9-]+\\. The table has")
endforeach()
if(SOUND_RECORD)
  add_test(NAME sound-record COMMAND sound-test record "${SOUND_RECORD}")
endif()

# The compare of the native LIBSND with the PS1 library: each write to the sound chip.
# tools/native/spu_record.lua makes the records. Give them with
# -DSPU_RECORDS=<file>;<file>. The program is also built with no record.
set(SPU_RECORDS "" CACHE STRING "The records of the sound chip from the emulator, for the test.")
add_executable(sound-replay
  tests/sound_replay.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/ps1_addr.c
  platform/libsnd.c
  platform/sound_log.c)
target_include_directories(sound-replay PRIVATE platform "${ROOT}/include")
target_compile_options(sound-replay PRIVATE -std=gnu99 -Wall -Wextra)
target_compile_definitions(sound-replay PRIVATE VERSION_${VERSION_NAME})
if(NOT WIN32)
  target_link_libraries(sound-replay PRIVATE m)
endif()
foreach(record IN LISTS SPU_RECORDS)
  get_filename_component(name "${record}" NAME_WE)
  add_test(NAME sound-replay-${name} COMMAND sound-replay "${record}")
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
# emulator. tools/native/picture_record.lua makes it. Give its path with
# -DPICTURE_RECORD=<file>.
set(PICTURE_RECORD "" CACHE FILEPATH "The record of the picture functions from the emulator, for the test.")
add_executable(picture-test
  tests/picture_test.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/ps1_addr.c
  platform/psyq_data.c
  platform/disc_image.c
  platform/sha1.c
  platform/gpu.c
  platform/libgpu.c
  platform/gte.c
  platform/libgte.c
  platform/libgs.c
  platform/libgs_2d.c
  platform/libgs_3d.c)
target_include_directories(picture-test PRIVATE platform "${ROOT}/include")
target_compile_options(picture-test PRIVATE -std=gnu99 -Wall -Wextra)
target_compile_definitions(picture-test PRIVATE VERSION_${VERSION_NAME})
if(NOT WIN32)
  target_link_libraries(picture-test PRIVATE m)
endif()
add_test(NAME picture-state COMMAND picture-test state)
foreach(case IN ITEMS command link-0 loop priority)
  add_test(NAME picture-stop-${case} COMMAND picture-test stop ${case})
endforeach()
set_property(TEST picture-stop-command PROPERTY PASS_REGULAR_EXPRESSION "sent the command 0x48 to the GPU")
set_property(TEST picture-stop-priority PROPERTY PASS_REGULAR_EXPRESSION "drew with the priority 9\\. The table has the priorities 0 to 3")
set_property(TEST picture-stop-link-0 PROPERTY PASS_REGULAR_EXPRESSION "has the link 0")
set_property(TEST picture-stop-loop PROPERTY PASS_REGULAR_EXPRESSION "ordering table has a loop")
if(PICTURE_RECORD)
  add_test(NAME picture-record COMMAND picture-test record "${PICTURE_RECORD}")
endif()
# The drawing commands: tools/native/gpu_record.lua makes this record.
set(GPU_RECORD "" CACHE FILEPATH "The record of the drawing commands from the emulator, for the test.")
if(GPU_RECORD)
  add_test(NAME picture-draw COMMAND picture-test draw "${GPU_RECORD}")
endif()
# The packets of the sprite functions: tools/native/sort_record.lua makes this record.
set(SORT_RECORD "" CACHE FILEPATH "The record of the sprite functions from the emulator, for the test.")
if(SORT_RECORD)
  add_test(NAME picture-sort COMMAND picture-test sort "${SORT_RECORD}")
endif()
# The game from the boot to the title: picture_record.lua makes this record with DS_END=title.
set(TITLE_RECORD "" CACHE FILEPATH "The record of the title from the emulator, for the test.")
if(TITLE_RECORD)
  add_test(NAME picture-replay COMMAND picture-test replay "${TITLE_RECORD}")
endif()

# The test of the CD part. The test makes a small disc with invented files. Two more
# checks need the disc of the player: give its .cue file with -DDISC=<file>. Then
# -DFILES_RECORD=<file> gives the record from the emulator, which
# tools/native/files_record.lua makes, and -DDISC_LIST=<file> gives the output of
# `python tools/disc.py ls --hash <cue>`.
set(DISC "" CACHE FILEPATH "The disc of the player, for the test.")
set(DISC_LIST "" CACHE FILEPATH "The list of the files on the disc with SHA-1, for the test.")
set(FILES_RECORD "" CACHE FILEPATH "The record of the CD functions from the emulator, for the test.")
add_executable(files-test
  tests/files_test.c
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
target_compile_definitions(files-test PRIVATE VERSION_${VERSION_NAME})
target_compile_options(files-test PRIVATE -std=gnu99 -Wall -Wextra)
add_test(NAME files-state COMMAND files-test state files-state.tmp)
# Each case has a file of its own, because CTest can run them at the same time.
function(add_files_stop case message)
  add_test(NAME files-stop-${case} COMMAND files-test stop ${case} files-stop-${case}.tmp)
  set_property(TEST files-stop-${case} PROPERTY PASS_REGULAR_EXPRESSION "${message}")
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
add_test(NAME files-stop-tracks COMMAND files-test stop tracks files-stop-tracks.cue)
set_property(TEST files-stop-tracks PROPERTY PASS_REGULAR_EXPRESSION "It must name one file with one track")
if(DISC AND FILES_RECORD)
  add_test(NAME files-record COMMAND files-test record "${FILES_RECORD}" "${DISC}")
endif()
if(DISC AND DISC_LIST)
  add_test(NAME files-disc COMMAND files-test disc "${DISC_LIST}" "${DISC}")
endif()

# The test of the movie part. The compare needs the disc of the player (-DDISC=<file>) and
# a record from the emulator: tools/native/picture_record.lua makes it with DS_END=loading.
# Give its path with -DMOVIE_RECORD=<file>.
set(MOVIE_RECORD "" CACHE FILEPATH "The record of the logo movie from the emulator, for the test.")
add_executable(movie-test
  tests/movie_test.c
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
add_test(NAME movie-state COMMAND movie-test state)
function(add_movie_stop case message)
  add_test(NAME movie-stop-${case} COMMAND movie-test stop ${case})
  set_property(TEST movie-stop-${case} PROPERTY PASS_REGULAR_EXPRESSION "${message}")
endfunction()
add_movie_stop(version "a frame of version 3")
add_movie_stop(damaged "A frame of the movie is damaged")
add_movie_stop(no-codes "the movie decoder has no more codes")
add_movie_stop(interrupts-off "called StGetNext while the interrupts were off")
add_movie_stop(mode "called CdRead2 with the mode 0x80")
if(DISC AND MOVIE_RECORD)
  add_test(NAME movie-record COMMAND movie-test record "${MOVIE_RECORD}" "${DISC}")
endif()

# The test of the input part: the controllers, LIBPAD, the input file, and the memory card
# functions with no card. tools/native/pad_record.lua makes the records in PCSX-Redux, one with
# each type of controller. Give their paths with -DPAD_RECORD=<file> (digital) and
# -DDUALSHOCK_RECORD=<file>.
set(PAD_RECORD "" CACHE FILEPATH "The record of a digital controller from the emulator, for the test.")
set(DUALSHOCK_RECORD "" CACHE FILEPATH "The record of a DualShock from the emulator, for the test.")
add_executable(input-test
  tests/input_test.c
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
target_compile_definitions(input-test PRIVATE VERSION_${VERSION_NAME})
add_test(NAME input-state COMMAND input-test state input-state.tmp)
# Each case has a file of its own, because CTest can run them at the same time.
function(add_input_stop case message)
  add_test(NAME input-stop-${case} COMMAND input-test stop ${case} input-stop-${case}.tmp)
  set_property(TEST input-stop-${case} PROPERTY PASS_REGULAR_EXPRESSION "${message}")
endfunction()
add_input_stop(missing "The program cannot read the input file")
add_input_stop(button "The line 2 of the input file .* has a button that this program does not know")
add_input_stop(order "The line 3 of the input file .* must be a number larger than the one before")
add_input_stop(port "Give each port one time, before the first pass")
add_input_stop(type "A controller is digital or dualshock")
add_input_stop(no-controller "It has buttons for a port with no controller")
add_input_stop(words "It has too many words")
add_input_stop(after-end "The end must be the last line")
add_input_stop(command "sent the command 0x44 to the controller")
if(PAD_RECORD)
  add_test(NAME input-digital COMMAND input-test record digital "${PAD_RECORD}")
endif()
if(DUALSHOCK_RECORD)
  add_test(NAME input-dualshock COMMAND input-test record dualshock "${DUALSHOCK_RECORD}")
endif()

# The test of the memory card part. The compare with the PS1 library needs the records and the
# cards from the emulator, which tools/native/card_record.lua makes. Give their folder with
# -DCARD_RECORDS=<folder>. For each case (a and b) it has the record card-<disc>-<case>.txt, and
# the folder emu-<disc>-<case> with memcard1.mcd and memcard2.mcd as the emulator left them.
set(CARD_RECORDS "" CACHE PATH "The folder of the memory card records from the emulator, for the test.")
add_executable(card-test
  tests/card_test.c
  platform/stop.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/card_file.c
  platform/card_bios.c
  platform/libmcrd.c)
target_include_directories(card-test PRIVATE platform "${ROOT}/include")
target_compile_options(card-test PRIVATE -std=gnu99 -Wall -Wextra)
target_compile_definitions(card-test PRIVATE VERSION_${VERSION_NAME})
add_test(NAME card-state COMMAND card-test state card-state)
if(WIN32)
  # Another program that has the file open stops a write on Windows only.
  add_test(NAME card-busy COMMAND card-test busy card-busy)
endif()
# Each case has files of its own, because CTest can run them at the same time.
function(add_card_stop case message)
  add_test(NAME card-stop-${case} COMMAND card-test stop ${case} card-stop-${case})
  set_property(TEST card-stop-${case} PROPERTY PASS_REGULAR_EXPRESSION "${message}")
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
add_card_stop(channel "used the memory card channel 0x1")
add_card_stop(end "used the bytes 0x(1F80|2000) to 0x2080 of a memory card file\\. The file has 0x2000 bytes")
add_card_stop(cut "gave a cut address for the data")
add_card_stop(blocks "made a memory card file with 0 blocks")
add_card_stop(interrupts-off "waited for a memory card while the interrupts were off")
if(CARD_RECORDS)
  foreach(case IN ITEMS a b)
    add_test(NAME card-record-${case} COMMAND card-test record ${case}
      "${CARD_RECORDS}/card-${GAME_VERSION}-${case}.txt" "${CARD_RECORDS}/emu-${GAME_VERSION}-${case}"
      card-record-${case})
  endforeach()
endif()

# The test of the window. It uses the drivers of SDL that need no screen and no controller.
add_executable(window-test
  tests/window_test.c
  platform/stop.c
  platform/gpu.c
  platform/display.c
  platform/controller.c
  platform/interrupts.c
  platform/frame_clock.c
  platform/window.c
  platform/sound.c
  platform/spu.c
  platform/xa.c)
target_include_directories(window-test PRIVATE platform "${ROOT}/include")
target_link_libraries(window-test PRIVATE SDL3::SDL3-static)
target_compile_options(window-test PRIVATE -std=gnu99 -Wall -Wextra)
add_test(NAME window-state COMMAND window-test state)
add_test(NAME window-stop COMMAND window-test stop)
set_property(TEST window-stop PROPERTY PASS_REGULAR_EXPRESSION "The game called the library function Test")
add_test(NAME window-close COMMAND window-test close)

# The test of the 3D part: the GTE, the points of LIBGTE, and the models of LIBGS. The
# compare needs a record from the emulator: tools/native/model_record.lua makes it. Give its
# path with -DMODEL_RECORD=<file>.
set(MODEL_RECORD "" CACHE FILEPATH "The record of the 3D functions from the emulator, for the test.")
add_executable(model-test
  tests/model_test.c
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
add_test(NAME model-state COMMAND model-test state)
function(add_model_stop case message)
  add_test(NAME model-stop-${case} COMMAND model-test stop ${case})
  set_property(TEST model-stop-${case} PROPERTY PASS_REGULAR_EXPRESSION "${message}")
endfunction()
add_model_stop(command "sent the command 0x170000C to the GTE")
add_model_stop(register "set the GTE register 28")
add_model_stop(primitive "a primitive with the code 0x41")
add_model_stop(memory "a model that is not in the memory of the PS1")
add_model_stop(divide "a model with divided primitives")
add_model_stop(depth "The ordering table has no entry for it")
add_model_stop(not-linked "a model that GsLinkObject4 did not prepare")
add_model_stop(path "more than 32 systems above it")
if(MODEL_RECORD)
  add_test(NAME model-record COMMAND model-test record "${MODEL_RECORD}")
endif()

# The test of the compare of the game objects (tools/native/state.py). It makes its own state
# files, so it needs no disc and no record.
add_test(NAME state-compare COMMAND "${Python3_EXECUTABLE}" "${ROOT}/native/tests/state_test.py"
  --version "${GAME_VERSION}" --cpp "\"${CMAKE_C_COMPILER}\" -E" --out "${CMAKE_BINARY_DIR}/state-test")

# The test of the compare of the picture and the sound (tools/native/media.py). It makes its own
# files, so it needs no disc. With no numpy, CTest skips it.
add_test(NAME media-compare COMMAND "${Python3_EXECUTABLE}" "${ROOT}/native/tests/media_test.py"
  --out "${CMAKE_BINARY_DIR}/media-test")
set_tests_properties(media-compare PROPERTIES SKIP_RETURN_CODE 77)

# The test of file names with letters of other languages. It makes its own disc.
add_test(NAME paths COMMAND "${Python3_EXECUTABLE}" "${ROOT}/native/tests/path_test.py"
  --version "${GAME_VERSION}" --program "$<TARGET_FILE:${GAME_PROGRAM}>" --card-test "$<TARGET_FILE:card-test>"
  --out "${CMAKE_BINARY_DIR}/path-test")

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
