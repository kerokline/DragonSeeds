#!/bin/sh
# Fetch the pinned build tools and check each download's SHA-256.
#
#   sh tools/setup.sh           all tools
#   sh tools/setup.sh native    only json-c and SDL3, for the native build
#
# Run it in WSL or Linux. The form "native" also runs in Git Bash on Windows, and it
# gets the compiler, CMake and Ninja too. The tools go to $DS_TOOLS, or by default to
# ~/.local/share/dragonseeds/tools (in WSL, on the Linux file system). Every pin is a
# release tag or a commit, and every download has a SHA-256 here. A hash that
# does not match stops the script. Run it again at any time: a tool that is
# already in place is not fetched again. A pin change is a commit of its own
# (docs/toolchain.md, "Pinning").
set -eu
cd "$(dirname "$0")/.."

what=${1:-all}
case $what in
all | native) ;;
*)
	echo "setup: unknown argument: $what (use native, or nothing)" >&2
	exit 1
	;;
esac

TOOLS=${DS_TOOLS:-$HOME/.local/share/dragonseeds/tools}

# --- Pins --------------------------------------------------------------------
# GCC 2.8.1 for PS1, from decompals/old-gcc. Hash from the release metadata.
GCC_URL=https://github.com/decompals/old-gcc/releases/download/0.17/gcc-2.8.1-psx.tar.gz
GCC_SHA256=f6f6e883942d4d3289d048236c672e71ed410e546aaae8ff655952f1567e1be0

# GCC 2.8.0 for PS1, from decompals/old-gcc, for the US game code. Hash from
# the release metadata.
GCC280_URL=https://github.com/decompals/old-gcc/releases/download/0.17/gcc-2.8.0-psx.tar.gz
GCC280_SHA256=1a3c956fe8aea5ebdb251749d95de2c84f023530584d7bd663744b5ec24050b7

# Cygnus GCC cygnus-2.7.2-970404 (SN build for PS1) from decompals/old-gcc,
# for the JP disc (docs/toolchain.md, "JP compiler"). Hash from the release
# metadata.
GCC_CDK_URL=https://github.com/decompals/old-gcc/releases/download/0.17/gcc-2.7.2-cdk.tar.gz
GCC_CDK_SHA256=42bb0df96db11a9b5d2e23d78bdc962791f40046280d3d360da93fe5eef6f0bb

# GCC 2.7.2 for PS1, from decompals/old-gcc, for the US LZSS file
# (docs/toolchain.md, section 6). Hash from the release metadata.
GCC272_URL=https://github.com/decompals/old-gcc/releases/download/0.17/gcc-2.7.2-psx.tar.gz
GCC272_SHA256=500a459b3485e885a8d302cac23c2a4632f3900e03a09153f6190699fd723571

# binutils 2.40 and cpp 12.3.0 for mipsel-none-elf, from the PSn00bSDK v0.24
# release. We use its as, ld, objcopy and cpp. We do not use its gcc.
BINUTILS_URL=https://github.com/Lameguy64/PSn00bSDK/releases/download/v0.24/gcc-mipsel-none-elf-12.3.0-linux.zip
BINUTILS_SHA256=228f031a25cf2687d8845fd1421f625bafc211fa27da428e458e80d030a726f8

# maspsx (mkst/maspsx), the ASPSX emulation between cc1 and as.
MASPSX_COMMIT=670417cf5bd5d9dae4a962b18f400363670da5c5
MASPSX_URL=https://github.com/mkst/maspsx/archive/$MASPSX_COMMIT.tar.gz
MASPSX_SHA256=9fc50654eab3aa2d5b14f50afd3225fd93e1d2031f9b4595947d3211e63e8485

# m2c (matt-kempster/m2c), the first-draft decompiler.
M2C_COMMIT=c632946b8cfbe8fce442b522dba92dfa72f1f317
M2C_URL=https://github.com/matt-kempster/m2c/archive/$M2C_COMMIT.tar.gz
M2C_SHA256=b95b6eabd4c879292b896120cbf8e2bb8aed9700cd83d45e964f145f99be47e2

# json-c (json-c/json-c), the JSON reader of the native build
# (docs/native-data.md, "json-c"). Not 0.18: in strict mode it refuses each
# byte above 0x7F, so it cannot read the JP text.
JSONC_TAG=json-c-0.19-20260627
JSONC_URL=https://github.com/json-c/json-c/archive/refs/tags/$JSONC_TAG.tar.gz
JSONC_SHA256=f17a6d7d265cf840dfd8f0f46a606d98c6b5b26dc7cfe27275d1546a213086c8

# SDL3 (libsdl-org/SDL), the window and the controllers of the native build
# (docs/native-plan.md, "Decisions"). Hash from the release metadata.
SDL3_VERSION=3.4.22
SDL3_URL=https://github.com/libsdl-org/SDL/releases/download/release-$SDL3_VERSION/SDL3-$SDL3_VERSION.tar.gz
SDL3_SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427

# The compiler, CMake and Ninja of the native build on Windows. llvm-mingw has clang 22.1.8,
# the version of the compares with the emulator on Windows (docs/native-plan.md). Hashes from
# the release metadata.
LLVM_MINGW_TAG=20260616
LLVM_MINGW_URL=https://github.com/mstorsjo/llvm-mingw/releases/download/$LLVM_MINGW_TAG/llvm-mingw-$LLVM_MINGW_TAG-ucrt-x86_64.zip
LLVM_MINGW_SHA256=b9b68a4d276e16fa25802aaba458e4638f64b3884c290aaccdc2d87083b6ca35
CMAKE_VERSION=3.31.12
CMAKE_URL=https://github.com/Kitware/CMake/releases/download/v$CMAKE_VERSION/cmake-$CMAKE_VERSION-windows-x86_64.zip
CMAKE_SHA256=0c4baa40f28b3f8225eb3fdf6946c987b4fe901403b4eaf2fbbd9378100aaa0c
NINJA_VERSION=1.13.2
NINJA_URL=https://github.com/ninja-build/ninja/releases/download/v$NINJA_VERSION/ninja-win.zip
NINJA_SHA256=07fc8261b42b20e71d1720b39068c2e14ffcee6396b76fb7a795fb460b78dc65

# uv makes the Python environment. It installs the pinned Python and then
# tools/requirements.txt with --require-hashes.
UV_URL=https://github.com/astral-sh/uv/releases/download/0.14.0/uv-x86_64-unknown-linux-gnu.tar.gz
UV_SHA256=5ef099434875a9c9178db4c6d058b829f9b0619aaf9258ee38dec848acc216b9
PYTHON_VERSION=3.14.4

# --- Checks ------------------------------------------------------------------
case $(uname -s)-$(uname -m) in
Linux-x86_64)
	host=linux
	host_tools="unzip make python3 cmake cc"
	;;
MINGW*-x86_64 | MSYS*-x86_64)
	host=windows
	# Not each Git Bash has unzip, and its tar cannot read a .zip. The tar of Windows can.
	host_tools=
	windows_tar=$(cygpath -u "$SYSTEMROOT")/System32/tar.exe
	if [ ! -x "$windows_tar" ]; then
		echo "setup: $windows_tar is not there. Windows 10 version 1803 and later have it." >&2
		exit 1
	fi
	if [ "$what" != native ]; then
		echo "setup: on Windows, use: sh tools/setup.sh native. The other tools need WSL or Linux." >&2
		exit 1
	fi
	;;
*)
	echo "setup: run this script in WSL or Linux on x86-64 (this is $(uname -s)-$(uname -m))" >&2
	exit 1
	;;
esac
case $TOOLS in
/mnt/*)
	echo "setup: put the tools on the Linux file system, not in $TOOLS (docs/HANDOFF.md, Traps)" >&2
	exit 1
	;;
esac
missing=
for tool in curl tar gzip sha256sum patch $host_tools; do
	command -v "$tool" >/dev/null 2>&1 || missing="$missing $tool"
done
if [ -n "$missing" ]; then
	echo "setup: install these host tools first:$missing" >&2
	exit 1
fi
for pin in MASPSX_SHA256 M2C_SHA256; do
	eval "value=\${$pin}"
	if [ -z "$value" ]; then
		echo "setup: $pin is not recorded in tools/setup.sh. Record it before you use the script." >&2
		exit 1
	fi
done

step() { printf 'setup: %s\n' "$*"; }

# fetch URL SHA256 FILE: download to FILE and check the hash. A file that is
# already there is checked again and not downloaded.
fetch() {
	if [ ! -f "$3" ]; then
		mkdir -p "$(dirname "$3")"
		curl --fail --location --silent --show-error --retry 3 -o "$3.part" "$1"
		mv -f "$3.part" "$3"
	fi
	if ! printf '%s  %s\n' "$2" "$3" | sha256sum -c --status -; then
		echo "setup: SHA-256 mismatch for $3 (from $1)" >&2
		echo "setup: expected $2" >&2
		echo "setup: got      $(sha256sum "$3" | cut -d' ' -f1)" >&2
		echo "setup: the file is kept for inspection. Remove it to try again." >&2
		exit 1
	fi
}

DL=$TOOLS/downloads
mkdir -p "$DL"

# --- The Windows toolchain ----------------------------------------------------
# unzip_tool NAME VERSION URL SHA256 ROOT: unpack the folder ROOT of a .zip to $TOOLS/NAME.
# ROOT is "." for a .zip with no folder.
unzip_tool() {
	if [ ! -f "$TOOLS/$1/.tag" ] || [ "$(cat "$TOOLS/$1/.tag")" != "$2" ]; then
		step "$1 ($2)"
		fetch "$3" "$4" "$DL/$1-$2.zip"
		rm -rf -- "${TOOLS:?}/$1" "${TOOLS:?}/$1.new"
		mkdir -p "$TOOLS/$1.new"
		"$windows_tar" -xf "$DL/$1-$2.zip" -C "$TOOLS/$1.new"
		if [ "$5" = . ]; then
			mv "$TOOLS/$1.new" "$TOOLS/$1"
		else
			mv "$TOOLS/$1.new/$5" "$TOOLS/$1"
			rmdir "$TOOLS/$1.new"
		fi
		echo "$2" >"$TOOLS/$1/.tag"
	fi
}
host_options=
if [ "$host" = windows ]; then
	unzip_tool llvm-mingw "$LLVM_MINGW_TAG" "$LLVM_MINGW_URL" "$LLVM_MINGW_SHA256" "llvm-mingw-$LLVM_MINGW_TAG-ucrt-x86_64"
	unzip_tool cmake "$CMAKE_VERSION" "$CMAKE_URL" "$CMAKE_SHA256" "cmake-$CMAKE_VERSION-windows-x86_64"
	unzip_tool ninja "$NINJA_VERSION" "$NINJA_URL" "$NINJA_SHA256" .
	PATH=$TOOLS/llvm-mingw/bin:$TOOLS/cmake/bin:$TOOLS/ninja:$PATH
	export PATH
	host_options="-G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++"
fi

# --- json-c -------------------------------------------------------------------
# A static library for the host, in $TOOLS/json-c. Release 0.19 has a call to
# free memory inside assert(), so a release build frees no tree
# (tools/patches/json-c-put.patch, upstream issue 1041). Upstream has the fix
# after 0.19. Remove the patch when a release has it.
if [ ! -f "$TOOLS/json-c/.tag" ] || [ "$(cat "$TOOLS/json-c/.tag")" != "$JSONC_TAG" ]; then
	step "json-c ($JSONC_TAG)"
	fetch "$JSONC_URL" "$JSONC_SHA256" "$DL/$JSONC_TAG.tar.gz"
	rm -rf -- "${TOOLS:?}/json-c" "${TOOLS:?}/json-c-src"
	mkdir -p "$TOOLS/json-c-src"
	# Without its tests: some of them are links, and Git Bash cannot make these.
	tar -xzf "$DL/$JSONC_TAG.tar.gz" -C "$TOOLS/json-c-src" --strip-components=1 --exclude='*.test'
	patch -d "$TOOLS/json-c-src" -p1 <tools/patches/json-c-put.patch
	cmake -S "$TOOLS/json-c-src" -B "$TOOLS/json-c-src/build" $host_options -DCMAKE_BUILD_TYPE=Release \
		-DBUILD_SHARED_LIBS=OFF -DBUILD_TESTING=OFF -DBUILD_APPS=OFF -DDISABLE_WERROR=ON \
		-DCMAKE_INSTALL_PREFIX="$TOOLS/json-c" >/dev/null
	cmake --build "$TOOLS/json-c-src/build" --parallel "$(nproc)" >/dev/null
	cmake --install "$TOOLS/json-c-src/build" >/dev/null
	cp "$TOOLS/json-c-src/COPYING" "$TOOLS/json-c/COPYING"
	echo "$JSONC_TAG" >"$TOOLS/json-c/.tag"
fi

# --- SDL3 ---------------------------------------------------------------------
# A static library for the host, in $TOOLS/sdl3. SDL finds the headers of X11 and
# Wayland itself. With none of them, SDL_UNIX_CONSOLE_BUILD lets the build go on:
# the program then runs, but it cannot open a window. XTEST sends false input to other
# programs, so we do not use it.
if [ ! -f "$TOOLS/sdl3/.tag" ] || [ "$(cat "$TOOLS/sdl3/.tag")" != "$SDL3_VERSION" ]; then
	step "SDL3 ($SDL3_VERSION)"
	fetch "$SDL3_URL" "$SDL3_SHA256" "$DL/SDL3-$SDL3_VERSION.tar.gz"
	rm -rf -- "${TOOLS:?}/sdl3" "${TOOLS:?}/sdl3-src"
	mkdir -p "$TOOLS/sdl3-src"
	tar -xzf "$DL/SDL3-$SDL3_VERSION.tar.gz" -C "$TOOLS/sdl3-src" --strip-components=1
	cmake -S "$TOOLS/sdl3-src" -B "$TOOLS/sdl3-src/build" $host_options -DCMAKE_BUILD_TYPE=Release \
		-DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST_LIBRARY=OFF -DSDL_UNIX_CONSOLE_BUILD=ON -DSDL_X11_XTEST=OFF \
		-DCMAKE_INSTALL_PREFIX="$TOOLS/sdl3" >/dev/null
	cmake --build "$TOOLS/sdl3-src/build" --parallel "$(nproc)" >/dev/null
	cmake --install "$TOOLS/sdl3-src/build" >/dev/null
	echo "$SDL3_VERSION" >"$TOOLS/sdl3/.tag"
fi

if [ "$what" = native ]; then
	step "done. json-c and SDL3 are in $TOOLS"
	exit 0
fi

# --- GCC 2.8.1 ----------------------------------------------------------------
if [ ! -x "$TOOLS/gcc-2.8.1/cc1" ]; then
	step "GCC 2.8.1"
	fetch "$GCC_URL" "$GCC_SHA256" "$DL/gcc-2.8.1-psx.tar.gz"
	mkdir -p "$TOOLS/gcc-2.8.1"
	tar -xzf "$DL/gcc-2.8.1-psx.tar.gz" -C "$TOOLS/gcc-2.8.1"
fi

# --- GCC 2.8.0 (US) -----------------------------------------------------------
if [ ! -x "$TOOLS/gcc-2.8.0/cc1" ]; then
	step "GCC 2.8.0 (US)"
	fetch "$GCC280_URL" "$GCC280_SHA256" "$DL/gcc-2.8.0-psx.tar.gz"
	mkdir -p "$TOOLS/gcc-2.8.0"
	tar -xzf "$DL/gcc-2.8.0-psx.tar.gz" -C "$TOOLS/gcc-2.8.0"
fi

# --- Correct GCC 2.8.0 and 2.8.1 ----------------------------------------------
# The two cc1 files have one fault from the compiler that built them
# (tools/fix_cc1.py; docs/toolchain.md, section 9). This also corrects an install
# that is already there. A file with an unknown SHA-256 stops the script.
python3 tools/fix_cc1.py "$TOOLS"

# --- GCC cygnus-2.7.2-970404 (JP) ----------------------------------------------
if [ ! -x "$TOOLS/gcc-2.7.2-cdk/cc1" ]; then
	step "GCC cygnus-2.7.2-970404 (JP)"
	fetch "$GCC_CDK_URL" "$GCC_CDK_SHA256" "$DL/gcc-2.7.2-cdk.tar.gz"
	mkdir -p "$TOOLS/gcc-2.7.2-cdk"
	tar -xzf "$DL/gcc-2.7.2-cdk.tar.gz" -C "$TOOLS/gcc-2.7.2-cdk"
fi

# --- GCC 2.7.2 (US LZSS file) -------------------------------------------------
if [ ! -x "$TOOLS/gcc-2.7.2/cc1" ]; then
	step "GCC 2.7.2 (US LZSS file)"
	fetch "$GCC272_URL" "$GCC272_SHA256" "$DL/gcc-2.7.2-psx.tar.gz"
	mkdir -p "$TOOLS/gcc-2.7.2"
	tar -xzf "$DL/gcc-2.7.2-psx.tar.gz" -C "$TOOLS/gcc-2.7.2"
fi

# --- binutils and cpp ---------------------------------------------------------
if [ ! -x "$TOOLS/binutils/bin/mipsel-none-elf-as" ]; then
	step "binutils (PSn00bSDK v0.24)"
	fetch "$BINUTILS_URL" "$BINUTILS_SHA256" "$DL/gcc-mipsel-none-elf-12.3.0-linux.zip"
	mkdir -p "$TOOLS/binutils"
	unzip -q -o "$DL/gcc-mipsel-none-elf-12.3.0-linux.zip" -d "$TOOLS/binutils"
	chmod +x "$TOOLS"/binutils/bin/*
fi

# --- maspsx and m2c -----------------------------------------------------------
# extract_commit NAME URL SHA256: unpack a commit archive to $TOOLS/NAME.
extract_commit() {
	if [ ! -f "$TOOLS/$1/.commit" ]; then
		step "$1"
		fetch "$2" "$3" "$DL/$1.tar.gz"
		rm -rf -- "${TOOLS:?}/$1"
		mkdir -p "$TOOLS/$1"
		tar -xzf "$DL/$1.tar.gz" -C "$TOOLS/$1" --strip-components=1
		basename "$2" .tar.gz >"$TOOLS/$1/.commit"
	fi
}
extract_commit maspsx "$MASPSX_URL" "$MASPSX_SHA256"
# maspsx takes "lui" for a load that expands through $at, and then leaves
# out a nop that ASPSX writes (tools/patches/maspsx-lui.patch). Upstream has
# no fix. The test below also patches an install that is already there.
if ! grep -q 'l(?!ui' "$TOOLS/maspsx/maspsx/__init__.py"; then
	step "maspsx: lui patch"
	patch -d "$TOOLS/maspsx" -p1 <tools/patches/maspsx-lui.patch
fi
extract_commit m2c "$M2C_URL" "$M2C_SHA256"

# --- Python environment -------------------------------------------------------
if [ ! -x "$TOOLS/uv/uv" ]; then
	step "uv"
	fetch "$UV_URL" "$UV_SHA256" "$DL/uv.tar.gz"
	mkdir -p "$TOOLS/uv"
	tar -xzf "$DL/uv.tar.gz" -C "$TOOLS/uv" --strip-components=1
fi
UV=$TOOLS/uv/uv
export UV_PYTHON_INSTALL_DIR="$TOOLS/python"
export UV_CACHE_DIR="$TOOLS/uv-cache"
if [ ! -x "$TOOLS/venv/bin/python" ] ||
	[ "$("$TOOLS/venv/bin/python" -c 'import platform; print(platform.python_version())')" != "$PYTHON_VERSION" ]; then
	step "Python $PYTHON_VERSION"
	"$UV" python install --quiet "$PYTHON_VERSION"
	rm -rf -- "${TOOLS:?}/venv"
	"$UV" venv --quiet --python "$PYTHON_VERSION" --python-preference only-managed "$TOOLS/venv"
fi
step "Python packages (tools/requirements.txt)"
VIRTUAL_ENV="$TOOLS/venv" "$UV" pip install --quiet --require-hashes -r tools/requirements.txt

step "done. The tools are in $TOOLS"
step "next: make extract && make"
