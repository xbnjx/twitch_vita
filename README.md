# Twitch Vita

[![Platform](https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=for-the-badge&logo=playstation)](https://github.com/)
[![Language](https://img.shields.io/badge/Language-C11-00599C.svg?style=for-the-badge&logo=c)](https://github.com/)
[![License](https://img.shields.io/badge/License-GPL%20v3-2ea44f.svg?style=for-the-badge)](LICENSE)
[![Toolchain](https://img.shields.io/badge/Toolchain-VitaSDK-ff69b4.svg?style=for-the-badge)](https://vitasdk.org/)
[![Firmware](https://img.shields.io/badge/Firmware-3.60%20%7C%203.65-blueviolet.svg?style=for-the-badge)](https://github.com/)

---

<details>
<summary><strong>🇺🇸 English</strong></summary>

**Unofficial native Twitch client for PlayStation Vita and PlayStation TV**, written in C using the VitaSDK toolchain.

- **Project creator**: Benjamin Duarte
- **Website**: [https://benjaminduarte.lat/](https://benjaminduarte.lat/)

The project implements a high-performance media player with native hardware-accelerated video decoding (`SceVideodec` / `SceAvcdec`), Twitch API integration via secure QR code linking (OAuth Device Flow), support for live streams, past broadcasts (VODs up to 48 hours), and clips with dynamic quality selection, along with an ergonomic UI adapted for both physical controls and touchscreen.

![Twitch Vita (English)](https://benjaminduarte.lat/static/uploads/galeria/twitch-vita-ingles.webp?v=1798606205)

---

### Table of Contents

1. [Console Installation Requirements](#en-console-requirements)
2. [Installation](#en-installation)
3. [Build Requirements](#en-build-requirements)
4. [Build Instructions](#en-build-instructions)
5. [Application Features](#en-features)
   - [Direct Access & Viewer Mode](#en-viewer-mode)
   - [Playback & Qualities](#en-playback)
   - [Multi-Language & Font Support (16 Languages)](#en-languages)
   - [Navigation & Sections](#en-navigation)
6. [Controls](#en-controls)
   - [Physical Buttons](#en-physical-buttons)
   - [Touchscreen](#en-touchscreen)
7. [Performance & Scope Considerations](#en-performance)
   - [VODs up to 48 Hours & PTS Overflow Fix](#en-vods-pts)
   - [Exclusion of Live Chat](#en-no-chat)
   - [Clips & HD Quality Behavior](#en-clips-hd)
8. [Legal Notice & Trademarks](#en-legal)
9. [License & Third-Party Credits](#en-license)

---

<a id="en-console-requirements"></a>
### Console Installation Requirements (PlayStation Vita / PS TV)

To install and run Twitch on your console, the following system requirements apply:

1. **Modded console**:
   - Compatible firmware (3.60 or 3.65 recommended) with HENkaku / Enso installed.
   - **"Enable Unsafe Homebrew"** checked in `Settings > HENkaku Settings`.
2. **VitaShell**:
   - File manager required to transfer packages via USB or FTP and install the `.vpk` file.
3. **iTLS-Enso (Essential)**:
   - Adds OS-level support for TLS 1.2 and TLS 1.3 with updated root certificates. Twitch and its CDN servers strictly reject connections without modern TLS.
4. **Recommended kernel plugins**:
   - `fd_fix.skprx`: Prevents file descriptor errors and crashes when suspending or resuming apps.
   - `kubridge.skprx`: Provides kernel bridge interoperability required by media applications.

---

<a id="en-installation"></a>
### Installation

1. **Prepare the console**: Enable **Unsafe Homebrew** in `Settings > HENkaku Settings` and connect to a Wi-Fi network.
2. **Transfer `Twitch.vpk`**: Copy `Twitch.vpk` via USB or FTP in **VitaShell** to any folder you like on `ux0:` (creating a `ux0:vpk/` folder is recommended).
3. **Install**: Highlight `Twitch.vpk` in **VitaShell**, press **Cross (✕)** to install, and confirm extended permissions if prompted.
4. **Launch**: Return to the **LiveArea**, tap the **Twitch** bubble, and press **Start**.

---

<a id="en-build-requirements"></a>
### Build Requirements

A Linux or WSL environment with:
- **CMake** (3.16+), **Make** or **Ninja**, **Python 3**, **Git**
- **VitaSDK** (`arm-vita-eabi-gcc`) with `vita2d`, `libcurl`, `mbedtls`, `jansson`, `freetype`, `libpng`, `libjpeg-turbo`, `zlib` (plus the bundled `external/vita-hw-decoder` and `external/vita-https` dependencies).

---

<a id="en-build-instructions"></a>
### Build Instructions

```bash
export VITASDK=/path/to/vitasdk
export PATH=$VITASDK/bin:$PATH
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build -- -j$(nproc)
```

This produces `Twitch.vpk` inside the `build/` directory.

---

<a id="en-features"></a>
### Application Features

<a id="en-viewer-mode"></a>
#### Direct Access & Viewer Mode
- **Instant startup**: Launches straight into the main feed without blocking login checks.
- **Account-free browsing**: Browse live streams, search channels, and watch live broadcasts, VODs, and clips in Viewer Mode.
- **Optional QR Device Flow Login**: Link your Twitch account anytime via OAuth Device Flow from *Following* or *Settings* using a QR code at `twitch.tv/activate`.
- **Language switcher in login & settings**: Integrated language selector accessible directly from both the QR login top bar and *Settings*.

<a id="en-playback"></a>
#### Playback & Qualities
- Native hardware-accelerated decoding (`vita-hw-decoder`) for live streams, VODs, and clips.
- Quality selector: **HD** (720p on live streams, 480p on VODs/clips for smooth hardware decoding), **360p** (default), **240p**, and **144p** — non-blocking, keeping playback smooth while switching.
- Dynamic HLS buffer retention, PTS baseline normalization (fixing the 26.5-hour 33-bit timestamp overflow), and A/V starvation interlock.
- **VODs up to 48 hours**: Supports VODs up to `47h:59m:59s` with position-preserving quality switching, ±10s D-Pad seeking, ±1m L/R jumping, release-on-touch-up scrubber, and pause/reload HUD controls.

<a id="en-languages"></a>
#### Multi-Language & Font Support (16 Languages)
- **Default language**: **English**.
- **16 languages** in alphabetical order, each displayed in its own native script for instant recognition:
  - `Bahasa Indonesia`, `Deutsch`, `English`, `Español`, `Français`, `Italiano`, `Português`, `Русский`, `العربية`, `اردو`, `বাংলা`, `हिन्दी`, `日本語`, `한국어`, `简体中文`, `繁體中文`
- **Zero missing glyphs (no tofu/boxes)**: Bundled Unicode fonts (`font.ttf`, `emoji.ttf`, `font_arabic.ttf`, `font_devanagari.ttf`, `font_bengali.ttf`, `font_cjk.ttc`) plus contextual Arabic/Urdu shaping and RTL reordering ensure every script renders cleanly.

<a id="en-navigation"></a>
#### Navigation & Sections
- **Live**, **Following**, **Settings**, **Global Search** (Square `□` or top search bar), **My channel** (`SELECT`), and full **Channel Profile** with *Live*, *Videos (VODs)*, and *Clips* sub-tabs.
- **PlayStation Vita button icons**: On-screen prompts using native Vita button icons (`✕`, `◯`, `△`, `□`, `L`, `R`, `START`, `SELECT`).

---

<a id="en-controls"></a>
### Controls

<a id="en-physical-buttons"></a>
#### Physical Buttons

| Button | Menus & Lists | Video Player |
| :--- | :--- | :--- |
| **D-Pad / Left Stick** | Navigate items and cards | Seek ±10 seconds (VODs & Clips) |
| **L / R Triggers** | Switch tabs or channel sub-tabs | VODs: Jump ±1 minute (L: -1m, R: +1m) |
| **Cross (✕)** | Select / Open stream, channel, or clip | Pause / Resume playback |
| **Circle (◯)** | Exit search / Go back / Cancel | Exit player (`[◯] Exit`) |
| **Triangle (△)** | Refresh feed / Generate new QR code | Open quality selector (HD, 360p, 240p, 144p) |
| **Square (□)** | Open global channel search | Follow / Unfollow current streamer |
| **START** | Sign in with QR (in Following tab) | Pause / Resume playback |
| **SELECT** | Open "My channel" | Reload live stream |

<a id="en-touchscreen"></a>
#### Touchscreen
- Direct tap navigation across tabs, cards, search bar, and **"My channel"**.
- Live stream HUD with **Play/Pause (`▶`/`⏸`)** and **Reload (`⟳`)** buttons.
- VOD & Clip **Release-on-Touch-Up** timeline scrubber with live time preview.

---

<a id="en-performance"></a>
### Performance & Scope Considerations

<a id="en-vods-pts"></a>
#### VODs up to 48 Hours & PTS Overflow Fix
Auto-expanding HLS playlist buffer (`hls_buf_ensure`), `47h:59m:59s` decoder limit guard, and 33-to-64-bit sign-extended PTS normalization relative to stream start prevent timestamp stalls after 26.5 hours.

<a id="en-no-chat"></a>
#### Exclusion of Live Chat
Live chat was intentionally omitted to avoid SSL/IRC bandwidth contention, frequent `malloc`/`free` fragmentation on the 512 MB RAM / ARM Cortex-A9 CPU, and FreeType per-frame overhead, keeping 100% of resources dedicated to smooth hardware video decoding.

<a id="en-clips-hd"></a>
#### Clips & HD Quality Behavior
Twitch provides scalable clip transcodes (`ClipPlayback`), enabling smooth playback at 360p/480p; **HD** maps to 720p on CBR live streams and 480p on VBR VODs/clips for zero-stutter playback on the 960×544 Vita screen.

---

<a id="en-legal"></a>
### Legal Notice & Trademarks
- **Twitch** is a registered trademark of **Twitch Interactive, Inc.** / **Amazon.com, Inc.**
- **PlayStation Vita** and **PlayStation TV** are registered trademarks of **Sony Interactive Entertainment Inc.**
- Independent open-source, non-commercial client not affiliated with or endorsed by Twitch, Amazon, or Sony.

---

<a id="en-license"></a>
### License & Third-Party Credits
- **Source code**: **GNU General Public License v3.0 (GPL-3.0)** — Copyright (C) 2026 **Benjamin Duarte** ([https://benjaminduarte.lat/](https://benjaminduarte.lat/)). See [LICENSE](LICENSE).
- **Third-party notices**: Uses open-source libraries and fonts (FFmpeg, libcurl, Mbed TLS, Jansson, libwebp, vita2dlib, qrcodegen, DejaVu Sans, Noto Emoji, Noto Sans CJK, Noto Sans Arabic, Noto Sans Devanagari, Noto Sans Bengali). See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

</details>

<details>
<summary><strong>🇪🇸 Español</strong></summary>

**Cliente nativo no oficial de Twitch para PlayStation Vita y PlayStation TV**, desarrollado en lenguaje C haciendo uso del toolchain VitaSDK.

- **Creador del proyecto**: Benjamin Duarte
- **Sitio web**: [https://benjaminduarte.lat/](https://benjaminduarte.lat/)

El proyecto implementa un reproductor multimedia de alto rendimiento con decodificación de video acelerada por hardware nativo (`SceVideodec` / `SceAvcdec`), integración con la API de Twitch mediante el flujo seguro de vinculación por código QR (OAuth Device Flow), soporte para directos, grabaciones anteriores (VODs de hasta 48 horas) y clips con selección dinámica de resolución, junto con una interfaz de usuario ergonómica adaptada tanto a controles físicos como a pantalla táctil.

![Twitch Vita (Español)](https://benjaminduarte.lat/static/uploads/galeria/twitch-vita-espanol.webp?v=1798606244)

---

### Tabla de Contenidos

1. [Requisitos de Instalación en la Consola](#es-requisitos-consola)
2. [Instalación](#es-instalacion)
3. [Requisitos de Compilación](#es-requisitos-compilacion)
4. [Instrucciones de Compilación](#es-instrucciones-compilacion)
5. [Características de la Aplicación](#es-caracteristicas)
   - [Acceso Directo y Modo Espectador](#es-modo-espectador)
   - [Reproducción y Calidades](#es-reproduccion)
   - [Soporte Multilenguaje y Fuentes (16 Idiomas)](#es-idiomas)
   - [Navegación y Secciones](#es-navegacion)
6. [Controles](#es-controles)
   - [Botones Físicos](#es-botones-fisicos)
   - [Pantalla Táctil](#es-pantalla-tactil)
7. [Consideraciones de Rendimiento y Alcance](#es-rendimiento)
   - [VODs de hasta 48 horas y corrección de desbordamiento PTS](#es-vods-pts)
   - [Exclusión del chat en vivo](#es-sin-chat)
   - [Clips y comportamiento de la calidad HD](#es-clips-hd)
8. [Aviso Legal y Marcas Registradas](#es-legal)
9. [Licencia y Créditos](#es-licencia)

---

<a id="es-requisitos-consola"></a>
### Requisitos de Instalación en la Consola (PlayStation Vita / PS TV)

1. **Consola liberada**:
   - Firmware compatible (3.60 o 3.65 recomendado) con HENkaku / Enso instalado.
   - Opción **"Activar homebrew no seguro"** (*Enable Unsafe Homebrew*) habilitada en `Ajustes > Ajustes de HENkaku`.
2. **VitaShell**:
   - Administrador de archivos esencial para transferir paquetes mediante USB o FTP e instalar el archivo `.vpk`.
3. **iTLS-Enso (Imprescindible)**:
   - Añade soporte a nivel de sistema operativo para los protocolos TLS 1.2 y TLS 1.3 con certificados raíz modernos. Twitch y sus servidores CDN rechazan estrictamente conexiones que no utilicen TLS moderno.
4. **Plugins de kernel recomendados**:
   - `fd_fix.skprx`: Corrige errores y caídas en los descriptores de archivos al suspender o reanudar aplicaciones.
   - `kubridge.skprx`: Facilita la interoperabilidad y puente de funciones de kernel requeridas por aplicaciones multimedia.

---

<a id="es-instalacion"></a>
### Instalación

1. **Preparación previa**: Activa **"Activar homebrew no seguro"** en `Ajustes > Ajustes de HENkaku` y conéctate a una red Wi-Fi.
2. **Transferencia de `Twitch.vpk`**: Copia `Twitch.vpk` por USB o FTP usando **VitaShell** a la carpeta que prefieras dentro de `ux0:` (se recomienda crear una carpeta llamada `vpk` en `ux0:`, es decir, `ux0:vpk/`).
3. **Instalación**: Selecciona `Twitch.vpk` en **VitaShell**, presiona **Cruz (✕)** para instalar y confirma los permisos extendidos si se solicitan.
4. **Ejecución**: Regresa al **LiveArea**, toca la burbuja de **Twitch** y pulsa **Iniciar**.

---

<a id="es-requisitos-compilacion"></a>
### Requisitos de Compilación

Entorno Linux o WSL con:
- **CMake** (3.16+), **Make** o **Ninja**, **Python 3**, **Git**
- **VitaSDK** (`arm-vita-eabi-gcc`) con `vita2d`, `libcurl`, `mbedtls`, `jansson`, `freetype`, `libpng`, `libjpeg-turbo`, `zlib` (además de las dependencias incluidas en `external/vita-hw-decoder` y `external/vita-https`).

---

<a id="es-instrucciones-compilacion"></a>
### Instrucciones de Compilación

```bash
export VITASDK=/ruta/a/vitasdk
export PATH=$VITASDK/bin:$PATH
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build -- -j$(nproc)
```

Al finalizar se generará `Twitch.vpk` dentro de la carpeta `build/`.

---

<a id="es-caracteristicas"></a>
### Características de la Aplicación

<a id="es-modo-espectador"></a>
#### Acceso Directo y Modo Espectador
- **Inicio inmediato**: Arranca directo a la pantalla principal sin verificaciones bloqueantes de sesión.
- **Uso sin cuenta**: Explora transmisiones en vivo, busca canales y reproduce directos, VODs y clips en Modo Espectador.
- **Vinculación opcional por código QR**: Vincula tu cuenta mediante OAuth Device Flow desde *Siguiendo* o *Ajustes* en `twitch.tv/activate`.
- **Selector de idioma en login y ajustes**: Selector integrado tanto en la barra superior de la pantalla de vinculación QR como en *Ajustes*.

<a id="es-reproduccion"></a>
#### Reproducción y Calidades
- Decodificación acelerada por hardware nativo (`vita-hw-decoder`) para directos, VODs y clips.
- Selector de calidades: **HD** (720p en directos, 480p en VODs/clips para fluidez constante), **360p** (predeterminada), **240p** y **144p** — no bloqueante, manteniendo la fluidez al cambiar resolución.
- Búfer HLS dinámico, normalización de marca de tiempo base PTS (evita el salto errático a la hora 26 por desbordamiento de 33 bits) y bloqueo bidireccional de desincronización A/V.
- **VODs hasta 48 horas**: Soporta grabaciones de hasta `47h:59m:59s` conservando el segundo al cambiar calidad, búsqueda ±10s con D-Pad, salto ±1m con L/R, barra temporal *release on touch up* y controles de pausa/recarga en el HUD.

<a id="es-idiomas"></a>
#### Soporte Multilenguaje y Fuentes (16 Idiomas)
- **Idioma por defecto**: **English (Inglés)**.
- **16 idiomas** en orden alfabético, mostrados en su propio idioma para identificarse fácilmente:
  - `Bahasa Indonesia`, `Deutsch`, `English`, `Español`, `Français`, `Italiano`, `Português`, `Русский`, `العربية`, `اردو`, `বাংলা`, `हिन्दी`, `日本語`, `한국어`, `简体中文`, `繁體中文`
- **Cero cuadrados / caracteres faltantes**: Fuentes Unicode empaquetadas (`font.ttf`, `emoji.ttf`, `font_arabic.ttf`, `font_devanagari.ttf`, `font_bengali.ttf`, `font_cjk.ttc`) junto con modelado contextual árabe/urdú y ordenamiento RTL para que todos los caracteres se vean perfectos.

<a id="es-navegacion"></a>
#### Navegación y Secciones
- **En vivo**, **Siguiendo**, **Ajustes**, **Búsqueda global** (Cuadrado `□` o barra superior), **Mi canal** (`SELECT`) y **Perfil de Canal** completo con subpestañas *En vivo*, *Videos (VODs)* y *Clips*.
- **Iconos reales de PlayStation Vita**: Indicadores gráficos nativos (`✕`, `◯`, `△`, `□`, `L`, `R`, `START`, `SELECT`).

---

<a id="es-controles"></a>
### Controles

<a id="es-botones-fisicos"></a>
#### Botones Físicos

| Botón | En Menús y Listas | En Reproductor de Video |
| :--- | :--- | :--- |
| **D-Pad / Stick Izquierdo** | Navegar entre elementos y tarjetas | Adelantar / Retroceder 10 segundos (VODs y Clips) |
| **Gatillos L / R** | Alternar pestañas o subpestañas de canal | En VODs: Salto rápido de 1 minuto (L: -1 min, R: +1 min) |
| **Cruz (✕)** | Seleccionar / Abrir stream, canal o clip | Pausar / Reanudar reproducción |
| **Círculo (◯)** | Salir de búsqueda / Volver / Cancelar | Salir del reproductor (`[◯] Salir`) |
| **Triángulo (△)** | Actualizar feed / Generar nuevo código QR | Abrir selector de calidad (HD, 360p, 240p, 144p) |
| **Cuadrado (□)** | Iniciar búsqueda global de canales | Seguir / Dejar de seguir streamer actual |
| **START** | Iniciar sesión con QR (en Siguiendo) | Pausar / Reanudar reproducción |
| **SELECT** | Abrir directamente "Mi canal" | Recargar señal del directo (en vivo) |

<a id="es-pantalla-tactil"></a>
#### Pantalla Táctil
- Toque directo sobre pestañas, tarjetas, barra de búsqueda y botón **"Mi canal"**.
- Controles táctiles en directo: **Pausar / Reanudar (`▶` / `⏸`)** y **Recargar señal (`⟳`)**.
- Barra de tiempo (*Release on Touch Up*) en VODs y Clips con previsualización del minutero en tiempo real.

---

<a id="es-rendimiento"></a>
### Consideraciones de Rendimiento y Alcance

<a id="es-vods-pts"></a>
#### VODs de hasta 48 horas y corrección de desbordamiento PTS
Búfer HLS autoexpandible (`hls_buf_ensure`), límite seguro de `47h:59m:59s` y extensión de signo de 33 a 64 bits relativa al inicio del stream para evitar bloqueos después de las 26.5 horas.

<a id="es-sin-chat"></a>
#### Exclusión del chat en vivo
Excluido intencionalmente para evitar contención SSL/IRC, fragmentación de memoria (`malloc`/`free`) en la RAM de 512 MB / CPU ARM Cortex-A9 y sobrecarga de FreeType por cuadro, dedicando el 100% de recursos a la decodificación de video.

<a id="es-clips-hd"></a>
#### Clips y comportamiento de la calidad HD
Twitch provee transcodificaciones escalables (`ClipPlayback`), permitiendo reproducción fluida en 360p/480p; **HD** mapea a 720p en directos CBR y a 480p en VODs/clips VBR para evitar micro-congelamientos en la pantalla de 960×544 de la Vita.

---

<a id="es-legal"></a>
### Aviso Legal y Marcas Registradas
- **Twitch** es una marca registrada de **Twitch Interactive, Inc.** / **Amazon.com, Inc.**
- **PlayStation Vita** y **PlayStation TV** son marcas registradas de **Sony Interactive Entertainment Inc.**
- Desarrollo independiente y de código abierto sin fines comerciales, no afiliado ni respaldado oficialmente por Twitch, Amazon o Sony.

---

<a id="es-licencia"></a>
### Licencia y Créditos a Terceros
- **Código fuente**: **GNU General Public License v3.0 (GPL-3.0)** — Copyright (C) 2026 **Benjamin Duarte** ([https://benjaminduarte.lat/](https://benjaminduarte.lat/)). Consulta [LICENSE](LICENSE).
- **Avisos de terceros**: Utiliza librerías y tipografías de código abierto (FFmpeg, libcurl, Mbed TLS, Jansson, libwebp, vita2dlib, qrcodegen, DejaVu Sans, Noto Emoji, Noto Sans CJK, Noto Sans Arabic, Noto Sans Devanagari y Noto Sans Bengali). Consulta [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

</details>
