OpenGL moderno requiere que hagamos al menos un [[Vertex Shader]] y un [[Fragment Shader]] si queremos hacer renderizado.

Lo primero es escribir el [[Vertex Shader]] en `GLSL` y luego compilar ese shader para usarlo en nuestra aplicación.

```c
#version 330 core
layout (location = 0) in vec3 aPos;

void main()
{
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}
```
<small>Shader muy básico en GLSL</small>

`GLSL` es muy parecido a C. Cada shader empieza con una declaración de su versión. También mencionamos explícitamente que estamos usando el `core profile`.

