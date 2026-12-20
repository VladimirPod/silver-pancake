cmake_minimum_required(VERSION 3.16)
project(sysnav)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Automatic generation of compile_commands.json for clang-tidy and LSP/IDE
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()


file(GLOB SRC_FILES CONFIGURE_DEPENDS "src/*.c")

add_executable(${PROJECT_NAME}
    main.c
    src/sig.c
    src/term.c
    src/keymap.c
    src/t_layout.c
    src/fsd.c
    src/drawing_fsd.c
    src/error.c
    src/file_nav.c
    
    include/t_layout.h
    include/sig.h
    include/term.h
    include/keymap.h
    include/fsd.h
    include/error.h
    include/drawing_fsd.h
    include/file_nav.h
    
)

target_include_directories(${PROJECT_NAME} PRIVATE
    include
    src
)


# Basic strict warnings for GCC and Clang
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall -Wextra -Wpedantic
        -Wshadow -Wconversion -Wsign-conversion
        -Wformat=2 -Wformat-security -Wnull-dereference
    )

    # Flags for Debug (memory and undefined behavior sanitizers)
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:-O0 -g3 -fsanitize=address,undefined -fno-omit-frame-pointer>
    )
    target_link_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:-fsanitize=address,undefined>
    )

    # Flags for Release (optimization and stack protection)
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Release>:-O2 -D_FORTIFY_SOURCE=2 -fstack-protector-strong>
    )

    # Flags for Valgrind / profiling (cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo ..)
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:RelWithDebInfo>:-O1 -g3 -fno-omit-frame-pointer>
    )

    target_compile_definitions(${PROJECT_NAME} PRIVATE _GNU_SOURCE)
endif()
