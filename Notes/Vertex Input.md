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
