
# Collect all .cpp files recursively
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

# Create executable
add_executable(RayTracer ${SOURCES})

# Header include directories
target_include_directories(RayTracer PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../include"
)

# Link dependencies
target_link_libraries(RayTracer PRIVATE
    raylib
    nlohmann_json::nlohmann_json
)

# Compiler warnings
if(MSVC)
    target_compile_options(RayTracer PRIVATE /W4)
else()
    target_compile_options(RayTracer PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
