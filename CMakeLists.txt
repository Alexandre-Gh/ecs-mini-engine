cmake_minimum_required(VERSION 3.20)
project(rtype)

# Set the C++ standard
set(CMAKE_CXX_STANDARD 17)

# Find SFML
find_package(SFML 2.5 REQUIRED graphics window system audio)
if(NOT SFML_FOUND)
    message(FATAL_ERROR "SFML not found!")
endif()

# If SFML is found, add the include directories and link libraries
include_directories(${SFML_INCLUDE_DIR} "${CMAKE_SOURCE_DIR}/src/")

# Find source files
file(GLOB_RECURSE SRC_FILES "${CMAKE_SOURCE_DIR}/src/*.cpp")
list(FILTER SRC_FILES EXCLUDE REGEX "/build/")
list(FILTER SRC_FILES EXCLUDE REGEX "${CMAKE_SOURCE_DIR}/src/Plugins")

if(NOT SRC_FILES)
    message(FATAL_ERROR "No source files found!")
endif()

# Create the executable
add_executable(rtype ${SRC_FILES})
set_target_properties(rtype PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})


# Link SFML libraries
target_link_libraries(rtype PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)

# Set C++ standard to C++17
target_compile_features(rtype PRIVATE cxx_std_17)

# ECS Library
set(ECS_SOURCE_DIR ${CMAKE_SOURCE_DIR}/src)
file(GLOB_RECURSE ECS_SOURCES "${ECS_SOURCE_DIR}/*.cpp" "${ECS_SOURCE_DIR}/*.hpp")
add_library(ECS STATIC ${ECS_SOURCES})
target_compile_options(ECS PRIVATE -fPIC)

# Set output directory for ECS library
set_target_properties(ECS PROPERTIES ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

target_link_libraries(ECS
    sfml-system
    sfml-window
    sfml-graphics
    sfml-audio
)

# Include ECS headers for other targets
target_include_directories(ECS PUBLIC ${ECS_SOURCE_DIR})

##########################################################
########## Compile all scripts as .so libraries ##########
##########################################################
set(SCRIPT_SOURCE_DIR ${CMAKE_SOURCE_DIR}/ScriptSource)
file(GLOB SCRIPT_FILES "${SCRIPT_SOURCE_DIR}/*.cpp")
set(SCRIPT_OUTPUT_DIR ${CMAKE_SOURCE_DIR}/assets/script)
foreach(SCRIPT_FILE ${SCRIPT_FILES})
    get_filename_component(SCRIPT_NAME ${SCRIPT_FILE} NAME_WE)
    add_library(${SCRIPT_NAME} SHARED ${SCRIPT_FILE})
    target_link_libraries(${SCRIPT_NAME} ECS)
    target_include_directories(${SCRIPT_NAME} PUBLIC ${ECS_SOURCE_DIR})
    set_target_properties(${SCRIPT_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${SCRIPT_OUTPUT_DIR})
endforeach()

########################################################
######### Compile all Plugins as .so libraries #########
########################################################
set(SCRIPT_SOURCE_DIR ${CMAKE_SOURCE_DIR}/Plugins)
file(GLOB_RECURSE PLUGIN_FILES "${SCRIPT_SOURCE_DIR}/*/*.cpp")
set(PLUGIN_OUTPUT_DIR ${CMAKE_SOURCE_DIR}/assets/systems)
set(PREFIXES
    "WindowPlugin" "0_"
    "GravityPlugin" "1_"
    "AccelerationPlugin" "2_"
    "PhysicsPlugin" "3_"
    "MovementPlugin" "4_"
    "ScriptOnCollisionPlugin" "5_"
    "ScriptUpdatePlugin" "6_"
    "ScriptOnClickPlugin" "7_"
    "ScriptOnCameraPlugin" "8_"
    "AnimatePlugin" "9_"
    "ParallaxPlugin" "10_"
    "DrawPlugin" "11_"
    "MetrixPlugin" "12_"
)

foreach(PLUGIN_FILE ${PLUGIN_FILES})
    # Trouver le préfixe correspondant
    get_filename_component(SCRIPT_NAME ${PLUGIN_FILE} NAME_WE)
    set(PREFIX "")
    list(LENGTH PREFIXES PREFIXES_LENGTH)
    math(EXPR NUM_PAIRS "${PREFIXES_LENGTH} / 2")

    foreach(i RANGE 0 ${NUM_PAIRS})
        math(EXPR NAME_INDEX "${i} * 2")
        math(EXPR PREFIX_INDEX "${NAME_INDEX} + 1")
        list(GET PREFIXES ${NAME_INDEX} FILE_NAME)
        list(GET PREFIXES ${PREFIX_INDEX} FILE_PREFIX)
        if("${SCRIPT_NAME}" STREQUAL "${FILE_NAME}")
            set(PREFIX ${FILE_PREFIX})
            break()
        endif()
    endforeach()

    set(LIBRARY_NAME "${PREFIX}${SCRIPT_NAME}") # Nom final de la bibliothèque
    add_library(${LIBRARY_NAME} SHARED ${PLUGIN_FILE})
    target_link_libraries(${LIBRARY_NAME} ECS)
    target_include_directories(${LIBRARY_NAME} PUBLIC ${ECS_SOURCE_DIR})
    set_target_properties(${LIBRARY_NAME} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${PLUGIN_OUTPUT_DIR}
        PREFIX ""
    )
endforeach()
