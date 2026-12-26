cmake_minimum_required(VERSION 3.20)
project(zindan_kasifi CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cekirdek
    src/konum.cpp
    src/hatalar.cpp
    src/esya.cpp
    src/iksir.cpp
    src/silah.cpp
    src/oyuncu.cpp
    src/canavar.cpp
    src/goblin.cpp
    src/iskelet.cpp
    src/ejderha.cpp
    src/seviye.cpp
    src/skor_kaydi.cpp
    src/oyun.cpp
)

target_include_directories(cekirdek PUBLIC include)

if(MSVC)
    target_compile_options(cekirdek PUBLIC /W4 /utf-8)
else()
    target_compile_options(cekirdek PUBLIC -Wall -Wextra)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME tum_testler COMMAND testler)
