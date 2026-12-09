# Sestaveni: fxsdk build-fx   (vysledek: Vzorce.g1a)

cmake_minimum_required(VERSION 3.15)
project(Vzorce C)

include(GenerateG1A)
include(Fxconv)
find_package(Gint 2.9 REQUIRED)

set(SOURCES
  src/main.c
  src/formulas.c
  src/solver.c
  src/units.c
  src/numfmt.c
)

add_executable(vzorce ${SOURCES})
target_compile_options(vzorce PRIVATE -Wall -Wextra -Os)
target_link_libraries(vzorce Gint::Gint -lm)

generate_g1a(TARGET vzorce OUTPUT "Vzorce.g1a"
  NAME "Vzorce" INTERNAL "@VZORCE" VERSION "01.00.0000"
  ICON assets-fx/icon.png)
