# markers: roadmap M2, Marker detection on still images (D-50).
cmake_minimum_required(VERSION 3.15)   # 3.15 stops CMake adding /W3 by default (policy CMP0092), so /W4 applies cleanly
project(markers LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# OpenCV: the AprilTag 36h11 list and detector are in objdetect (docs/third-party.md).
# Found through OpenCV_DIR, which was set for the user when OpenCV was unpacked.
if(NOT DEFINED OpenCV_DIR)
  if("$ENV{OpenCV_DIR}" STREQUAL "")
    message(FATAL_ERROR
      "OpenCV_DIR is not set in this terminal, so OpenCV cannot be found. "
      "Check with: echo $env:OpenCV_DIR. If it is empty, sign out of Windows and back in "
      "(app/markers/README.md).")
  endif()
  file(TO_CMAKE_PATH "$ENV{OpenCV_DIR}" OpenCV_DIR)
endif()
find_package(OpenCV REQUIRED COMPONENTS core objdetect)

# Writes the git commit into build_info.h at every build, so results can cite it
# (docs/coding-guide.md, rule 8). The script is capture's, shared rather than copied.
add_custom_target(build_info
  COMMAND ${CMAKE_COMMAND}
          -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
          -DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/build_info.h
          -P ${CMAKE_CURRENT_SOURCE_DIR}/../capture/build_info.cmake
  BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/build_info.h
  COMMENT "Recording the git commit in build_info.h")

add_executable(markers main.cpp)
add_dependencies(markers build_info)
target_include_directories(markers PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(markers PRIVATE ${OpenCV_LIBS})
target_compile_options(markers PRIVATE /W4)
