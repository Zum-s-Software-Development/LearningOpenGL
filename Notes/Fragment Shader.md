Su principal propósito es calcular el color final de un pixel. También es usualmente la etapa donde se realizan todos los efectos avanzados de OpenGL.
Suelen contener información sobre la escena 3D que puede usar para calcular el color final del pixel (iluminación, sombras, color de la luz...).

El [[Fragment Shader]] siempre `outputeará` un color naranjoso.

En los gráficos por computadora, los colores se representan como un arreglo de 4 valores:
- Rojo, Verde, Azul, y Alpha.
Debemos poner la fuerza de cada componente en un valor entre 0.0 y 1.0.

#### Shader
```c
#version 330 core
out vec4 FragColor;

void main(){
	FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);
}
```

El [[Fragment Shader]] solo necesita una variable de salida, que es un vector de tamaño 4 que define el color de salida final que debemos calcular.
Declaramos variables de salida con `out`.

La compilación de un [[Fragment Shader]] es similar a la de un [[Vertex Shader]], pero esta vez usamos `GL_FRAGMENT_SHADER` como el tipo de `shader`:

```c
unsigned int fragmentShader;
fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
glCompileSHader(fragmentShader);
```

También deberíamos verificar errores de compilación.
Como el proceso es similar, puedes ver [[Compiling a shader]].

Ahora podemos volver a [[Hello Triangle]].