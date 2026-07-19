cmake_minimum_required(VERSION 3.15)
project(BigNumArithmetic C)

# Устанавливаем стандарт C11
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Определяем N как константу компиляции (размер элемента в битах)
add_compile_definitions(N=32)

# Создаем статическую библиотеку
add_library(bignum_lib STATIC
    src/bits_array.c
    src/bignum.c
)

# Указываем директорию с заголовочными файлами
target_include_directories(bignum_lib PUBLIC include)

# Создаем исполняемый файл
add_executable(bignum src/main.c)
target_link_libraries(bignum bignum_lib)

# Включаем тестирование
enable_testing()
add_test(NAME test_basic COMMAND bignum)
