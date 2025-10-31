
En OpenGL todo es 3D, aunque nuestra pantalla sea 2D. Por esto, la mayor parte del uso de OpenGL es convertir coordenadas 3D a 2D.

Las gráficas actuales usan todos sus cores para procesar rápidamente la enorme cantidad de información en el pipeline de la gráfica. \[pipeline = Divide las instrucciones en una serie de pasos y los ejecuta en paralelo en diferentes unidades del procesador, manteniendo ocupadas todas las partes del procesador].

Los processing cores corren programas pequeños en la GPU para cada paso de la pipeline. Estos pequeños programas son llamados shaders.

Muchos de estos shaders son configurables por el desarrollador, lo que nos permite reemplazar los shaders existentes para obtener más control sobre partes específicas del pipeline.

Los shaders se escriben en *GLSL*, (OpenGL Shading Language).

=== `Vertex Data` ===

Como input del graphics pipeline, pasamos una lista de coordenadas 3D que formen un triángulo, en un array llamado `Vertex Data`. Este array es una colección de datos por coordenada 3D.
Los datos de cada vértice están representados usando `vertex attributes` que pueden contener la información que queramos. (Para este, asumimos que solo tienen la posición 3D y un color).

Para que OpenGL sepa qué hacer con la colección de coordenadas y colores, necesita que *hinteemos* el tipo de dato de renderizado que queremos formar con esos datos:
`GL_POINTS, GL_TRIANGLES, GL_LINE_STRIP...`

La primera parte del pipeline es el [[Vertex Shader]] que toma como `input` de un solo vértice. Su propósito principal es transformar las coordenadas 3D en diferentes coordenadas 3D, y el [[Vertex Shader]] nos permite hacer procesamiento básico en los atributos del vértice.

El output del [[Vertex Shader]] es pasado opcionalmente al [[Geometry Shader]].

La etapa del `primitive assembly` recibe como `input` todos los vértices (o el vértice si se usa `GL_POINTS`) en la forma primitiva dada.

El `output` de la etapa de `primitive assembly` se pasa a la `etapa de rasterización`, donde mapea los primitivos resultantes a los pixeles correspondientes en la pantalla final, resultando en fragmentos para el [[Fragment Shader]].
Antes de que los `fragment shaders` actúen, se realiza el `clipping`, que descarta todos los fragmentos que están fuera de la vista, mejorando el rendimiento.

*Un fragmento en OpenGL es toda la información requerida para que se puede renderizar un solo pixel.*

Después de que se hayan determinado todos los colores correspondientes, el objeto final pasa por el `alpha test` y el `blending stage`. Esta etapa verifica la profundidad del fragmento, y lo usa para verificar si el fragmento resultante está delante o detrás de otros objetos. También verifica los valores `alpha` y `blend`ea los objetos acorde.


Para la mayoría, solo debemos trabajar con el `Vertex` y `Fragment Shader`. El [[Geometry Shader]] es opcional, y se suele dejar por defecto.

En el [[OpenGL]] moderno debemos definir al menos un vértice y un `fragment shader` por nuestra cuenta, pues no hay por defecto en la GPU.

Siguiente lección: [[Hello Triangle]]