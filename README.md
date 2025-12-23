# Sistema Solar 3D (OpenGL)

Este repositorio contiene una simulación con 7 planetas y el Sol usando modelos geométricos y jerárquicos, materiales/iluminación, texturas, animación orbital/rotacional e interacción (cambio de materiales y movimiento del cohete).

---

## Características principales

- **Modelos geométricos**
  - Generación de una **esfera 3D** a partir de coordenadas esféricas (latitud/longitud) convertidas a cartesianas.
  - Construcción de la malla mediante **triángulos** (índices de caras) y **coordenadas de textura** por vértice.

- **Mallas triangulares**
  - Visualización de **normales de cara** para depuración (dibujo de vectores normales desde el centro de cada triángulo).
  - Desactivación temporal de la iluminación durante el dibujo de normales para que no se vean afectadas por la luz.

- **Modelo jerárquico**
  - Sistema compuesto por **el Sol y 7 planetas**.
  - Cada planeta dispone de:
    - **Órbita** representada como un círculo en el plano XZ.
    - **Movimiento orbital** con velocidad configurable.
    - **Rotación sobre su propio eje** (independiente del movimiento orbital).

- **Animación**
  - Actualización periódica de la escena (aprox. cada **60 ms**) para:
    - Incrementar el ángulo orbital (posición sobre la órbita).
    - Incrementar el ángulo de rotación (giro sobre su eje).
  - Redibujado automático tras cada actualización.

- **Materiales, iluminación y texturas**
  - Clase `Material` con componentes **ambiente, difusa, especular** y **brillo**.
  - Configuración de iluminación con una luz blanca (p. ej. `GL_LIGHT0`) con componentes ambiente/difusa/especular y posición definida.
  - Aplicación de **texturas** a planetas y Sol usando coordenadas UV calculadas en la esfera.

- **Interacción**
  - Cambios de material completos (no solo ambiente/difusa).
  - Movimiento vertical del cohete mediante clic de ratón (actualización acumulativa de altura).

---



## Autor
**Manuel Martínez Herrera**  
Universidad de Granada

