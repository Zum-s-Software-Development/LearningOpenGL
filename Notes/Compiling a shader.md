Tomamos el código base de un [[Vertex Shader]] y lo guardamos en una constante al principio del código _por ahora_.

```cpp
const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";
```

Para que OpenGL use el shader, lo tiene que compilar dinámicamente en tiempo de ejecución del código fuente.
Tenemos que crear un objeto de `shader`, referenciado por un ID.
Guardamos el [[Vertex Shader]] como `unsigned int` y creamos el `shader` con `glCreateShader`.

```cpp
unsigned int vertexShader;
vertexShader = glCreateShader(GL_VERTEX_SHADER);
```

Ponemos el tipo de shader que queremos crear como parámetro. En este caso es un [[Vertex Shader]] (GL_VERTEX_SHADER).

Después, adjuntamos el código fuente del `shader` al objeto de `shader` y lo compilamos:
```cpp
glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
glCompileShader(vertexShader);
```

La función `glShaderSource` toma el objeto de `shader` a compilar como primer parámetro. El segundo parámetro indica cuántos strings estamos pasando como código fuente (1 en este caso). El tercer parámetro es el código fuente del [[Vertex Shader]], y podemos dejar el cuarto parámetro en `NULL`.

#### Verificación de compilación
Para verificar si la compilación fue exitosa, o si no, cuáles fueron los errores, hacemos lo siguiente:
```c
int success;
char infoLog[512];
glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
```
Si success es falso, podemos obtener el mensaje de error con:
```c
if(!success){
	glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
	std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
}
```
Si no hubo errores, el `shader` ya está compilado.

Con esto hecho, podemos volver a nuestra rama principal: [[Hello Triangle]].