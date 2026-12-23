
add_library(lib_bench INTERFACE)
target_include_directories(lib_bench INTERFACE
     ${CMAKE_CURRENT_SOURCE_DIR}/benchLib
)

add_subdirectory(random)