cmake_minimum_required(VERSION 3.16)
project(FluidCurator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ─── Find MySQL Connector/C++ ───────────────────────────────────────────────
# Windows (vcpkg): set MYSQLCONNECTORCPP_DIR or install via vcpkg
# Linux/Mac:       usually found automatically
find_package(PkgConfig QUIET)

if(WIN32)
    # vcpkg path — adjust if your vcpkg root differs
    set(MYSQL_CONNECTOR_ROOT "C:/Program Files/MySQL/MySQL Connector C++ 9.6" CACHE PATH "MySQL Connector C++ root")
    set(MYSQL_INCLUDE_DIR    "${MYSQL_CONNECTOR_ROOT}/include/jdbc")
    set(MYSQL_LIB            "${MYSQL_CONNECTOR_ROOT}/lib64/vs14/mysqlcppconn-static.lib")
else()
    # Linux/macOS — pkg-config or manual
    if(PKG_CONFIG_FOUND)
        pkg_check_modules(MYSQLCPP mysqlcppconn)
    endif()
    if(NOT MYSQLCPP_FOUND)
        set(MYSQL_INCLUDE_DIR "/usr/include/mysql-cppconn-8")
        find_library(MYSQL_LIB NAMES mysqlcppconn REQUIRED)
    else()
        set(MYSQL_INCLUDE_DIR ${MYSQLCPP_INCLUDE_DIRS})
        set(MYSQL_LIB ${MYSQLCPP_LIBRARIES})
    endif()
endif()

# ─── Crow (header-only) ──────────────────────────────────────────────────────
# Download crow_all.h and put it in backend/
# Or: vcpkg install crow  /  brew install crow  /  apt install crow

# ─── Boost (required by Crow) ────────────────────────────────────────────────
find_package(Boost REQUIRED COMPONENTS system)

# ─── Threads ─────────────────────────────────────────────────────────────────
find_package(Threads REQUIRED)

# ─── Build Target ────────────────────────────────────────────────────────────
add_executable(fluid_curator_server
    src/main.cpp
    src/MediaRepository.cpp
)

target_include_directories(fluid_curator_server PRIVATE
    ${CMAKE_SOURCE_DIR}
    include
    ${MYSQL_INCLUDE_DIR}
    ${Boost_INCLUDE_DIRS}
)

target_compile_definitions(fluid_curator_server PRIVATE STATIC_CONCPP)

target_link_libraries(fluid_curator_server PRIVATE
    ${MYSQL_LIB}
    ${Boost_LIBRARIES}
    Threads::Threads
)

# Statically linked, no DLLs to copy
