cmake_minimum_required(VERSION 3.25)
project(mombo_combo_legacy C)

add_executable(mombo_combo_legacy src/main.c)
set_target_properties(mombo_combo_legacy PROPERTIES
    C_STANDARD 17
    C_EXTENSIONS ON
)
target_compile_options(mombo_combo_legacy PRIVATE -Wall -Wextra -Werror)

xsdk_add_xex(mombo_combo_legacy)
