# Port web — primera versión

## Estado

La rama `web-port/architecture` contiene la primera integración de un motor de Ocarina of Time compilable a WebAssembly. La compilación se realiza en GitHub Actions y publica una página compatible con navegadores modernos.

**Motor web:** [zalo/shipwright-64](https://github.com/zalo/shipwright-64), fijado como submódulo para mantener reproducible la versión del motor. Usa Ship of Harkinian con Emscripten y WebGL.

Esta primera versión aprovecha la capa web que ya implementa el motor (renderizado, controles, audio, sistema de archivos y guardado). No modifica ni reemplaza el Makefile original de la decompilación.

## Cómo jugar

1. Abre la página de GitHub Pages de este repositorio cuando termine el flujo **WebAssembly Port**.
2. Selecciona una copia propia del juego en formato `.z64`, `.n64` o `.v64`. También puedes cargar los archivos de recursos `.o2r` si ya los tienes.
3. La extracción de recursos se ejecuta en el navegador. No se sube la ROM a este repositorio.
4. Espera a que el motor termine de cargar y pulsa Start.

## Controles

| Acción | Tecla |
|---|---|
| Stick analógico | W A S D |
| A | X |
| B | C |
| Z | Z |
| Start | Espacio |
| Botones C | Flechas |
| Cruceta | T F G H |
| Menú del motor | Esc |
| Pantalla completa | F11 |

También se admiten mandos compatibles mediante Gamepad API. El guardado permanece en el almacenamiento del navegador.

## Qué incluye esta versión

- Compilación Emscripten/WebAssembly automatizada.
- Renderizado del motor mediante WebGL.
- Carga en navegador de una ROM propia o de archivos OTR.
- Extracción de recursos en el cliente.
- Interfaz de carga traducida al español.
- Controles de teclado y mando; guardado local.

## Limitaciones conocidas

- Esta integración usa Ship of Harkinian como capa de ejecución web; no es todavía una compilación directa del Makefile MIPS de este repositorio.
- Los diálogos y mensajes del juego dependen del idioma de la ROM que se cargue. La traducción completa de los textos de juego al español queda pendiente de incorporar al contenido del juego y comprobarla en el motor.
- El motor y sus dependencias se mantienen como submódulo; consulta sus avisos y condiciones en el repositorio de origen antes de distribuir modificaciones.

## Compilar manualmente

La compilación necesita un entorno con Emscripten SDK 3.1.64+, CMake y Ninja:

```bash
git submodule update --init --recursive
python3 web/patch_shell_es.py web/engine/soh/soh/web/shell.html
cd web/engine
bash build_web.sh Release
```

El resultado se genera en `web/engine/build-web/soh/`.

## Próxima etapa

Incorporar el catálogo español al contenido del juego, comprobar glifos y saltos de línea en diálogos reales y comparar el comportamiento con la versión de la decompilación que dio origen a este repositorio.
