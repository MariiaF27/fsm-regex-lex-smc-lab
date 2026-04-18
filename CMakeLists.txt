cmake_minimum_required(VERSION 3.28)
project(lab1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(FLEX REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Генерируем lex.yy.cc из lexer.l
FLEX_TARGET(Scanner
        lexer.l
        ${CMAKE_CURRENT_BINARY_DIR}/lex.yy.cc
)

# FLEX_INCLUDE_DIRS содержит правильный путь к FlexLexer.h
include_directories(${FLEX_INCLUDE_DIRS})

set(SMC_JAR "${CMAKE_CURRENT_SOURCE_DIR}/Smc.jar")
set(SMC_GEN_SRC "${CMAKE_CURRENT_BINARY_DIR}/Recognizer_sm.cpp")
set(SMC_GEN_HDR "${CMAKE_CURRENT_BINARY_DIR}/Recognizer_sm.h")
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

add_custom_command(
        OUTPUT "${SMC_GEN_SRC}" "${SMC_GEN_HDR}"
        COMMAND java -jar "${SMC_JAR}" -c++ -noex -nostreams -d "${CMAKE_CURRENT_BINARY_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/Recognizer.sm"
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Recognizer.sm"
        COMMENT "Generating State Machine code в папке build..."
)

add_executable(lab1
        main.cpp
        regex.cpp
        regex.h
        recognizer.h
        smcrecognizer.cpp
        smcrecognizer.h
        lexrecognizer.cpp
        lexrecognizer.h
        statemap.h
        "${SMC_GEN_SRC}"   # Автомат из build
        "${SMC_GEN_HDR}"   # Заголовок из build
        ${FLEX_Scanner_OUTPUTS}
)

target_include_directories(lab1 PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_compile_definitions(lab1 PRIVATE
        -DSMC_USES_IOSTREAMS=0
        -DNDEBUG
)
