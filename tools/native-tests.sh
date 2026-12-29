#!/usr/bin/env bash
# Build the native program and run its tests that need no disc.
#
#   sh tools/setup.sh native    one time: json-c and SDL3
#   tools/native-tests.sh
#
# Run it in WSL, in Linux, or in Git Bash on Windows. The workflow
# .github/workflows/native.yml runs this same script. It makes a new build folder,
# build/native/ci, each time.
#
#   CC          the compiler: gcc (default) or clang. On Windows, always the pinned clang.
#   DS_TOOLS    the folder of the pinned tools, as in tools/setup.sh.
#
# It fails if the configure step, the build or a test fails. It also fails if fewer
# than MIN_PASSED tests pass, so that a change of native/CMakeLists.txt cannot
# remove many tests with no notice.
set -eu
cd "$(dirname "$0")/.."

# On Windows, 188 tests passed on 2026-12-26, with window-crt skipped. Linux has 4 fewer: card-busy and
# card-stop-busy of each disc are for Windows only. media-compare is skipped with no numpy.
# Raise this number when you add tests. Lower it only when you remove tests.
MIN_PASSED=184

build=build/native/ci
cc=${CC:-gcc}
case $(uname -s) in
MINGW* | MSYS*)
    # Only the pinned tools. CMakeLists.txt finds json-c and SDL3 in the same folder.
    tools=${DS_TOOLS:-$HOME/.local/share/dragonseeds/tools}
    if [ ! -f "$tools/llvm-mingw/.tag" ]; then
        echo "native-tests: the tools are not in $tools. Run: sh tools/setup.sh native" >&2
        exit 1
    fi
    export PATH="$tools/llvm-mingw/bin:$tools/cmake/bin:$tools/ninja:$PATH"
    cc=clang
    ;;
esac

# On Windows, python3 can be a link to the store that does not run.
python=
for name in python3 python; do
    if "$name" -c 'import sys; sys.exit(sys.version_info < (3, 8))' >/dev/null 2>&1; then
        python=$name
        break
    fi
done
if [ -z "$python" ]; then
    echo "native-tests: install Python 3.8 or later first." >&2
    exit 1
fi

"$cc" --version | head -n 1
cmake --version | head -n 1

rm -rf -- "$build"
# No RECORDS, DISC_US or DISC_JP: these tests need no disc and no emulator.
cmake -S native -B "$build" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER="$cc" \
    -DPython3_EXECUTABLE="$("$python" -c 'import sys; print(sys.executable.replace(chr(92), "/"))')"
cmake --build "$build"

# CTest gives an error for a test that fails, and it writes the counts to a file.
report=$PWD/$build/tests.xml
status=0
ctest --test-dir "$build" --parallel "$(nproc)" --timeout 300 --no-tests=error \
    --output-on-failure --output-junit "$report" || status=$?

passed=$("$python" - "$report" <<'PY'
import sys
import xml.etree.ElementTree as tree

cases = tree.parse(sys.argv[1]).getroot().findall("testcase")
print(sum(case.get("status") == "run" for case in cases))
PY
)
echo "native-tests: $passed tests passed. The minimum is $MIN_PASSED."
if [ "$status" -ne 0 ]; then
    echo "native-tests: FAILED. ctest gave the exit code $status."
    exit 1
fi
if [ "$passed" -lt "$MIN_PASSED" ]; then
    echo "native-tests: FAILED. Too few tests ran. Look at native/CMakeLists.txt."
    exit 1
fi
