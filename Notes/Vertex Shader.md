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

`GLSL` es muy parecido a C.
- Cada shader empieza con una declaración de su versión. 
- También mencionamos explícitamente que estamos usando el `core profile`.
- Luego declaramos todos los atributos de entrada de vértice en el shader con la palabra `in`. _En este ejemplo, solo pusimos la posición, así que solo necesitamos un atributo._
	- El tipo de dato `vector` que tiene GLSL contiene de 1 a 4 flotantes a los que se puede acceder con el operador `"."`.
	- Como cada vértice tiene una coordenada 3D, usamos una variable de entrada `vec3` con el nombre `aPos`.
	- También ponemos la posición de la variable de entrada con `layout (location = 0)`. (YET TO BE FINISHED).
- Para poner como output el [[Vertex Shader]] debemos asignar la información de posición a la variable predefinida `gl_Position`, que es un `vec4`.
	- Al final del main, lo que sea que tenga `gl_Position` será el output del [[Vertex Shader]].
	- En el vec4, no usamos la posición `w` como posición en el espacio, sino para `división de perspectiva`.

En aplicaciones normales, los datos de entrada no siempre son coordenadas normalizadas, por lo que tenemos que transformarlas a coordenadas que estén en la región visible de OpenGL.

Hecho el [[Vertex Shader]], podemos regresar a [[Hello Triangle]].