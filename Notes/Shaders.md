Los shaders son los programas que corren para cada sección específica del `graphics pipeline`.
Son programas que transforman `inputs` en `outputs`.
Son programas asolados que no se pueden comunicar entre ellos. La única comunicación que tienen es con sus `inputs` y `outputs`.

Los `shaders` para OpenGL se escriben en [[GLSL]].

Los `shaders` empiezan con una declaración de su versión, seguido de una lista de variables de `inputs` y `outputs`, `uniforms`, y la función `main()`, que contiene los `outputs`.

Tienen este formato:
```c
#version version_number
in type in_variable_name;

out type out_variable_name;

uniform type uniform_name;

void main(){
	//Input processing and weird graphics stuff
	...
	//output procesado siendo guardado en la variable de output declarada arriba
	out_variable_name = stuff_we_processed;
}
```

En el [[Vertex Shader]] en específico, los `input variables` son conocidos como `vertex attributes`.
Hay un máximo número de `vertex attributes` que podemos declarar, limitados por el hardware.
OpenGL garantiza que siempre hay al menos 16 `vertex attributes` de 4 componentes, pero hay hardware que puede permitir más, que se puede obtener llamando a `GL_MAX_VERTEX_ATTRIBS`:
```c
int nrAttributes;
glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
std::cout << "Maximum number of vertex attributes supported: " << nrAttributed << std::endl;
```
Esto suele retornar `16`.

### Tipos
`GLSL` tiene tipos de datos como cualquier otro lenguaje. Tiene a los básicos similares a `C`:
- `int`
- `float`
- `double`
- `uint`
- `bool`
También tiene 2 contenedores (estructuras de datos):
- [[Vectors]]
- Matrices

