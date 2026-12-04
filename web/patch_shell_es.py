#!/usr/bin/env python3
"""Translate the WebAssembly loader shell without changing the game engine."""

from __future__ import annotations

import sys
from pathlib import Path


REPLACEMENTS = (
    ("<html lang=\"en\">", "<html lang=\"es\">"),
    ("<title>Ship of Harkinian - Web</title>", "<title>Ocarina of Time - Port web</title>"),
    ("WebAssembly Port", "Versión web (WebAssembly)"),
    ("Click or drag to load game files", "Haz clic o arrastra aquí para cargar los archivos del juego"),
    ("Requires soh.o2r and either oot.o2r or a .z64 ROM",
     "Necesita soh.o2r y oot.o2r, o una ROM propia (.z64, .n64 o .v64)"),
    ("Optional: Mario Mode", "Opcional: modo Mario"),
    ("Load <strong>Super Mario 64 (US) .z64</strong> separately to play as Mario",
     "Carga por separado tu archivo de Super Mario 64 para jugar como Mario"),
    ("Load OoT ROM first, then load SM64 ROM here after the game starts",
     "Primero carga Ocarina of Time y, cuando inicie, carga aquí el archivo de Mario"),
    (">Not loaded<", ">No cargado<"),
    ("Initializing...", "Inicializando..."),
    ("✓ Mario loaded! Enable \"Mario Mode\" in enhancements.",
     "✓ Mario cargado. Activa el modo Mario en las mejoras."),
    ("Error loading ROM (code ", "Error al cargar la ROM (código "),
    (" — must be SM64 US z64", " — debe ser una ROM estadounidense válida de SM64"),
    ("Reading ", "Leyendo "),
    ("Invalid ROM — must be SM64 US .z64 (big-endian)",
     "ROM no válida: se requiere una ROM .z64 compatible"),
    (") — loading...", ") — cargando..."),
    ("Failed to read ", "No se pudo leer "),
    ("Game files loaded. Starting...", "Archivos del juego cargados. Iniciando..."),
    ("Writing ROM to virtual filesystem...", "Copiando la ROM al sistema de archivos virtual..."),
    ("Extracting ROM assets (~25 seconds)...", "Extrayendo recursos de la ROM (puede tardar unos segundos)..."),
    ("Caching extracted archive...", "Guardando en caché el archivo extraído..."),
    ("Extraction complete.", "Extracción completada."),
    ("Reading game files...", "Leyendo archivos del juego..."),
    ("Reading ROM file...", "Leyendo el archivo de ROM..."),
    ("ROM detected from main picker — loading as SM64...", "ROM detectada en el selector principal; cargando como SM64..."),
    ("Caching ", "Guardando en caché "),
    ("Downloading ROM from URL...", "Descargando ROM desde la dirección indicada..."),
    ("Downloading ROM... ", "Descargando ROM... "),
    ("ROM downloaded. Preparing extraction...", "ROM descargada. Preparando la extracción..."),
    ("All files loaded.", "Todos los archivos están cargados."),
    ("All archives downloaded.", "Todos los archivos se descargaron."),
    ("Found cached game files. Loading...", "Se encontraron archivos del juego en caché. Cargando..."),
    ("All dependencies loaded.", "Todas las dependencias están cargadas."),
    ("Loading... (", "Cargando... ("),
    (" remaining)", " restantes)"),
    ("Runtime initialized. Loading game files...", "Motor inicializado. Cargando archivos del juego..."),
    ("Failed to download ROM: HTTP ", "No se pudo descargar la ROM: HTTP "),
)


def main() -> int:
    if len(sys.argv) != 2:
        print("Uso: patch_shell_es.py <ruta-a-shell.html>", file=sys.stderr)
        return 2

    path = Path(sys.argv[1])
    if not path.is_file():
        print(f"No existe la plantilla del motor: {path}", file=sys.stderr)
        return 2

    source = path.read_text(encoding="utf-8")
    if "Click or drag to load game files" not in source:
        print("La plantilla no coincide con la versión esperada del motor.", file=sys.stderr)
        return 1

    applied = 0
    for old, new in REPLACEMENTS:
        if old in source:
            source = source.replace(old, new)
            applied += 1

    path.write_text(source, encoding="utf-8", newline="\n")
    print(f"Interfaz web traducida: {applied}/{len(REPLACEMENTS)} reemplazos disponibles.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
