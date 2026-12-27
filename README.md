# RigLab 1.1.0

[Descargas de la última versión](https://github.com/AngelJon03/Configurar-Pc/releases/latest)

- **Windows 10/11 x64**. Ejecuta RigLab.exe. Es una aplicación Win32 portátil sin instalador ni navegador. Pulsa una tarjeta para elegir modelo, resolución o calidad para cambiar de modo y Copiar lista para llevar el resultado al portapapeles. Guarda preferencias en HKCU\\Software\\RigLab. El ejecutable carece de firma Authenticode.
- **Android 8 o posterior**. Instala RigLab.apk. La app usa vistas nativas de Kotlin y permite compartir la configuración. Descarga únicamente del repositorio oficial.
- **Web**. Abre RigLab.html sin conexión o usa index.html junto a hardware.webp. Tiene buscador, exportación de texto y guardado local.

Los tres clientes ofrecen naranja y azul, 102 opciones en ocho categorías y siete juegos. Las ilustraciones se reutilizan por familia. Los FPS son aproximaciones sin validación experimental. La fuente sugerida suma los valores aproximados de CPU y GPU, añade 80 W y reserva un 30 % extra. Verifica placa base, refrigeración, conectores, dimensiones y requisitos del fabricante.

## Actualizaciones

Desde 1.1.0 Windows y Android consultan por HTTPS minimum.txt de main al abrir. Si la compilación instalada es menor que el número publicado se bloquea el uso y se ofrece abrir Releases. Descarga manualmente el nuevo EXE o instala la APK sobre la anterior. Una actualización detectada sigue siendo obligatoria sin conexión. Si falla la consulta y no se conocía una actualización obligatoria, el programa funciona sin conexión. La versión 1.0 y la web quedan fuera de esta comprobación.

Para lanzar una versión, incrementa BUILD en launcher.c y versionCode en el manifiesto de Android, actualiza las versiones visibles, compila y prueba ambos paquetes. Firma con la misma clave privada, publica las descargas en Releases y solo entonces aumenta minimum.txt en main al nuevo número. Conserva una copia privada del almacén y su contraseña fuera del repositorio. Perder la clave impide actualizar la instalación Android.

## Compilación en Linux

1. Instala Node.js, Python 3 con Pillow y Zig 0.13.0. Ejecuta `bash build.sh` desde la raíz. prepare.py extrae el catálogo compartido del script de index.html y genera recursos para ambos clientes. Las salidas se encuentran en dist/.
2. Para Android usa Java 21, Kotlin 2.0.21 en PATH, SDK API 35 y Build Tools 35. Define TOOLS con la ruta a Build Tools, ANDROID_JAR con la ruta a android.jar, KEYSTORE con el almacén PKCS12 de una sola clave y RIG_PASS mediante un gestor de secretos. Ejecuta `bash android/build.sh`.
3. Para probar la interfaz web instala Playwright para Python y Chromium en /usr/bin/chromium. Ejecuta `python3 -m http.server 8765 --bind 127.0.0.1` y en otra terminal `python3 smoke.py`.
