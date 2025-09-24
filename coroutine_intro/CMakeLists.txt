# CMakeList.txt : CMake project for coroutine_intro, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (coroutine_intro "coroutine_intro.cpp" "coroutine_intro.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET coroutine_intro PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
