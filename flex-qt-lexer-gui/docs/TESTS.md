# Casos de prueba sugeridos

## 1) Palabras clave vs identificadores
```
int iffy = 3;
if (iffy > 2) return;
```

**Esperado**: `KW_INT`, `IDENTIFIER(iffy)`, `ASSIGN`, `INT(3)`, `SEMI`, `KW_IF`, `LPAREN`, `IDENTIFIER(iffy)`, ...

## 2) Números
```
x = 42;
y = 3.14;
z = .5;
w = 10.;
e = 1.2e-3;
```

## 3) Cadenas y caracteres
```
msg = "Hola \"mundo\"\n";
c = 'x';
nl = '\n';
```

## 4) Comentarios
```
// esto es un comentario
/* comentario
   de bloque */
x = 1; /* inline */
```

## 5) Operadores relacionales y lógicos
```
if (a >= 10 && a != 20) { a = a + 1; }
```

## 6) Desconocidos / errores
```
@ # $
```
Deberían salir como `UNKNOWN`.
