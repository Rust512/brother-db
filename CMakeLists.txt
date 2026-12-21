cmake_minimum_required(VERSION 3.20)
project(brother-db LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB SUBDIRS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *)
foreach(SUBDIR ${SUBDIRS})
    # Skip hidden directories like .zed or .git,
    # and ensure it actually has a CMakeLists.txt
    if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${SUBDIR}
       AND NOT ${SUBDIR} MATCHES "^\\."
       AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${SUBDIR}/CMakeLists.txt)
        add_subdirectory(${SUBDIR})
    endif()
endforeach()


add_library(project_options INTERFACE)

# Include all compile time warnings
if(MSVC)
    target_compile_options(project_options INTERFACE /W4)
else()
    target_compile_options(project_options INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Wnull-dereference
        -Wcast-qual
        -Wcast-align
        -Wzero-as-null-pointer-constant
        $<$<CXX_COMPILER_ID:GNU>:-Wdangling-pointer=2 -Wuse-after-free=2>
        $<$<CXX_COMPILER_ID:Clang>:-Wdangling -Wcompare-distinct-pointer-types>
    )

    # Apply AddressSanitizer and UndefinedBehaviorSanitizer in Debug builds
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(project_options INTERFACE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )
        target_link_options(project_options INTERFACE
            -fsanitize=address,undefined
        )
    endif()
endif()

add_library(
    core_lib
    src/Page.cpp
    src/DynamicByteArray.cpp
    src/DynamicBitSet.cpp
)

target_include_directories(core_lib PUBLIC include)

add_executable(app src/main.cpp)
target_link_libraries(core_lib PRIVATE project_options)
target_link_libraries(app PRIVATE core_lib)

include(FetchContent)
FetchContent_Declare(
    google_test
    GIT_REPOSITORY https://github.com/google/googletest
    GIT_TAG v1.18.0
)
FetchContent_MakeAvailable(google_test)

enable_testing()

add_executable(
    unit_tests
    tests/PrerequisiteTest.cpp
    tests/DynamicByteArrayTest.cpp
    tests/DynamicBitSetTest.cpp
)
target_link_libraries(unit_tests
    PRIVATE core_lib GTest::gtest_main project_options
)

include(GoogleTest)
gtest_discover_tests(unit_tests)

# Find clang-tidy on your system
# (optional so builds still work if not installed)
find_program(CLANG_TIDY_EXE NAMES clang-tidy)

if(CLANG_TIDY_EXE)
    set(CLANG_TIDY_COMMAND
        "${CLANG_TIDY_EXE}"
        "-checks=-*,bugprone-*,clang-analyzer-*,modernize-use-nullptr,performance-*"
        "--extra-arg=-Wno-unknown-warning-option"
    )

    set_target_properties(
        core_lib PROPERTIES CXX_CLANG_TIDY "${CLANG_TIDY_COMMAND}"
    )
    set_target_properties(
        unit_tests PROPERTIES CXX_CLANG_TIDY "${CLANG_TIDY_COMMAND}"
    )
endif()
