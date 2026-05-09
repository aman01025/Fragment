cmake_minimum_required(VERSION 3.10)

project(Fragment)

set(CMAKE_CXX_STANDARD 17)

# Server executable
add_executable(server src/server/server.cpp)

# Client executable
add_executable(client src/client/client.cpp)

# Boost include
target_include_directories(server PRIVATE "C:/boost/boost_1_91_0")
target_include_directories(client PRIVATE "C:/boost/boost_1_91_0")

# Windows socket library
target_link_libraries(server ws2_32 mswsock)
target_link_libraries(client ws2_32)

# Output location
set_target_properties(server PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
)

set_target_properties(client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
)