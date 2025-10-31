Un objeto de [[Shader Program]] es la versión final de múltiples `shaders` combinados. Para usar los `shaders` recientemente usados, debemos conectarlos a un [[Shader Program]] para luego activarlo cuando se rendericen objetos. Los `shaders` activados del [[Shader Program]] se usarán cuando hagamos `render calls`.

Para conectar `shaders`, conectamos los outputs de cada `shader` a los `inputs` del siguiente `shader`.
Aquí es donde se pueden obtener errores de conexión si los `outputs` e `inputs` no cuadran.

Crear un objeto programa es fácil:
```c
unsigned int shaderProgram;
shaderProgram = glCreateProgram();
```

`glCreateProgram()` crea un programa y retorna el ID del objeto programa creado.
Ahora debemos adjuntar los `shaders` anteriormente compilados al programa, y conectarlos con `glLinkProgram()`:
```c
glAttachShader(shaderProgram, vertexShader);
glAttachShader(shaderProgram, fragmentShader);
glLinkProgram(shaderProgram);
```

Justo como en la compilación de un `shader`, podemos verificar si la conexión de shaders falló y obtener los `logs` correspondientes:

```c
glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
if(!success) {
    glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
    ...
}
```


El resultado de todo esto es un programa que podemos activar usando `glUseProgram()`:
```c
glUseProgram(shaderProgram);
```

Cada `shader` y `rendering call` después de `glUseProgram()` usará ahora este objeto programa (y por lo tanto los shaders).

Es importante borrar los objetos `shaders` una vez que los hayamos conectado en el programa, pues ya no los necesitamos:
```c
glDeleteShader(vertexShader);
glDeleteShader(fragmentShader);
```

Hecho el [[Shader Program]], podemos regresar a [[Hello Triangle]].