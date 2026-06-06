cmake_minimum_required(VERSION 3.16)
project(vdscp13 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -------- GoogleTest --------
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)

# -------- our library --------
add_subdirectory(src)

# -------- tests --------
enable_testing()
add_subdirectory(src/test)

# -------- bench and verify --------
# add_subdirectory(src/bench)
# add_subdirectory(src/verify)