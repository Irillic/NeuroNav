# capture: roadmap M2, Programs 1 to 3 (list the cameras, grab, live view).
cmake_minimum_required(VERSION 3.15)   # pylon needs 3.14; 3.15 stops CMake adding /W3 by default (policy CMP0092), so /W4 applies cleanly
project(capture LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# pylon ships release libraries only (docs/coding-guide.md).
if(NOT CMAKE_BUILD_TYPE MATCHES "^(Release|RelWithDebInfo)$")
  message(FATAL_ERROR
    "Build type '${CMAKE_BUILD_TYPE}' is not supported: pylon ships release libraries only. "
    "Configure with -DCMAKE_BUILD_TYPE=Release or RelWithDebInfo.")
endif()

# pylon's CMake files are not found automatically on Windows (docs/log.md, Known pitfalls),
# so point CMake at them through PYLON_DEV_DIR, which the pylon installer sets.
if(NOT DEFINED pylon_DIR)
  if("$ENV{PYLON_DEV_DIR}" STREQUAL "")
    message(FATAL_ERROR
      "PYLON_DEV_DIR is not set in this terminal, so pylon cannot be found. "
      "Check with: echo $env:PYLON_DEV_DIR. If it is empty, sign out of Windows and back in "
      "(app/capture/README.md).")
  endif()
  file(TO_CMAKE_PATH "$ENV{PYLON_DEV_DIR}" pylon_dev_dir)
  string(REGEX REPLACE "/+$" "" pylon_dev_dir "${pylon_dev_dir}")
  set(pylon_DIR "${pylon_dev_dir}/CMake/pylon")
endif()
find_package(pylon 12 REQUIRED)   # the C++ SDK is 12.x; the suite's number (26.x) would not match

# OpenCV: Bayer-to-colour conversion and the live window (docs/third-party.md).
# Found through OpenCV_DIR, which was set for the user when OpenCV was unpacked.
if(NOT DEFINED OpenCV_DIR)
  if("$ENV{OpenCV_DIR}" STREQUAL "")
    message(FATAL_ERROR
      "OpenCV_DIR is not set in this terminal, so OpenCV cannot be found. "
      "Check with: echo $env:OpenCV_DIR. If it is empty, sign out of Windows and back in "
      "(app/capture/README.md).")
  endif()
  file(TO_CMAKE_PATH "$ENV{OpenCV_DIR}" OpenCV_DIR)
endif()
find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui)

# Writes the git commit into build_info.h at every build, so results can cite it
# (docs/coding-guide.md, rule 8).
add_custom_target(build_info
  COMMAND ${CMAKE_COMMAND}
          -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
          -DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/build_info.h
          -P ${CMAKE_CURRENT_SOURCE_DIR}/build_info.cmake
  BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/build_info.h
  COMMENT "Recording the git commit in build_info.h")

add_executable(capture main.cpp recording.cpp)
add_dependencies(capture build_info)
target_include_directories(capture PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(capture PRIVATE pylon::pylon ${OpenCV_LIBS})
target_compile_options(capture PRIVATE /W4)
target_compile_definitions(capture PRIVATE NOMINMAX)  # stops windows.h (via pylon) defining min/max macros
