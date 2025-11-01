Un `VBO` es nuestra primera ocurrencia de un objeto, y tiene un ID correspondiente al buffer, para poder generar (obtener) uno con un `buffer ID`:
```cpp
unsigned int VBO;
glGenBuffers(1, &VBO);
```

Hay muchos tipos de objetos de buffer. El tipo de buffer de un vértice es `GL_ARRAY_BUFFER`. OpenGL nos deja `bindear` varios buffers a la vez, mientras tengan un distinto tipo de buffer. Podemos bindear el recién creado buffer al `GL_ARRAY_BUFFER` con `
`glBindBuffer()`:

```cpp
glBindBuffer(GL_ARRAY_BUFFER, VBO);
```

A partir de ahora, cualquier llamada a buffer que hagamos con `GL_ARRAY_BUFFER` se usará para configurar el buffer actual, que es `VBO`.

Ahora podemos usar `glBufferData()` para copiar la información del vértice previamente definida a la memoria del buffer:
```cpp
glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
```

Esta función está enfocada a copiar la información definida por el usuario en el buffer actualmente `bindeado`.

Su primer parámetro `(GL_ARRAY_BUFFER)`, es el tipo de buffer en el que queremos copiar información (nuestro buffer de vértice). El segundo parámetro es el tamaño en bytes del tipo que pasamos al buffer `(sizeof(vertices))`. El tercer parámetro es la información que queremos mandar.
El cuarto parámetro es la manera en que queremos que la gráfica interprete la información dada, y tiene 3 formas:
- `GL_STREAM_DRAW`: la información se `settea` solo una vez y se usa varias veces por la GPU.
- `GL_STATIC_DRAW`: la información se `settea` solo una vez y se usa muchas veces.
- `GL_DYNAMIC_DRAW`: la información se cambia mucho y se usa muchas veces.

Como nuestro objetivo es un triángulo, que no cambia y se queda igual para cada `render call`, podemos usar `GL_STATIC_DRAW`.