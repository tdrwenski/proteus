add_executable(02_proteus 02_proteus.cpp)

set_target_properties(02_proteus PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

target_link_libraries(02_proteus PRIVATE proteusFrontend)
