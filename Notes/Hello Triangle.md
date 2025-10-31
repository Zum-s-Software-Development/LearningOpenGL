### Vertex Input
Antes de empezar a dibujar, tenemos que crear `vertex data` de `input`. Todas las coordenadas que especifiquemos deben estar en 3D (x,y,z).

Como queremos hacer un triángulo, debemos especificar 3 vértices.
Los definimos en `normalized device coordinates`, que es la región visible de OpenGL, en un array de flotantes:

```cpp
float vertices[] = {
	-0.5f, -0.5f, 0.0f,
	0.5f, 0.5f, 0.0f,
	0.0f, 0.5f, 0.0f
};
```

<small>Si hay coordenadas fuera de rango (x, y, z en [-1.0, 1.0]), serán clippeadas.</small>

Con la información de los vértices definida, queremos enviarlo al [[Vertex Shader]]:
Para esto creamos memoria en la GPU, donde guardamos la información de los vértices, configuramos como OpenGL debe interpretar la memoria y especificar cómo mandamos la información a la gráfica.

Manejamos esta memoria con los `VBO (Vertex Buffer Objects)`, que guardan una gran cantidad de vértices en la memoria de la GPU.
Nos da la ventaja de mandar lotes de vértices en vez de mandar uno por uno.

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

_Hasta el momento, hemos guardado la información de los vértices en la memoria de la gráfica manejada por el buffer de vértice llamado VBO. Ahora, queremos crear un [[Vertex Shader]] y un `fragment shader` que procese esa información._

Una vez hecho el shader, podemos pasar a compilarlo: [[Compiling a shader]].

Ya compilado, vamos al [[Fragment Shader]], que es el segundo y último `shader` que crearemos para renderizar un triángulo.

Hecho el Fragment Shader, solo nos queda conectar ambos `shaders` en un [[Shader Program]] que usamos para renderizar.

Ya con el programa [[Shader Program]], hemos enviado la información de los vértices de entrada a la GPU, y le hemos dicho cómo debe procesar la información de [[Vertex Shader]] y [[Fragment Shader]], pero todavía no sabe cómo interpretar la información de los vértices en la memoria, y cómo debe conectar la información de los vértices a los atributos del [[Vertex Shader]].

Para esto, ver: [[Linking Vertex Attributes]].