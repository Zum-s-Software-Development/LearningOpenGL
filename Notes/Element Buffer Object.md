Para dibujar un rectángulo (con 2 triángulos), usamos los siguientes vertices:
```c
float vertices[] = {
	//first triangle
	0.5f, 0.5f, 0.0f,
	0.5f, -0.5f, 0.0f,
	-0.5f, 0.5f, 0.0f,
	
	//second triangle
	0.5f, -0.5f, 0.0f,
	-0.5f, -0.5f, 0.0f,
	-0.5f, 0.5f, 0.0f
};
```

Es posible ver que hay solapamiento entre los vertices, lo que no es óptimo, pues necesitamos 6 vértices en vez de solo 4. Esto solo empeora cuando tenemos modelos más grandes con miles de triángulos que se solapan.
Una mejor solución es guardar solo los vértices únicos y especificar el orden en el que queremos dibujarlos.

Un [[Element Buffer Object]] es un buffer como un [[Vertex Buffer Object]], pero que guarda índices que OpenGL usa para decidir qué vértices dibujar.
A esto se conoce como `indexed drawing`, y es exactamente lo que necesitamos.

Para empezar, tenemos que especificar la cantidad de vértices únicos y los índices para dibujarlos como rectángulo:
```c
float vertices[] = {
     0.5f,  0.5f, 0.0f,  // top right
     0.5f, -0.5f, 0.0f,  // bottom right
    -0.5f, -0.5f, 0.0f,  // bottom left
    -0.5f,  0.5f, 0.0f   // top left 
};
unsigned int indices[] = {  // note that we start from 0!
    0, 1, 3,   // first triangle
    1, 2, 3    // second triangle
};  
```
<small>Usando índices, solo necesitamos 4 vértices en vez de 6.</small>

Ahora tenemos que crear el objeto de buffer:
```c
unsigned int EBO;
glGenBuffers(1, &EBO);
```
El proceso es similar al de un `VBO`, pues `bindeamos` el `EBO` y copiamos los índices con `glBufferData()`.
También queremos poner esas llamadas enmedio de las llamadas de `bind` y `unbind`, pero con `GL_ELEMENT_ARRAY_BUFFER`.
```c
glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
```

Ahora que estamos usando el `EBO` como `target`, la cosa que queda por hacer es reemplazar el `glDrawArrays()` con `glDrawElements()`:
```c
glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT);
```
El primer parámetro es el modo de dibujo. El segundo es el número de elementos a dibujar; como tenemos 6 índices, especificamos 6 vértices. El tercer parámetro es el tipo de índices, que son `unsigned int`s. El último parámetro nos deja poner un `offset` en el `EBO`, pero lo dejamos en 0.

Tenemos que bindear el `EBO` correspondiente cada vez que queramos renderizar un objeto con índices, pero queremos evitarlo. Sucede que un `VAO` guarda las `bindings` de `EBO`s. Por lo tanto, el último `EBO` `bindeado` cuando se `bindea` un `VAO`, se guardará como el `EBO` del `VAO`. Esto nos ahorra operaciones, pues `bindear` un `VAO` automáticamente `bindea` también el `EBO`.
![[EBO.png]]

Es importante no `unbindear` el `EBO` antes de `unbindear` el `VAO`, pues se quedaría sin un `EBO` configurado.

Podemos volver a [[Hello Triangle]] para la inicialización.