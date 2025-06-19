# Specify the minimum required CMake version
cmake_minimum_required(VERSION 3.10)

# Define the project name
project(LookasideClient CXX)

# Set the C++ standard (optional, but good practice)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# Find libcurl
find_package(CURL REQUIRED)
# Find openssl
find_package(OpenSSL REQUIRED)


add_library(inicpp INTERFACE)
target_include_directories(inicpp INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
add_library(inicpp::inicpp ALIAS inicpp)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/include/inicpp.h TYPE INCLUDE)

# Add an executable target
# The first argument is the name of the executable, the following are source files
add_executable(lookaside-client lookaside-client.cpp)

# Link libcurl to your target
target_link_libraries(lookaside-client CURL::libcurl)
target_link_libraries(lookaside-client OpenSSL::Crypto OpenSSL::SSL)