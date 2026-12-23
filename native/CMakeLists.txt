# The native build of Dragon Seeds: the game C and the platform layer.
#
#   cmake -S native -B build/native/us/gcc -G Ninja -DCMAKE_C_COMPILER=gcc
#   cmake --build build/native/us/gcc
#   build/native/us/gcc/dragon-seeds-us
#
# It makes one x86-64 program from the exe and the seven overlays of one disc.
# It needs Python 3.8 and a C compiler (GCC or clang). It does not need a disc.
# The game data is not in the program yet, and most library functions are not
# ready. So the program stops at the first library function that is not ready.

cmake_minimum_required(VERSION 3.20)
project(DragonSeeds C)

set(GAME_VERSION "us" CACHE STRING "The disc: us. The link of jp is not tested.")
set(GAME_PREFIX "" CACHE STRING "One more prefix for each name of the game C.")
set_property(CACHE GAME_VERSION PROPERTY STRINGS us jp)

if(NOT CMAKE_C_COMPILER_ID MATCHES "^(GNU|Clang)$")
  message(FATAL_ERROR "Use GCC or clang. This compiler is ${CMAKE_C_COMPILER_ID}.")
endif()
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "The build type." FORCE)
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

string(TOUPPER "${GAME_VERSION}" VERSION_NAME)
set(GAME_PROGRAM "dragon-seeds-${GAME_VERSION}")
add_executable(${GAME_PROGRAM}
  platform/main.c
  platform/libc2.c
  platform/ps1_addr.c
  platform/psyq_data.c
  platform/psyq_not_ready.c
  platform/gte_not_ready.c)
target_include_directories(${GAME_PROGRAM} PRIVATE platform "${ROOT}/include")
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
  list(TRANSFORM files PREPEND "${ROOT}/")
  add_library(game_${image} OBJECT ${files})
  target_include_directories(game_${image} PRIVATE platform "${ROOT}/include")
  target_compile_definitions(game_${image} PRIVATE VERSION_${VERSION_NAME} DISC_DATA_LOADER)
  target_compile_options(game_${image} PRIVATE
    -std=gnu89 -fno-strict-aliasing -fwrapv -fno-common
    -include "${NAMES_DIR}/names_${image}.h"
    -Wall -Wno-error=incompatible-pointer-types)
  # The compiler does not always see a change of a file that -include names.
  set_property(SOURCE ${files} TARGET_DIRECTORY game_${image}
    APPEND PROPERTY OBJECT_DEPENDS "${NAMES_DIR}/names_${image}.h")
  target_link_libraries(${GAME_PROGRAM} PRIVATE game_${image})
endforeach()
