# ~~~
# Copyright (c) 2026
# See the accompanying Manual for the contributors and the way to
# cite this work. Comments and suggestions welcome. Please contact
# Dr. Guanghong Zuo <ghzuo@ucas.ac.cn>
#
# @Author: Dr. Guanghong Zuo
# @Date: 2026-05-23 Saturday 09:46:16
# @Last Modified By: Dr. Guanghong Zuo
# @Last Modified Time: 2026-05-23 Saturday 14:44:33
# ~~~

cmake_minimum_required(VERSION 3.10)
project(CVTreeScale)
enable_language(CXX)

# For Compile
# ##############################################################################
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin)
set(LIBRARY_OUTPUT_PATH ${PROJECT_BINARY_DIR}/lib)
link_directories(${LIBRARY_OUTPUT_PATH})
set(CMAKE_VERBOSE_MAKEFILE on)
add_definitions("-O3 -std=c++17")

# static option
option(STATIC "Build as a static library" OFF)
if(STATIC)
  message(STATUS "Building with STATIC=ON")
  set(CMAKE_FIND_LIBRARY_SUFFIXES .a)
  set(CMAKE_EXE_LINKER_FLAGS "-static -static-libstdc++ -static-libgcc")
endif()

# use CANDA library
if(NOT $ENV{CONDA_PREFIX} STREQUAL "")
  message(STATUS "CURRENT CONDA PREFIX: $ENV{CONDA_PREFIX}")
  set(CMAKE_LIBRARY_PATH "$ENV{CONDA_PREFIX}/lib" ${CMAKE_LIBRARY_PATH})
endif()

# Check required LIABRARIES
set(REQUIRED_LIBRARIES ${REQUIRED_LIBRARIES} z)
foreach(LIB ${REQUIRED_LIBRARIES})
  find_library(THE${LIB} ${LIB})
  if(THE${LIB})
    message("-- Found library " ${LIB} ": " ${THE${LIB}})
    link_libraries(${LIB})
  else()
    message(FATAL_ERROR ${LIB} " library not found!")
  endif()
endforeach()

# find the nlohmann json
find_package(nlohmann_json 3.6 REQUIRED)

# Check the OPENMP
find_package(OpenMP REQUIRED)
if(OPENMP_FOUND)
  set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
  if(APPLE)
    set(CMAKE_EXE_LINKER_FLAGS
        "${CMAKE_EXE_LINKER_FLAGS} -L/usr/local/lib -lomp")
  endif()
endif()

# Check HDF5
find_path(HDF5_INCLUDE NAMES H5Cpp.h)
find_library(HDF5_LIBRARY hdf5)
find_library(HDF5_CXX_LIBRARY hdf5_cpp)
if(HDF5_INCLUDE
   AND HDF5_LIBRARY
   AND HDF5_CXX_LIBRARY)
  add_definitions("-D_HDF5")
  message("-- Found HDF5_CPP Include file: " ${HDF5_INCLUDE})
  include_directories(${HDF5_INCLUDE})
  message("-- Found HDF5 Library: " ${HDF5_LIBRARY})
  link_libraries(${HDF5_LIBRARY})
  message("-- Found HDF5_CPP Library: " ${HDF5_CXX_LIBRARY})
  link_libraries(${HDF5_CXX_LIBRARY})
else()
  message("-- HDF5 format will not support!")
endif()

# include subdirectories
add_subdirectory(kit)
add_subdirectory(scale)
