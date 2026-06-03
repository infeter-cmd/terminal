add_library(src STATIC
    directory.cpp
    main.cpp
    multi_line_file.cpp
    single_line_file.cpp
    terminal.cpp
    unknown_type_file.cpp
)
target_include_directories(src PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(src PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(src PUBLIC cxx_std_20)