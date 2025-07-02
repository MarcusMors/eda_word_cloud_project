cmake_minimum_required(VERSION 3.11)
project(SStree 
    VERSION 1.0.0
    DESCRIPTION "SS-Tree Implementation with Image Search Interface"
    LANGUAGES C CXX)

# =============================================================================
# Build Type Configuration
# =============================================================================
if(CMAKE_CONFIGURATION_TYPES)
    if(NOT "Profile" IN_LIST CMAKE_CONFIGURATION_TYPES)
        list(APPEND CMAKE_CONFIGURATION_TYPES Profile)
    endif()
else()
    set(allowableBuildTypes Debug Release Profile)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "${allowableBuildTypes}")
    if(NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
        message(STATUS "Debug build type will be used by default")
    elseif(NOT CMAKE_BUILD_TYPE IN_LIST allowableBuildTypes)
        message(FATAL_ERROR "Invalid build type: ${CMAKE_BUILD_TYPE}")
    endif()
endif()

# =============================================================================
# Compiler and Standard Settings
# =============================================================================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# =============================================================================
# Build Type Specific Flags
# =============================================================================
message(STATUS "Configuring build type: ${CMAKE_BUILD_TYPE}")
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "Adding DEBUG configuration with sanitizers and warnings")
    add_compile_options(
        -Wall -Wextra -Wpedantic
        -Wimplicit-fallthrough 
        -Wsign-conversion
        -pthread
    )
    
    # Address Sanitizer
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
    
    # Undefined Behavior Sanitizer
    add_compile_options(-fsanitize=undefined)
    add_link_options(-fsanitize=undefined)
    
    # Stack protector
    add_compile_options(-fstack-protector-strong)
    
    # Debug symbols and no optimization
    add_compile_options(-O0 -g3)
    
    # Colorized output for GCC
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        add_compile_options(-fdiagnostics-color=always)
    endif()
else()
    message(STATUS "Adding RELEASE configuration with optimizations")
    add_compile_options(
        -O3
        -march=native
        -ftree-vectorize
        -fdata-sections
        -ffunction-sections
    )
    
    # Enable Link Time Optimization if supported
    include(CheckIPOSupported)
    check_ipo_supported(RESULT result)
    if(result)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
    endif()
endif()

# =============================================================================
# Source Files and Libraries
# =============================================================================
# Common source files that will be shared between executables
set(COMMON_SOURCE_FILES
    params.h
    Point.h
    SStree.cpp
    SStree.h
    indexing.cpp
)

# Create a library with the common code
add_library(ss_tree_lib STATIC ${COMMON_SOURCE_FILES})
target_include_directories(ss_tree_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Test executable sources
set(TEST_SOURCE_FILES
    main.cpp
)

# Interface executable sources (separate C and C++ files)
set(INTERFACE_CPP_FILES
    Interface.cpp
    CortexAPI.cpp
    CortexAPI.h
)

set(INTERFACE_C_FILES
    tinyfiledialogs.c
)

# =============================================================================
# Dependencies
# =============================================================================
find_package(CURL REQUIRED)
find_package(HDF5 COMPONENTS CXX REQUIRED)
find_package(SFML 2.5 COMPONENTS graphics network REQUIRED)

# =============================================================================
# Targets and Linking
# =============================================================================
# Test executable
add_executable(ss_tree_test ${TEST_SOURCE_FILES})
target_link_libraries(ss_tree_test PRIVATE ss_tree_lib)

# Interface executable
add_executable(ss_tree_interface 
    ${INTERFACE_CPP_FILES}
    ${INTERFACE_C_FILES}
)

# Set C standard for tinyfiledialogs
set_source_files_properties(${INTERFACE_C_FILES} PROPERTIES LANGUAGE C)

# Link libraries
target_link_libraries(ss_tree_lib PRIVATE ${HDF5_CXX_LIBRARIES})
target_include_directories(ss_tree_lib PRIVATE ${HDF5_CXX_INCLUDE_DIRS})

target_link_libraries(ss_tree_interface 
    PRIVATE 
    ss_tree_lib
    ${CURL_LIBRARIES}
    sfml-graphics 
    sfml-network 
)

target_include_directories(ss_tree_interface 
    PRIVATE 
    ${CURL_INCLUDE_DIRS} 
    ${HDF5_CXX_INCLUDE_DIRS}
)

if(UNIX)
    target_link_libraries(ss_tree_interface
        PRIVATE
        X11  # Required by tinyfiledialogs on X11 systems
        dl   # Dynamic linking library
    )
endif()

# =============================================================================
# Custom Targets
# =============================================================================
add_custom_target(compile_test
    DEPENDS ss_tree_test
)

add_custom_target(run_test
    COMMAND ss_tree_test
    DEPENDS ss_tree_test
    WORKING_DIRECTORY ${CMAKE_PROJECT_DIR}
)

add_custom_target(test
    COMMAND ss_tree_test
    DEPENDS ss_tree_test
    WORKING_DIRECTORY ${CMAKE_PROJECT_DIR}
)

add_custom_target(compile_interface
    DEPENDS ss_tree_interface
)

add_custom_target(run_interface
    COMMAND ss_tree_interface
    DEPENDS ss_tree_interface
    WORKING_DIRECTORY ${CMAKE_PROJECT_DIR}
)

add_custom_target(interface
    COMMAND ss_tree_interface
    DEPENDS ss_tree_interface
    WORKING_DIRECTORY ${CMAKE_PROJECT_DIR}
)