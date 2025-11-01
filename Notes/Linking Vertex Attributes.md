El [[Vertex Shader]] nos permite especificar cualquier entrada que queramos en la forma de atributos de vértice, y eso nos da flexibilidad.
Tenemos que especificar cómo OpenGL debe interpretar la información de los vértices antes de renderizar.

El formato de la información del buffer de los vértices es este:
![[Vertex Buffer Data Format.png]]
- La información de posición es de valores flotantes de 32 bits de punto.
- Cada posición está compuesta por 3 de esos valores
- No hay espacio entre sets de 3 valores, pues están adyacentes en el array.
- El primer valor en los datos está al principio del buffer

Con esto, podemos decirle a OpenGL cómo debe interpretar la información de los vértices, usando `glVertexAttribPointer`:
```c
glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
glEnableVertexAttribArray(0);
```

La función `glVertexAttribPointer()` tiene algunos parámetros:
- El primer parámetro específica el atributo de vértice a configurar. Como pusimos la locación del atributo `position` en 0 con `layout (location = 0)`, usamos 0 en la función.
- El segundo parámetro es el tamaño del atributo de vértice. Como es un `vec3`, es de tamaño 3.
- El tercer parámetro es el tipo de dato, que es un flotante `GL_FLOAT`. (un `vec` en `GLSL` consiste en `floating point values`)
- El cuarto parámetro especifica si queremos normalizar la información. Si estuviéramos ingresando tipos de dato enteros `(int, byte)`, lo dejaríamos como `GL_TRUE`, y se normalizaría a 0 _(o -1 para datos con signo)_ y 1 al convertirse a `float`. Esto no nos importa, entonces lo dejamos como `GL_FALSE`.
- El quinto parámetro es el `stride`, que nos dice el espacio entre atributos de vértice consecutivos. Como el siguiente lote de información de posición está localizado en exactamente 3 lugares hacia la derecha en tamaño de un `float`, especificamos ese como el valor del `stride`.
- El último parámetro es de tipo (void*). Este es el offset de dónde empieza la información de posición en el buffer. Como la información está al comienzo del array, es solo 0.

Cada vértice toma su información de la memoria manejada por el `VBO` que este `bindeado` a `GL_ARRAY_BUFFER` cuando se llama a `glVertexAttribPointer()`.

Sabiendo como OpenGL debe interpretar la información de los vértices, debemos también habilitar los atributos de los vértices con `glEnableVertexAttribArray`, dándole la localización de los atributos de vértice como parámetro; por defecto están desactivados.
```c
glEnableVertexAttribArray(0);
```

Ahora podemos regresar a [[Hello Triangle]].