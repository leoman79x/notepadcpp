cmake_minimum_required(VERSION 3.16)

project(NotepadCPP VERSION 0.1.0 LANGUAGES CXX)

find_package(wxWidgets REQUIRED COMPONENTS core base)

add_executable(notepadcpp
    src/main.cpp
)

target_compile_features(notepadcpp PRIVATE cxx_std_17)
set_target_properties(notepadcpp PROPERTIES CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(notepadcpp PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(TARGET wxWidgets::wxWidgets)
    target_link_libraries(notepadcpp PRIVATE wxWidgets::wxWidgets)
else()
    if(wxWidgets_USE_FILE)
        include(${wxWidgets_USE_FILE})
    endif()

    target_link_libraries(notepadcpp PRIVATE ${wxWidgets_LIBRARIES})
endif()
