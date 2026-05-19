cmake_minimum_required(VERSION 3.22)
project(Weather_App)

set(CMAKE_CXX_STANDARD 20)

file(GLOB_RECURSE SOURCES src/*.cpp)

add_executable(Weather_App ${SOURCES})

target_compile_definitions(Weather_App PRIVATE CPPHTTPLIB_OPENSSL_SUPPORT)

target_include_directories(Weather_App PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

# External libs
target_include_directories(Weather_App PRIVATE
        # JSON
        ${CMAKE_SOURCE_DIR}/external/json-develop/single_include

        # HTTP
        ${CMAKE_SOURCE_DIR}/external/cpp-httplib-master

        # JWT
        ${CMAKE_SOURCE_DIR}/external/jwt-cpp-master/include

)

# Library Connector
find_package(OpenSSL REQUIRED)

target_link_libraries(Weather_App PRIVATE
        mysqlcppconn
        argon2
        OpenSSL::SSL
        OpenSSL::Crypto
)