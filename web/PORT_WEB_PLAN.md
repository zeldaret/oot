# WebAssembly port — estado técnico

## Decisión de implementación

La rama web usa una capa de ejecución ya adaptada a navegador: **Ship of Harkinian Web / Emscripten**, enlazada como submódulo en `web/engine`. El motor web implementa el renderizado WebGL, audio, controles, almacenamiento y un extractor que funciona dentro del navegador.

La decompilación original de este repositorio se conserva intacta. Su Makefile sigue siendo el camino para producir los objetivos N64/GameCube/iQue. Esta rama no afirma que ese Makefile MIPS pueda compilarse directamente con Emscripten.

## Primera integración

- `web/engine`: submódulo fijado a una revisión concreta del motor web.
- `.github/workflows/web-port.yml`: compila con Emscripten en GitHub Actions y publica el sitio en GitHub Pages.
- `web/patch_shell_es.py`: traduce la interfaz de carga al español durante la compilación sin editar el submódulo.
- `web/README.md`: instrucciones de carga, controles y limitaciones de la primera versión.

El usuario carga una copia propia del juego (`.z64`, `.n64`, `.v64`) o archivos OTR. La extracción se ejecuta localmente en el navegador; los recursos no se agregan al repositorio.

## Auditoría confirmada del código original

- El Makefile del repositorio solo selecciona N64, GC e iQue; no tiene un destino WebAssembly.
- `src/code/main.c` inicia gestores de interrupciones, planificación, audio y controles mediante interfaces libultra.
- `src/code/graph.c` y `src/code/sched.c` programan tareas RSP/RDP y framebuffers.
- `src/code/padmgr.c` usa comunicación Joybus para mandos N64.
- El repositorio contiene datos de mensajes ingleses, japoneses, alemanes y franceses; no se encontró un catálogo español completo.

## Qué funciona en esta primera etapa

- Compilación automatizada del motor web a WASM.
- Página de carga con textos de interfaz en español.
- Carga de ROM/OTR desde el navegador.
- Controles de teclado y Gamepad API implementados por el motor.
- Almacenamiento local de partidas.

La verificación de compilación se realiza con GitHub Actions. No se da por completada la traducción de los diálogos hasta incorporar un catálogo español y comprobarlo dentro del juego.

## Siguientes fases

1. Conseguir un build de Actions correcto y probar la carga de una ROM propia.
2. Añadir el catálogo español de mensajes del juego y los glifos necesarios, sin reemplazar los demás idiomas.
3. Ajustar controles, audio y guardados y comparar escenas concretas con la decompilación de origen.
4. Documentar fallos de la primera versión con logs reproducibles.

## Restricciones

No se incluyen ROMs, archivos extraídos ni recursos protegidos del juego. La compilación original permanece separada del destino web.
