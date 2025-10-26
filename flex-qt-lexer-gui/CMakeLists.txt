cmake_minimum_required(VERSION 3.16)
project(FlexQtLexerGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt: AUTOMOC para clases con Q_OBJECT
set(CMAKE_AUTOMOC ON)

# -----------------------------
# Qt (prefer 6, fallback 5)
# -----------------------------
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# -----------------------------
# Flex
# -----------------------------
find_package(FLEX REQUIRED)

# Generar scanner (C++). Artefactos en el dir de build.
set(LEXER_OUT ${CMAKE_CURRENT_BINARY_DIR}/lexer.yy.cpp)
FLEX_TARGET(MyScanner
    ${CMAKE_CURRENT_SOURCE_DIR}/lexer.l
    ${LEXER_OUT}
    DEFINES_FILE ${CMAKE_CURRENT_BINARY_DIR}/lexer.yy.hpp
)

# -----------------------------
# Sources (incluimos ${LEXER_OUT})
# -----------------------------
set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/LexerWrapper.cpp
    ${LEXER_OUT}           # <--- importante
)

set(HEADERS
    src/MainWindow.h
    src/LexerWrapper.h
    src/Token.h
)

add_executable(FlexQtLexerGUI ${SOURCES} ${HEADERS})

# -----------------------------
# Includes
# -----------------------------
target_include_directories(FlexQtLexerGUI PRIVATE
    ${CMAKE_CURRENT_BINARY_DIR}        # para lexer.yy.hpp y FlexLexer.h copiado
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Copiamos FlexLexer.h al build para garantizar que esté en el include path
set(_FLEX_MSYS_PATH "/usr/include/FlexLexer.h")
set(_FLEX_WIN_PATH  "C:/msys64/usr/include/FlexLexer.h")
if (EXISTS "${_FLEX_MSYS_PATH}")
    message(STATUS "Using FlexLexer.h from ${_FLEX_MSYS_PATH}")
    configure_file("${_FLEX_MSYS_PATH}" "${CMAKE_CURRENT_BINARY_DIR}/FlexLexer.h" COPYONLY)
elseif(EXISTS "${_FLEX_WIN_PATH}")
    message(STATUS "Using FlexLexer.h from ${_FLEX_WIN_PATH}")
    configure_file("${_FLEX_WIN_PATH}" "${CMAKE_CURRENT_BINARY_DIR}/FlexLexer.h" COPYONLY)
else()
    message(WARNING "FlexLexer.h not found in /usr/include or C:/msys64/usr/include.")
endif()

# (Respaldo) añadir rutas del sistema
include_directories("C:/msys64/usr/include" "/usr/include")

# -----------------------------
# Link Qt
# -----------------------------
target_link_libraries(FlexQtLexerGUI PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# App GUI (sin consola)
if (WIN32)
  set_target_properties(FlexQtLexerGUI PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

install(TARGETS FlexQtLexerGUI RUNTIME DESTINATION bin)
