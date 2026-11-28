cmake_minimum_required(VERSION 3.15)

option(BUILD_VISUALIZER "Build the visualization libary" OFF)
option(BUILD_TESTS "Build the tests" OFF)
option(BUILD_FAST_SIMULATOR "Build fast simulator" OFF)
option(BUILD_DETAILED_SIMULATOR "Build detailed simulator" OFF)
option(BUILD_LATTICE_SIMULATOR "Build lattice simulator" OFF)
option(BUILD_CONE_SIMULATOR "Build cone simulator" OFF)
option(BUILD_FORMULA_SIMULATOR "Build formula simulator" OFF)
option(BUILD_CLI "Build simulator CLI" OFF)
option(BUILD_TOOLS "Build the calibration tools of the detailed simulator" OFF)
option(ENABLE_COVERAGE "Enable code coverage reporting" OFF)
option(ENABLE_WARNINGS "Compile the simulator's own targets with compiler warnings" OFF)

project(BlendingSimulator VERSION 2026.4.1)

# Without a build type CMake compiles without optimization; projects that include this one (the Python bindings) make their own choice
if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR AND NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif ()

include(cmake/Dependencies.cmake)

# After the dependencies, so that only the targets of this project get the warnings, not the fetched libraries
if (ENABLE_WARNINGS)
	if (MSVC)
		add_compile_options(/W4)
	else ()
		add_compile_options(-Wall -Wextra -Wpedantic)
	endif ()
endif ()

if (ENABLE_COVERAGE AND (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang"))
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage")
	set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --coverage")
	set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
endif ()

if (BUILD_TESTS)
	enable_testing()
endif ()

add_subdirectory(BlendingSimulatorLib)

if (BUILD_FAST_SIMULATOR)
	add_subdirectory(BlendingSimulatorFastLib)
endif ()

if (BUILD_DETAILED_SIMULATOR)
	add_subdirectory(BlendingSimulatorDetailedLib)
endif ()

if (BUILD_LATTICE_SIMULATOR)
	add_subdirectory(BlendingSimulatorLatticeLib)
endif ()

if (BUILD_CONE_SIMULATOR)
	add_subdirectory(BlendingSimulatorConeLib)
endif ()

if (BUILD_FORMULA_SIMULATOR)
	add_subdirectory(BlendingSimulatorFormulaLib)
endif ()

if (BUILD_CLI)
	add_subdirectory(BlendingSimulatorCli)
endif ()

if (BUILD_VISUALIZER)
	add_subdirectory(BlendingVisualizer)
endif ()
