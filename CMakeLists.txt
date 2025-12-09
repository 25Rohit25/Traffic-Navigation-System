cmake_minimum_required(VERSION 3.10)
project(RouteNavigator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

file(GLOB SOURCES "src/*.cpp")

add_executable(RouteNavigator ${SOURCES})

# Should copy data folder to build directory?
# No, we hardcoded "data/nodes.csv" so user must run from project root or we copy it.
# Let's assume running from project root which is standard for CLI.
