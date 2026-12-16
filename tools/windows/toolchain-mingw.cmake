# Toolchain CMake per compilare il 688 per Windows x86-64 da Linux, con llvm-mingw (clang, libc++, UCRT) e SDL3 MinGW,
# tutti in tools/windows (docs/32_windows.md). Uso:
#   cmake -S engine -B engine/build_win -G Ninja -DCMAKE_MAKE_PROGRAM=tools/venv/bin/ninja \
#         -DCMAKE_TOOLCHAIN_FILE=tools/windows/toolchain-mingw.cmake
# Scritto il 15/12/2026.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

set(M688_WIN_RADICE "${CMAKE_CURRENT_LIST_DIR}")
set(M688_LLVM_MINGW "${M688_WIN_RADICE}/llvm-mingw")
set(M688_SDL3_MINGW "${M688_WIN_RADICE}/sdl3/x86_64-w64-mingw32")
set(M688_MINGW_TRIPLETTA x86_64-w64-mingw32)

set(CMAKE_C_COMPILER   "${M688_LLVM_MINGW}/bin/${M688_MINGW_TRIPLETTA}-clang")
set(CMAKE_CXX_COMPILER "${M688_LLVM_MINGW}/bin/${M688_MINGW_TRIPLETTA}-clang++")
set(CMAKE_RC_COMPILER  "${M688_LLVM_MINGW}/bin/${M688_MINGW_TRIPLETTA}-windres")
set(CMAKE_AR           "${M688_LLVM_MINGW}/bin/${M688_MINGW_TRIPLETTA}-llvm-ar" CACHE FILEPATH "")
set(CMAKE_RANLIB       "${M688_LLVM_MINGW}/bin/${M688_MINGW_TRIPLETTA}-llvm-ranlib" CACHE FILEPATH "")

# le librerie e gli header si cercano solo nella radice di llvm-mingw e in SDL3 MinGW, mai nel sistema Linux
set(CMAKE_FIND_ROOT_PATH "${M688_LLVM_MINGW}/${M688_MINGW_TRIPLETTA}" "${M688_SDL3_MINGW}")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
set(SDL3_DIR "${M688_SDL3_MINGW}/lib/cmake/SDL3" CACHE PATH "SDL3 MinGW")

# le prove e gli strumenti si lanciano con Wine (ctest, add_test)
set(CMAKE_CROSSCOMPILING_EMULATOR wine)
