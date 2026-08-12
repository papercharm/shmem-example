cmake_minimum_required(VERSION 3.20)

project(shared_memory_demo LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

add_executable(shm_writer
    writer.c
    shared.c
    book.c
)


target_compile_options(shm_writer PRIVATE
    -fsanitize=address
)

target_link_options(shm_writer PRIVATE
    -fsanitize=address
)