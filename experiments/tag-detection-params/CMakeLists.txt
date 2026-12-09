# tag_params: experiment for roadmap M2, "Tag detection and corner jitter" (README.md).
cmake_minimum_required(VERSION 3.15)
project(tag_params LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT DEFINED OpenCV_DIR)
  if("$ENV{OpenCV_DIR}" STREQUAL "")
    message(FATAL_ERROR "OpenCV_DIR is not set in this terminal (app/markers/README.md).")
  endif()
  file(TO_CMAKE_PATH "$ENV{OpenCV_DIR}" OpenCV_DIR)
endif()
find_package(OpenCV REQUIRED COMPONENTS core imgproc objdetect)

# capture's commit script and recording reader, used as markers uses them.
set(capture_dir ${CMAKE_CURRENT_SOURCE_DIR}/../../app/capture)
add_custom_target(build_info
  COMMAND ${CMAKE_COMMAND}
          -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
          -DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/build_info.h
          -P ${capture_dir}/build_info.cmake
  BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/build_info.h
  COMMENT "Recording the git commit in build_info.h")

add_executable(tag_params main.cpp ${capture_dir}/recording.cpp)
add_dependencies(tag_params build_info)
target_include_directories(tag_params PRIVATE ${CMAKE_CURRENT_BINARY_DIR} ${capture_dir})
target_link_libraries(tag_params PRIVATE ${OpenCV_LIBS})
target_compile_options(tag_params PRIVATE /W4)
target_compile_definitions(tag_params PRIVATE NOMINMAX)
