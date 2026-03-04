cmake_minimum_required(VERSION 3.16)

project(WordFrequency)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include header files
include_directories(include)

# Add executable
add_executable(wordfreq
    src/main.cpp
    src/WordFrequency.cpp
)

# Link pthread (for MinGW / GCC)
if (MINGW OR UNIX)
    target_link_libraries(wordfreq PRIVATE pthread)
endif()

# Copy sample folder
file(COPY ${CMAKE_SOURCE_DIR}/sample
     DESTINATION ${CMAKE_BINARY_DIR})