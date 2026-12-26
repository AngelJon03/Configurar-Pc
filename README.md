# RigLab

[Descarga para Windows x64 y versión web](https://github.com/AngelJon03/Configurar-Pc/releases/latest)

El ejecutable sin firma extrae la interfaz en %LOCALAPPDATA%\RigLab\index.html e intenta abrirla en una ventana de Edge. Si Edge no está disponible intenta usar el navegador predeterminado. También puedes abrir RigLab.html directamente. Funciona sin servidor y sin conexión.

102 opciones en ocho categorías. Las ilustraciones son representativas y se reutilizan. Las estimaciones de FPS son heurísticas sin validación experimental. La potencia sugerida suma los valores aproximados de CPU y GPU, añade 80 W y reserva un 30 % extra. Consulta los requisitos del fabricante y comprueba placa base, refrigeración y compatibilidad física por separado.

## Desarrollo en Linux
Abre index.html junto a hardware.webp. Para compilar ambas ediciones usa Python 3 y Zig 0.13.0 en PATH y ejecuta `bash build.sh`. Los resultados quedan en dist/.

Para las pruebas instala Playwright para Python y Chromium en /usr/bin/chromium. Ejecuta `python3 -m http.server 8765 --bind 127.0.0.1` en la raíz y en otra terminal `python3 smoke.py`.
