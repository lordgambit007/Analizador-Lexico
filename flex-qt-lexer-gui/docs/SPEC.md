# Especificación del lenguaje de pruebas (mini C)

Conjunto de **tokens** reconocidos por el analizador (ver `lexer.l`).

## Palabras reservadas
```
if else while for return int float bool void
```

## Identificadores
- Regex: `[A-Za-z_][A-Za-z0-9_]*`

## Números
- **Enteros**: `[0-9]+`
- **Flotantes**: como `123.`, `.456`, `123.456`, con exponente opcional `e`/`E`
  - Regex aproximada: `({d}+"."{d}*|{d}*"."{d}+)([eE][+-]?{d}+)?`

## Literales
- **Cadenas**: `"..."` con escapes `\"`, `\\`, `\n`, etc.
- **Caracteres**: `'a'`, `'\n'`

## Operadores
```
+ - * / % = == != < > <= >= && || !
```

## Delimitadores y signos
```
( ) { } [ ] , ; .
```

## Comentarios
- Línea: `// ... hasta fin de línea`
- Bloque: `/* ... */` (no anidados)

## Espacios en blanco
- Se reportan como `WHITESPACE` para poder visualizar cómo avanza el escáner (útil en clase).
- Incluye espacio, tab, retorno de carro y nueva línea.
