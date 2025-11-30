cmake_minimum_required(VERSION 3.14)
project(snake C)
set(CMAKE_C_STANDARD 11)

find_package(PkgConfig REQUIRED)
message(STATUS "PKG_CONFIG_EXECUTABLE: ${PKG_CONFIG_EXECUTABLE}")
message(STATUS "CMAKE_C_COMPILER: ${CMAKE_C_COMPILER}")

# Try pkg-config (quiet so we can handle and print useful info)
pkg_check_modules(SDL2 QUIET sdl2)
message(STATUS "pkg-config: SDL2_FOUND=${SDL2_FOUND}")
message(STATUS "pkg-config: SDL2_VERSION=${SDL2_VERSION}")
message(STATUS "pkg-config: SDL2_CFLAGS=${SDL2_CFLAGS}")
message(STATUS "pkg-config: SDL2_INCLUDE_DIRS=${SDL2_INCLUDE_DIRS}")
message(STATUS "pkg-config: SDL2_LIBRARIES=${SDL2_LIBRARIES}")

# fallback to find_package(SDL2) if pkg-config didn't find it
if(NOT SDL2_FOUND)
    message(STATUS "pkg-config did not find SDL2, trying find_package(SDL2)...")
    find_package(SDL2 QUIET)
    message(STATUS "find_package: SDL2_FOUND=${SDL2_FOUND}")
    message(STATUS "find_package: SDL2_INCLUDE_DIRS=${SDL2_INCLUDE_DIRS}")
    message(STATUS "find_package: SDL2_LIBRARIES=${SDL2_LIBRARIES}")
endif()

if(NOT SDL2_FOUND)
    message(WARNING "SDL2 not found by pkg-config or find_package. If your code needs SDL2, install libsdl2-dev or set PKG_CONFIG_PATH/CMAKE_PREFIX_PATH.")
endif()

# Add MainWindow.c to sources so creatWindow and MainWindow are linked
add_executable(snake main.c MainWindow.c)
target_include_directories(snake PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include ${SDL2_INCLUDE_DIRS})
target_link_libraries(snake PRIVATE ${SDL2_LIBRARIES})

message(STATUS "Final: include dirs -> ${CMAKE_CURRENT_SOURCE_DIR}/include ${SDL2_INCLUDE_DIRS}")
message(STATUS "Final: libraries  -> ${SDL2_LIBRARIES}")