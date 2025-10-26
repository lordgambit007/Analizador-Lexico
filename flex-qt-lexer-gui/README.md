Analizador Léxico (Flex + Qt)
Aplicación GUI que tokeniza un subconjunto de un lenguaje tipo C/Java utilizando Flex e interfaz con Qt. Permite pegar código, analizar y exportar los tokens a CSV.
 
Características
- GUI (Qt Widgets).
- Lexer implementado con Flex.
- Tabla con Tipo, Lexema, Línea, Columna.
- Exportar CSV.
- Reglas para: identificadores, palabras clave, enteros, flotantes (con exponente), cadenas, char, operadores, delimitadores y comentarios (`//`, `/* ... */`).

Lenguaje soportado
Palabras clave
`int, float, bool, void, if, else, while, for, return`

Identificadores
Números
- Enteros: `123`
- Flotantes: `3.14`, `.5` (no), `5. `, con exponente: `1.0e-3`, `2E+5`

Literales
- String: `"texto con \"escape\" y \n"`  
- Char: `'a'`, `'\n'`

Operadores
`+ - * / % = == != < <= > >= && || !`

Delimitadores
`( ) { } [ ] , ; .`

Comentarios
- Línea: `// ...`
- Bloque: `/* ... */` (anidados **no** soportados)

Espacios en blanco
Se reportan como `T_WHITESPACE` (puedes ocultarlos en la GUI si lo deseas).
