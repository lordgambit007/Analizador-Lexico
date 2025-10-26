# Analizador Léxico con **Flex** + **Qt** (GUI)

App gráfica (no consola) que tokeniza un mini lenguaje tipo C usando **Flex** y muestra los tokens en una tabla.

## Requisitos

### Opción A (Windows con MSYS2)
1. Instala [MSYS2](https://www.msys2.org/). Abre *MSYS2 MinGW x64*.
2. Instala toolchain, CMake, Flex y Qt:
   ```bash
   pacman -S --needed mingw-w64-x86_64-toolchain mingw-w64-x86_64-cmake mingw-w64-x86_64-flex mingw-w64-x86_64-qt6-base
   ```
3. Clona el repo / descomprime este proyecto.
4. Compila:
   ```bash
   cd flex-qt-lexer-gui
   cmake -S . -B build -G "MinGW Makefiles" \
         -DCMAKE_BUILD_TYPE=Release \
         -DCMAKE_PREFIX_PATH=/mingw64
   cmake --build build --config Release
   ```
5. Ejecutable resultante: `build/FlexQtLexerGUI.exe`

### Opción B (Ubuntu / Debian)
```bash
sudo apt update
sudo apt install -y build-essential cmake flex qtbase5-dev qtbase5-dev-tools
# (o Qt6: qt6-base-dev)
git clone <tu_repo> && cd flex-qt-lexer-gui
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/FlexQtLexerGUI
```

## ¿Qué hace la app?
- Caja de texto para pegar/escribir código.
- Botón **Analizar**: ejecuta el lexer (Flex) y lista tokens con *tipo, lexema, línea, columna*.
- **Cargar ejemplo**: coloca código de muestra.
- **Exportar CSV**: guarda los tokens en un archivo `.csv`.
- **Nada en consola**: es 100% GUI.

## Estructura
```
CMakeLists.txt
lexer.l
src/
  main.cpp
  MainWindow.h/.cpp
  LexerWrapper.h/.cpp
  Token.h
docs/
  SPEC.md         (Lenguaje para pruebas)
  TESTS.md        (Casos de prueba)
  PRESENTATION.md (Guion de presentación + autómata)
samples/
  sample1.txt
```

## Cómo integrar con tu *clase/presentación*
- Lee `docs/SPEC.md` para ver el lenguaje y reglas.
- Usa `docs/TESTS.md` para demostrar casos.
- Explica el **autómata** derivado de las expresiones regulares del `lexer.l` (ver `docs/PRESENTATION.md`).

## Exportables
- El ejecutable (ver pasos de compilación).
- Código fuente completo.
- Puedes subir ambos a GitHub.
- Graba un video mostrando:
  1) Compilación rápida
  2) Ejecución
  3) Análisis de un archivo de ejemplo
  4) Explicación del autómata
