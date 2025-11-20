cmake_minimum_required(VERSION 3.20)
project(SimpleCurrencyConverter C)

set(CMAKE_C_STANDARD 11)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBADWAITA REQUIRED libadwaita-1)
pkg_check_modules(LIBCURL REQUIRED libcurl)
pkg_check_modules(LIBXML2 REQUIRED libxml-2.0)

add_executable(SimpleCurrencyConverter
    src/main.c
    src/api.c
    src/ui.c
)

target_include_directories(SimpleCurrencyConverter PRIVATE
    ${LIBADWAITA_INCLUDE_DIRS}
    ${LIBCURL_INCLUDE_DIRS}
    ${LIBXML2_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/src/include
)

target_link_libraries(SimpleCurrencyConverter
    ${LIBADWAITA_LIBRARIES}
    ${LIBCURL_LIBRARIES}
    ${LIBXML2_LIBRARIES}
)

target_compile_options(SimpleCurrencyConverter PRIVATE
    ${LIBADWAITA_CFLAGS_OTHER}
    ${LIBCURL_CFLAGS_OTHER}
    ${LIBXML2_CFLAGS_OTHER}
)
