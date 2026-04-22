# 1. Define the minimum version of CMake required
cmake_minimum_required(VERSION 3.10)

# 2. Name your project
project(MultithreadedTaskSystem VERSION 1.0)

# 3. Specify the C++ standard (C++11 is the minimum for <thread>)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 4. Tell CMake where to look for header files (.hpp)
include_directories(include)

# 5. Find the Threads package (Required for multithreading)
find_package(Threads REQUIRED)

# 6. List your source files
set(SOURCES 
    src/main.cpp 
    src/TaskSystem.cpp
)

# 7. Create the executable
add_executable(TaskSystem ${SOURCES})

# 8. Link the Threading library to your executable
target_link_libraries(TaskSystem PRIVATE Threads::Threads)