cmake_minimum_required(VERSION 3.25)
set(CMAKE_BUILD_TYPE Release CACHE STRING "Debug or Release")
project(reeot_russian LANGUAGES C CXX)

set(PKZLIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/PKZLib" CACHE PATH "PKZLib")
if (NOT EXISTS "${PKZLIB_DIR}/contrib/zlib/CMakeLists.txt")
  message(FATAL_ERROR "PKZLib is not there. Run: git submodule update --init --recursive")
endif ()
set(PKZLIB_BUILD_TESTS OFF)
add_subdirectory("${PKZLIB_DIR}" pkzlib EXCLUDE_FROM_ALL)

add_custom_target(tools DEPENDS pkztext pkzfont)

add_executable(russian src/main.cpp src/fonts.cpp src/texts.cpp)
target_compile_features(russian PRIVATE cxx_std_20)
target_link_libraries(russian PRIVATE pkzlib)

set(mod "${CMAKE_BINARY_DIR}/mods/reeot_russian")
file(GLOB_RECURSE files CONFIGURE_DEPENDS text/*.tsv fonts/*.json fonts/*.dds fonts/*.png)
file(CONFIGURE OUTPUT files.txt CONTENT "${files}")
add_custom_command(
  OUTPUT "${mod}/reeot_russian.pkz" "${mod}/mod.toml"
  COMMAND ${CMAKE_COMMAND} -E make_directory "${mod}"
  COMMAND ${CMAKE_COMMAND} -E copy content/mod.toml "${mod}/mod.toml"
  COMMAND russian "${CMAKE_CURRENT_SOURCE_DIR}" "${mod}/reeot_russian.pkz"
  DEPENDS russian content/mod.toml ${files} "${CMAKE_BINARY_DIR}/files.txt"
  WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
  COMMENT "Making reeot_russian"
  VERBATIM
)
add_custom_target(reeot_russian ALL DEPENDS "${mod}/reeot_russian.pkz")
