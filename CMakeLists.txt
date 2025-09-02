cmake_minimum_required(VERSION 3.20)
project(SystemC_Example)

# Enable C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

# Use FetchContent to download SystemC from GitHub
include(FetchContent)
FetchContent_Declare(
    systemc
    GIT_REPOSITORY https://github.com/accellera-official/systemc.git
    GIT_TAG        3.0.1  # Specify a tag or branch for stability
)
FetchContent_MakeAvailable(systemc)

# Create your executable
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE systemc)
target_include_directories(${PROJECT_NAME} PRIVATE ${systemc_SOURCE_DIR}/src)


add_executable(test1 examples/tlm2_getting_started_2cpp.cpp)
target_link_libraries(test1 PRIVATE systemc)
target_include_directories(test1 PRIVATE ${systemc_SOURCE_DIR}/src)

add_executable(learn_dmi examples/learn_dmi.cpp)
target_link_libraries(learn_dmi PRIVATE systemc)
target_include_directories(learn_dmi PRIVATE ${systemc_SOURCE_DIR}/src)

add_executable(learn_b_transport examples/learn_b_transport.cpp)
target_link_libraries(learn_b_transport PRIVATE systemc)
target_include_directories(learn_b_transport PRIVATE ${systemc_SOURCE_DIR}/src)
