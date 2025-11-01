También conocido como `VAO`, el [[Vertex Array Object]] se puede `bindear` como un objeto de buffer de vértices, y cualquier llamada de atributos de vértice subsecuentes a partir de ese punto se guardaran en el `VAO`.

Nos da la ventaja de que cuando estamos configurando los punteros de los atributos de los vértices solo tenemos que hacer esas llamadas una vez, y cuando sea que queramos dibujar el objeto, solo `bindeamos` el `VAO` correspondiente.
Esto facilita el intercambio entre diferente información de vértices y configuraciones de atributos tan fácilmente como `bindear` un `VAO` distinto.

_OpenGL en su perfil Core requiere que usemos un `VAO` para que sepa qué hacer con las entradas de vértices. Si no lo hacemos correctamente, OpenGL seguramente no dibuje nada._

Un [[Vertex Array Object]] guarda lo siguiente:
- Llamadas a `glEnableVertexAttribArray` o `glDisableVertexAttribArray`.
- Configuraciones de atributos de vértices con `glVertexAttribPointer`.
- Objetos de buffer de vértices asociados con atributos de vértice con llamadas a `glVertexAttribPointer`.
![[VAO.png]]

Para generar un `VAO`, el proceso es similar al de un `VBO`:
```c
unsigned int VAO;
glGenVertexArray(1, &VAO);
```

Para usarlo solo tenemos que `bindearlo` con `glBindVertexArray()`. A partir de ese punto, debemos `bindear` los `VBO`'s y punteros de atributos correspondientes, y `unbindear` el `VAO` para usarlo luego.

Podemos regresar a [[Hello Triangle]].