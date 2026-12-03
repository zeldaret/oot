# WebAssembly port — plan técnico

Este documento inicia el trabajo de adaptación del motor de Ocarina of Time para navegadores. No declara que el juego ya compile para WebAssembly: el repositorio todavía produce objetivos de Nintendo 64, GameCube e iQue, no un ejecutable web.

## Objetivo

Crear un objetivo separado para navegador, conservando la lógica del juego siempre que sea viable y sustituyendo las dependencias de hardware por servicios web. El código y los recursos originales existentes no se deben sobrescribir.

## Auditoría inicial

- El Makefile selecciona plataformas N64, GC e iQue; no existe un objetivo Emscripten/WebAssembly.
- El arranque de `src/code/main.c` crea los gestores de interrupciones, tareas, audio y mandos usando interfaces de libultra.
- El renderizado de `src/code/graph.c` y `src/code/sched.c` depende del modelo de tareas RSP/RDP y del intercambio de framebuffers de Nintendo 64.
- `include/ultra64.h` expone una superficie amplia de funciones y tipos del sistema operativo de Nintendo 64.
- La compilación necesita una versión base compatible del juego para extraer los recursos. Los recursos del juego no se deben incluir ni redistribuir en este repositorio.
- En `assets/text` hay datos de mensajes japoneses, ingleses, alemanes y franceses; no se encontró un conjunto español.

## Arquitectura propuesta

El port debe vivir en un directorio independiente y no alterar los objetivos existentes:

- `web/`: página, interfaz, canvas, controles, pantalla de carga y almacenamiento local.
- `web/platform/`: implementación de la capa de plataforma para reloj, entrada, audio, archivos y sincronización.
- `web/renderer/`: backend gráfico web. No se debe asumir que las listas de comandos RDP pueden enviarse directamente a WebGL; hay que traducirlas o implementar un backend compatible.
- `web/audio/`: salida de audio mediante Web Audio, conectada a la mezcla del motor.
- `web/input/`: teclado y mandos mediante Keyboard Events y Gamepad API.
- `web/storage/`: guardado local mediante IndexedDB.
- `web/i18n/es/`: catálogo español independiente, sin reemplazar los textos de otras regiones.

## Fases y criterios de aceptación

### Fase 0 — inventario y separación (actual)

- Mantener intacto el Makefile y los objetivos originales.
- Documentar las dependencias de hardware y los puntos de entrada.
- Identificar interfaces pequeñas que puedan aislarse sin introducir regresiones.

### Fase 1 — capa de plataforma

- Definir interfaces para reloj, entrada, audio, almacenamiento y presentación.
- Implementar primero funciones aislables; no simular el juego ni mostrar una pantalla que diga que está ejecutándose.
- Mantener compilables los objetivos originales.

### Fase 2 — gráficos y tareas

- Diseñar una ruta de renderizado compatible con el formato de comandos que realmente utiliza el motor.
- Resolver la sincronización de tareas sin depender de los hilos/interrupciones de libultra.
- Validar una escena real antes de avanzar al resto del juego.

### Fase 3 — audio, controles y guardado

- Conectar el mezclador real del motor a Web Audio.
- Mapear teclado y Gamepad API a los botones del mando.
- Guardar datos compatibles con el formato de partida del juego en IndexedDB.

### Fase 4 — traducción y publicación

- Auditar todos los textos visibles del juego, incluidos diálogos, menús, objetos, subtítulos y mensajes del sistema.
- Crear datos españoles nuevos y probar codificación, glifos, anchura de cajas y saltos de línea.
- Publicar mediante un flujo web cuando la compilación y la carga de recursos estén verificadas.

## Restricciones

- No se incluyen ROM, BIOS, archivos extraídos ni recursos protegidos del juego.
- El usuario debe aportar legalmente los recursos que el proceso de compilación requiera; no se deben descargar ni alojar ROMs.
- Una página HTML por sí sola no convierte el ejecutable de Nintendo 64 en WebAssembly.
- No se debe marcar una fase como completada sin una compilación y una prueba reproducible.

## Próximo trabajo técnico

La siguiente tarea es mapear las llamadas de libultra utilizadas por el arranque, el planificador, la capa gráfica y el audio; después se puede definir una primera interfaz de plataforma mínima. La prioridad es conseguir una compilación verificable de un pequeño componente aislado para WebAssembly antes de intentar compilar todo el motor.
