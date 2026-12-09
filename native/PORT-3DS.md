# Los Sims 2 DS en Nintendo 3DS (rama port-3ds)

Esta rama solo existe en el fork. El `.3dsx` se genera a partir de tu propia ROM y no se distribuye.

## Compilar

Hace falta Docker con la imagen local `nitro3ds-build` (devkitARM, citro3d, capstone, ndspy):

```
MSYS_NO_PATHCONV=1 docker run --rm -v "$(pwd -W)":/src -w /src nitro3ds-build \
    python3 native/tools/native_build.py /src --platform 3ds -j 8
```

El resultado queda en `native/build/ASJP-3ds/ASJP.3dsx`.

## Tarjeta SD

```
sdmc:/3ds/sims2/sims2.3dsx   el juego (abrir desde el Homebrew Launcher)
sdmc:/3ds/sims2/rom.nds      tu ROM
sdmc:/3ds/sims2/args.txt     opciones, una palabra por línea (opcional)
sdmc:/3ds/dspfirm.cdc        firmware del DSP para el sonido (se saca de tu consola con DSP1)
```

Sin `dspfirm.cdc` el juego funciona, pero sin sonido. En el log aparece "pas de sortie son".

## Qué hace

- **Pantallas:** las dos se dibujan con la GPU (citro3d). La pantalla de arriba usa sus 400x240 nativos (800x240 con relieve): el 3D se rasteriza a la resolución de la 3DS y llena todo el ancho, mostrando lo que el DS cortaba a los lados. El 2D (menús, HUD, pantalla de abajo) es pixel art de 256x192: se dobla a 512x384 y la GPU lo filtra a 320x240, nítido y sin píxeles desiguales. `--smooth` vuelve al filtrado directo (más borroso) y `--sharp` al más cercano.
- **3D:** el 3D del DS lo dibuja la GPU de la 3DS con su z-buffer y sus texturas, y con relieve real con el deslizador 3D. Con `--cpu3d` se vuelve al rasterizador por software.
- **2D:** un motor cuya VRAM, paletas, OAM y registros no cambiaron no se vuelve a dibujar, y una pantalla que no cambió no se vuelve a subir a la GPU.
- **Hilos:** en New 3DS, el dibujo 2D y el sonido van en sus propios núcleos.

## Texturas en alta resolución

1. Arranca con `--dumptex` en `args.txt`. Cada textura que aparezca se guarda en `sdmc:/3ds/sims2/textures/dump/XXXXXXXX.bmp`.
2. Copia las que quieras mejorar a `sdmc:/3ds/sims2/textures/` con el mismo nombre. Agrándalas a cualquier potencia de dos de hasta 1024 y retócalas. Se aceptan BMP de 24 bits, o de 32 bits si llevan transparencia (el 4.º byte es el alfa).
3. Al arrancar, el log dice "textures de remplacement : N" y esas texturas se usan en lugar de las del juego.

### Reescalado automático con IA

`native/tools/upscale_textures.py` hace los pasos 2 y 3 solo, con [Real-ESRGAN](https://github.com/xinntao/Real-ESRGAN) (ejecutable ncnn-vulkan, usa la GPU del PC):

```
python native/tools/upscale_textures.py <SD>/3ds/sims2/textures/dump <SD>/3ds/sims2/textures --esrgan <ruta>/realesrgan-ncnn-vulkan.exe
```

Agranda x4 (hasta 1024; `--scale 2` al doble, `--pth modelo.pth` cualquier modelo de openmodeldb.org; las texturas de menos de 64 px, `--min-size`, y las de `--skip` se dejan originales): el color por la red, la transparencia aparte y sin halos. Las texturas ya hechas se saltan, así que se puede volver a lanzar tras jugar más con `--dumptex`. `--model realesrgan-x4plus-anime` es otro estilo. El paquete sale de tu ROM: se queda en tu SD.

El nombre es una huella de la textura ya decodificada. Si el juego cambia la paleta de una textura, el resultado cuenta como otra textura distinta.

La versión de PC (`native/build/ASJP/ASJP.exe`) también acepta `--dumptex` y escribe `textures/dump/` con las mismas huellas, así que el volcado se puede hacer en el PC, sin la consola y con `--keys` para jugar solo, y el paquete resultante sirve tal cual en la 3DS.

Paquete recomendado: modelo 4x-UltraSharp a `--scale 2`, dejando originales las texturas de menos de 64 px, las caras de los Sims, los cuadros y fotos con personas, los NPC y los iconos de las burbujas de pensamiento (con `--skip`).

### Paquete dentro del CIA o del .3dsx

Las texturas también se leen de `romfs:/textures/`; si la misma textura está en la SD, gana la de la SD. Para meterlas en el ejecutable, pon icono (`icon.smdh`, con `smdhtool`), banner (`banner.png` de 256x128 y `banner.wav`) y una carpeta `romfs/textures/` con el paquete junto a `native/tools/cia/sims2.rsf` y `crear_cia.ps1` (usa makerom de 3DSGuy/Project_CTR y bannertool), y lanza el script. Para el .3dsx: `3dsxtool ASJP.elf sims2.3dsx --smdh=icon.smdh --romfs=romfs`. La ROM sigue en `sdmc:/3ds/sims2/rom.nds`. El CIA y el .3dsx salen de tu ROM: no los compartas.

## Opciones de prueba

| Opción | Efecto |
|---|---|
| `--mute` | sin sonido |
| `--frames N` | sale tras N imágenes del juego (así el log se escribe entero) |
| `--autotouch f:x:y,...` | toca la pantalla en la imagen f; `4500:128:100,6000:180:44` llega a Crear un Sim |
| `--dumpfb N` | cada N imágenes dibujadas guarda lo que muestra la GPU (`fb_XXXXXX.bmp`, 800x480) |
| `--dump N` | cada N imágenes dibujadas guarda la salida 2D de gfx.c |
| `--profgfx` | tiempos del hilo de dibujo, de la GPU y del hilo del juego en el log |
| `--wav sdmc:/3ds/sims2/audio.raw` | graba el sonido mezclado (PCM 32768 Hz, estéreo, 16 bits) |
| `--cpu` | presentación por CPU (sin GPU), para comparar |

## Probar en un emulador

Con Azahar (modo New 3DS), copia los archivos en `user/sdmc/3ds/sims2/`. Las cifras de velocidad de Azahar sirven para comparar versiones entre sí, no para predecir la velocidad de una consola real.
