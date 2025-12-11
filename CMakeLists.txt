cmake_minimum_required(VERSION 3.22)
project(wet1_2026)

set(CMAKE_CXX_STANDARD 17)

# 1. Library with your implementation
add_library(wet1_lib
        Techsystem26a1.cpp
        # add more .cpp files here if your project grows
)

target_include_directories(wet1_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 2. The required executable for the tester
add_executable(techsystem26a1 main.cpp)
target_link_libraries(techsystem26a1 PRIVATE wet1_lib)

# 3. Fetch tester
include(FetchContent)
FetchContent_Declare(ds_tester
        GIT_REPOSITORY https://github.com/jamalabo1/technion-utils.git
        GIT_TAG 234218-v1-latest
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(ds_tester)

# 4. Attach tester
ds_tester_attach(wet1_lib HW hw1)