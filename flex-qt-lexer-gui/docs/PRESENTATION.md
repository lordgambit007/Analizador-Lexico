# Guion de presentación (Analizador Léxico + Autómata)

## 1. ¿Qué es el análisis léxico?
- Primera fase del compilador/intérprete.
- Convierte una **secuencia de caracteres** en una **secuencia de tokens**.
- Basado en **expresiones regulares** → **AFD (Autómata Finito Determinista)**.

## 2. ¿Por qué usar Flex?
- Genera de forma automática un escáner (lexer) a partir de reglas regex + acciones C/C++.
- Eficiente, maduro y estándar en cursos de compiladores.

## 3. Lenguaje objetivo (mini C)
- Palabras clave, identificadores, números, literales, operadores, delimitadores, comentarios.
- Ver `docs/SPEC.md` para detalle y `lexer.l` para las reglas.

## 4. Reglas principales (extractos de `lexer.l`)
- Identificadores: `[A-Za-z_][A-Za-z0-9_]*`
- Enteros: `[0-9]+`
- Flotantes: `({d}+"."{d}*|{d}*"."{d}+)([eE][+-]?{d}+)?`
- Comentario línea: `"//".*`
- Comentario bloque: `"/*"([^*]|\*+[^*/])*"*"+"/"`
- Cada regla **emite** un token con `EMIT(TIPO)` y almacena línea/columna.

## 5. Del regex al autómata
- Flex transforma cada regex en un **AFN** y luego en un **AFD** mínimo.
- La **prioridad** entre reglas es por **orden** y **longest match**.
- El AFD resultante es un **autómata** que consume caracteres y cambia de estado
  hasta reconocer el token más largo posible.

> **Diagrama sugerido** (para la clase)
> - Dibuja sub-automátas para: identificadores, enteros, flotantes (con punto y/o exponente), strings (con escape), comentarios (`//`, `/* ... */`).
> - Luego muéstralos como componentes que convergen en un selector de prioridad (longest match).

## 6. Demostración en vivo (GUI)
1) Pegar código de `samples/sample1.txt`.
2) Pulsar **Analizar**.
3) Mostrar tabla con tokens (tipo, lexema, línea, columna).
4) Exportar CSV.

## 7. Errores y `UNKNOWN`
- Cualquier símbolo no reconocido cae en la regla `.` → `UNKNOWN`.
- Útil para hablar de **recuperación de errores** (fase sintáctica).

## 8. Empaquetado para entrega
- Subir a GitHub: código + instrucciones de compilación.
- Adjuntar binario compilado para tu plataforma.
- Grabar video de 3–6 min siguiendo los pasos de la demo.
