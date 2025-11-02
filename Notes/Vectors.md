Es un contenedor de 2, 3 o 4 componentes para cualquiera de los datos básicos. Pueden tomar las formas siguientes (`n` es el número de componentes):
- `vecn`: vector por defecto de `n` flotantes
- `bvecn`: vector de `n` booleanos
- `ivecn`: vector de `n` enteros
- `uvecn`: vector de `n` `unsigned integers`
- `dvecn`: vector de `n` `doubles`
Lo más común es `vecn`, pues el dato más común es `float`, que se usa para la mayor parte.

El acceso a los componentes de un vector es con `vec.x`, donde `x` es la primera componente del vector. Lo mismo aplica con `.x`, `.y`, `.z` y `.w`, para el primero, segundo, tercer o cuarto componentes respectivamente.

`GLSL` también permite usar `rgba` para colores, o `stpq` para coordenadas de texturas, accediendo a los mismos componentes.

Los vectores también permiten el `swizzling`, que permite sintaxis como esta:
```c
vec2 unVec;
vec4 otroVec = unVec.xyxx;
vec3 terVec = otroVec.zyw;
vec4 cuarVec = unVec.xxxx + otroVec.yxzy;
```
Se puede usar cualquier combinación de hasta 4 letras para crear un nuevo vector (del mismo tipo), siempre y cuando el vector original tenga esa cantidad de componentes. Por ejemplo, no puedes usar el `.z` de un `vec2`.
También se pueden pasar vectores como argumentos a llamadas de constructores de vectores:
```c
vec2 vect = vec2(0.5, 0.7);
vec4 result = vec4(vect, 0.0, 0.0);
vec4 otroResult = vec4(result.xyz, 1.0);
```
Los vectores son bastante flexibles, y se pueden usar para cualquier tipo de entradas y salidas.

Volvamos a [[Shaders]].