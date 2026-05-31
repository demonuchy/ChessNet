cmake_minimum_required(VERSION 3.16)
project(chess_server)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем Boost
find_package(Boost REQUIRED COMPONENTS system)

set(SOURCES
    src/chess_engine/main.cpp
    src/chess_engine/board.cpp
    src/piece.cpp
)

set(HEADERS
    includes/chess_engine/types.h
    includes/chess_engine/piece.h
    includes/chess_engine/board.h
)

add_executable(chess_server ${SOURCES} ${HEADERS})

target_link_libraries(chess_server 
    Boost::boost 
    Boost::system
)

# Для отладки
target_compile_definitions(chess_server PRIVATE -DDEBUG)