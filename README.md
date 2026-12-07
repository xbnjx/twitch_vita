# Twitch Vita

[![License: GPL-3.0](https://img.shields.io/badge/License-GPL_3.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-PS_Vita_%7C_PS_TV-informational.svg)](https://www.playstation.com/)
[![SDK](https://img.shields.io/badge/Toolchain-VitaSDK-green.svg)](https://vitasdk.org/)
[![Version](https://img.shields.io/badge/Version-v1.0.0-purple.svg)](https://github.com/xbnjx/twitch_vita/releases)

**Project creator / Creador del proyecto:** [Benjamin Duarte](https://benjaminduarte.lat/)  
**Website / Web:** <https://benjaminduarte.lat/>

---

<details open>
<summary><h2>🇺🇸 English</h2></summary>

Unofficial native Twitch client for PlayStation Vita and PlayStation TV, written in C using the VitaSDK toolchain.

The project implements a high-performance media player with native hardware-accelerated video decoding (`SceVideodec` / `SceAvcdec`), Twitch API integration via secure QR code linking (OAuth Device Flow), support for live streams, past broadcasts (VODs up to 48 hours), and clips with dynamic quality selection, along with an ergonomic UI adapted for both physical controls and touchscreen.

### Table of Contents

- [Features](#features)
- [Console Requirements](#console-requirements-playstation-vita--ps-tv)
- [Installation](#installation)
- [Controls](#controls)
  - [Physical Buttons](#physical-buttons)
  - [Touchscreen](#touchscreen)
- [Build Requirements](#build-requirements)
- [Build Instructions](#build-instructions)
- [Performance & Architecture Notes](#performance--architecture-notes)
- [License](#license)
- [Third-Party Notices & Credits](#third-party-notices--credits)
- [Disclaimer](#disclaimer)

---

### Console Requirements (PlayStation Vita / PS TV)

To install and run Twitch on your console, you need:

1. **Modded console**:
   - Compatible firmware (3.60 or 3.65 recommended) with HENkaku / Enso installed.
   - **"Enable Unsafe Homebrew"** enabled under `Settings > HENkaku Settings`.
2. **VitaShell**:
   - File manager required to transfer packages over USB or FTP and install `.vpk` files.
3. **iTLS-Enso (Required)**:
   - Adds OS-level support for TLS 1.2 and TLS 1.3 with modern root certificates. Twitch and its CDN servers strictly reject connections without modern TLS.
4. **Recommended kernel plugins**:
   - `fd_fix.skprx`: Prevents file descriptor errors and crashes when suspending or resuming apps.
   - `kubridge.skprx`: Provides kernel bridge interoperability required by media applications.

---

### Installation

#### Step 1: Preparation
1. Open the system **Settings** app on your PS Vita.
2. Go to **HENkaku Settings** and ensure **"Enable Unsafe Homebrew"** is checked.
3. Make sure you have an active Wi-Fi connection configured.

#### Step 2: Transfer the VPK to your console
Download the latest `Twitch.vpk` and transfer it to your console using either method in **VitaShell**. You can place it in any folder you like on `ux0:`, though creating a `vpk` folder in `ux0:` (`ux0:vpk/`) is recommended:

- **Option A: USB Cable (Recommended)**
  1. Open **VitaShell**, press **START**, and check that `USB device` is set to your main storage (`Memory Card` or `sd2vita`) and `SELECT button` is set to `USB`.
  2. Connect your Vita to your PC via USB and press **SELECT**.
  3. Copy `Twitch.vpk` to any folder you want on `ux0:` (creating `ux0:vpk/` is recommended).
  4. Press **Circle (◯)** to safely disconnect USB mode.
- **Option B: Local FTP**
  1. Open **VitaShell**, press **START**, and set `SELECT button` to `FTP`.
  2. Press **SELECT** to start the FTP server and connect with your FTP client (e.g. FileZilla or WinSCP).
  3. Upload `Twitch.vpk` to any folder you want on `ux0:` (creating `ux0:vpk/` is recommended).
  4. Press **Circle (◯)** to close the FTP server.

#### Step 3: Install in VitaShell
1. Navigate to the folder where you placed `Twitch.vpk` (e.g., `ux0:vpk/`) in **VitaShell**.
2. Highlight `Twitch.vpk` and press **Cross (✕)** to install.
3. Confirm extended permissions if prompted by pressing **Cross (✕)**.
4. Wait for installation to reach 100%, then optionally delete `Twitch.vpk` with **Triangle (△) > Delete**.

#### Step 4: Launch from LiveArea
1. Press the **PlayStation** button to return to LiveArea.
2. Open the **Twitch** bubble and tap **Start**.

---

### Build Requirements

A Linux or WSL environment with:
- **CMake** (3.20 or newer)
- **Make** or **Ninja**
- **Python 3** & **Git**
- **VitaSDK** (`arm-vita-eabi-gcc` cross-compilation toolchain) with `vita2d`, `libcurl`, `libssl`/`libcrypto`, `jansson`, `freetype`, `libpng`, `libjpeg-turbo`, and `zlib`.

### Build Instructions

```bash
export VITASDK=/path/to/vitasdk
export PATH=$VITASDK/bin:$PATH
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build -- -j$(nproc)
```

This generates `Twitch.vpk` in `build/`, ready to be transferred to your console.

---

### Features

#### Instant Access & Account Linking (Viewer Mode)
- **Instant startup**: Launches directly into the main feed without blocking login checks.
- **Account-free browsing**: Browse live streams, search channels, and watch live broadcasts, VODs, and clips in Viewer Mode.
- **Optional QR code linking**: Link your Twitch account anytime via OAuth Device Flow from *Following* or *Settings* using a QR code and `twitch.tv/activate`.
- **Multi-language selector (English default, 16 languages)**: Alphabetically ordered (ABC) native-script selector available in both *Settings* and the *Login* top bar: `Bahasa Indonesia`, `Deutsch`, `English`, `Español`, `Français`, `Italiano`, `Português`, `Русский`, `العربية`, `اردو`, `বাংলা`, `हिन्दी`, `日本語`, `한국어`, `简体中文`, and `繁體中文`, with full bundled Unicode fonts (DejaVu Sans, Noto Emoji, Noto Sans CJK, Noto Sans Arabic with contextual shaping & RTL reordering, Noto Sans Devanagari, and Noto Sans Bengali).

#### Playback & Quality
- Native hardware-accelerated decoding (`vita-hw-decoder`) for live streams, VODs, and clips.
- Quality selector: **HD** (720p on live streams, 480p on VODs/clips for smooth hardware decoding), **360p** (default), **240p**, and **144p**.
- Non-blocking quality menu, dynamic HLS buffer retention, PTS baseline normalization (fixing the 26.5-hour 33-bit timestamp overflow), and A/V starvation interlock.

#### Navigation & Sections
- **Live**, **Following**, **Settings**, **Global Search** (Square □), **My Channel** (SELECT), and full **Channel Profile** with *Live*, *Videos (VODs)*, and *Clips* sub-tabs.

---

### Controls

#### Physical Buttons

| Button | Menus & Lists | Video Player |
| :--- | :--- | :--- |
| **D-Pad / Left Stick** | Navigate items and cards | Seek ±10 seconds (VODs & Clips) |
| **L / R Triggers** | Switch tabs or channel sub-tabs | VODs: Jump ±1 minute (L: -1m, R: +1m) |
| **Cross (✕)** | Select / Open stream, channel, or clip | Play / Pause |
| **Circle (◯)** | Exit search / Go back / Cancel | Exit player (`[◯] Exit`) |
| **Triangle (△)** | Refresh feed / Generate new QR code | Open quality selector |
| **Square (□)** | Open global channel search | Follow / Unfollow current streamer |
| **START** | Sign in with QR (in Following tab) | Play / Pause |
| **SELECT** | Open "My channel" | Reload live stream |

#### Touchscreen
- Direct tap navigation across tabs, cards, search bar, and **"My channel"**.
- Live stream HUD with **Play/Pause (`▶`/`⏸`)** and **Reload (`⟳`)** buttons.
- VOD & Clip **Release-on-Touch-Up** timeline scrubber with live time preview.

---

### Performance & Architecture Notes

- **VODs up to 48 hours & PTS overflow fix**: Auto-expanding HLS playlist buffer (`hls_buf_ensure`), 47h:59m:59s decoder limit guard, and 33-to-64-bit sign-extended PTS normalization relative to stream start.
- **Exclusion of live chat**: Intentionally omitted to avoid SSL/IRC bandwidth contention, frequent `malloc`/`free` fragmentation on the 512 MB RAM / ARM Cortex-A9 CPU, and FreeType per-frame overhead, keeping 100% of resources dedicated to smooth hardware video decoding.
- **Clips & HD behavior**: Twitch provides scalable clip transcodes (`ClipPlayback`), allowing smooth playback at 360p/480p; "HD" maps to 720p on CBR live streams and 480p on VBR VODs/clips for zero-stutter playback on the 960x544 Vita screen.

---

### License

Distributed under the **GNU General Public License v3.0 (GPL-3.0)**.  
Copyright (C) 2026 **Benjamin Duarte** (<https://benjaminduarte.lat/>). See [LICENSE](LICENSE).

### Third-Party Notices & Credits

Uses open-source libraries and fonts (FFmpeg, libcurl, Mbed TLS, Jansson, libwebp, vita2dlib, qrcodegen, DejaVu Sans, Noto Emoji, Noto Sans CJK, Noto Sans Arabic, Noto Sans Devanagari, Noto Sans Bengali). See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

### Disclaimer

- **Twitch** is a registered trademark of **Twitch Interactive, Inc.** / **Amazon.com, Inc.**
- **PlayStation Vita** and **PlayStation TV** are registered trademarks of **Sony Interactive Entertainment Inc.**
- Independent open-source, non-commercial client not affiliated with or endorsed by Twitch, Amazon, or Sony.

</details>

<details>
<summary><h2>🇪🇸 Español</h2></summary>

Cliente nativo no oficial de Twitch para las consolas PlayStation Vita y PlayStation TV, desarrollado en lenguaje C haciendo uso del toolchain de desarrollo VitaSDK.

El proyecto implementa un reproductor multimedia de alto rendimiento con decodificación de video acelerada por hardware nativo (`SceVideodec` / `SceAvcdec`), integración con la API de Twitch mediante el flujo seguro de vinculación por código QR (OAuth Device Flow), soporte para directos, grabaciones anteriores (VODs de hasta 48 horas) y clips con selección dinámica de resolución, junto con una interfaz de usuario ergonómica adaptada tanto a controles físicos como a pantalla táctil.

### Tabla de Contenidos

- [Características de la aplicación](#características-de-la-aplicación)
- [Requisitos de Instalación en la consola](#requisitos-de-instalación-del-cliente-en-la-consola-playstation-vita--ps-tv)
- [Guía de Instalación](#instalación)
- [Controles](#controles)
  - [Botones físicos](#botones-físicos)
  - [Pantalla táctil](#pantalla-táctil)
- [Requisitos de desarrollo y compilación](#requisitos-de-desarrollo-y-compilación)
- [Instrucciones de compilación](#instrucciones-de-compilación)
- [Consideraciones de rendimiento y arquitectura](#consideraciones-de-rendimiento-y-alcance-del-proyecto)
- [Licencia](#licencia)
- [Avisos de Terceros y Créditos](#avisos-de-terceros-y-créditos)
- [Descargo de responsabilidad (Disclaimer)](#descargo-de-responsabilidad-disclaimer)

---

### Requisitos de Instalación del cliente en la consola (PlayStation Vita / PS TV)

Para instalar y ejecutar Twitch en la consola, se requieren las siguientes condiciones y dependencias:

1. **Consola liberada**:
   - Firmware compatible (3.60 o 3.65 recomendado) con HENkaku / Enso instalado.
   - Opción **"Activar homebrew no seguro"** habilitada en `Ajustes > Ajustes de HENkaku`.
2. **VitaShell**:
   - Administrador de archivos esencial para transferir paquetes mediante USB o FTP e instalar archivos `.vpk`.
3. **iTLS-Enso (Imprescindible)**:
   - Añade soporte a nivel del sistema operativo para los protocolos TLS 1.2 y TLS 1.3 con certificados raíz modernos actualizados. Twitch y sus servidores de streaming (CDN) rechazan estrictamente conexiones que no utilicen TLS moderno.
4. **Plugins de kernel recomendados**:
   - `fd_fix.skprx`: Corrige errores y caídas en los descriptores de archivos al suspender o reanudar aplicaciones.
   - `kubridge.skprx`: Facilita la interoperabilidad y puente de funciones de kernel requeridas por aplicaciones multimedia.

---

### Instalación

Sigue estos pasos detallados para instalar el cliente de Twitch en tu PlayStation Vita o PlayStation TV:

#### Paso 1: Preparación previa
1. Enciende tu consola y dirígete a la aplicación del sistema **Ajustes**.
2. Entra en **Ajustes de HENkaku** y asegúrate de que la casilla **"Activar homebrew no seguro"** (*Enable Unsafe Homebrew*) esté marcada.
3. Asegúrate de tener una conexión a internet Wi-Fi activa y configurada.

#### Paso 2: Transferencia del archivo VPK a la consola
Descarga la versión más reciente del archivo `Twitch.vpk` y transfiérelo a tu consola utilizando cualquiera de estos dos métodos en **VitaShell**. Puedes moverlo a la carpeta que prefieras dentro de `ux0:`, aunque se recomienda crear una carpeta llamada `vpk` en `ux0:` (`ux0:vpk/`):

- **Opción A: Mediante cable USB (Recomendado por velocidad)**
  1. Abre **VitaShell**, presiona **START** y verifica que en `USB device` esté seleccionada tu tarjeta principal (`Memory Card` o `sd2vita`) y en `SELECT button` esté configurado en `USB`.
  2. Conecta la consola a tu ordenador mediante el cable USB y presiona **SELECT**.
  3. Copia el archivo `Twitch.vpk` en la carpeta que quieras dentro de `ux0:` (se recomienda crear `ux0:vpk/`).
  4. Al finalizar la copia, presiona **Círculo (◯)** para desconectar de forma segura el modo USB.
- **Opción B: Mediante red local por FTP**
  1. Abre **VitaShell**, presiona **START** y verifica que `SELECT button` esté configurado en `FTP`.
  2. Presiona **SELECT** para iniciar el servidor FTP y conéctate desde tu cliente FTP favorito (FileZilla, WinSCP, etc.).
  3. Navega a la carpeta que prefieras dentro de `ux0:` (se recomienda crear `ux0:vpk/`) y transfiere el archivo `Twitch.vpk`.
  4. Presiona **Círculo (◯)** para cerrar el servidor FTP.

#### Paso 3: Instalación del paquete en VitaShell
1. Dentro de **VitaShell**, navega hasta la carpeta donde guardaste el archivo (por ejemplo, `ux0:vpk/`).
2. Resalta `Twitch.vpk` y presiona **Cruz (✕)** para confirmar la instalación.
3. Si aparece una advertencia sobre permisos extendidos, presiona **Cruz (✕)** nuevamente.
4. Espera al 100% y opcionalmente borra el instalador con **Triángulo (△) > Delete**.

#### Paso 4: Ejecución desde el LiveArea
1. Presiona el botón **PlayStation** para regresar al LiveArea.
2. Toca la burbuja de **Twitch** y pulsa **Iniciar**.

---

### Requisitos de desarrollo y compilación

Entorno basado en Linux o WSL con:
- **CMake** (versión 3.20 o superior)
- **Make** o **Ninja**
- **Python 3** y **Git**
- **VitaSDK** (`arm-vita-eabi-gcc`) con `vita2d`, `libcurl`, `libssl` y `libcrypto`, `jansson`, `freetype`, `libpng`, `libjpeg-turbo` y `zlib`.

### Instrucciones de compilación

```bash
export VITASDK=/ruta/a/vitasdk
export PATH=$VITASDK/bin:$PATH
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build -- -j$(nproc)
```

Al finalizar se generará `Twitch.vpk` dentro de `build/`, listo para transferir a la consola.

---

### Características de la aplicación

#### Acceso directo con y sin cuenta (Modo Espectador)
- **Inicio inmediato**: Arranca directo a la pantalla principal sin verificaciones bloqueantes de sesión.
- **Uso sin cuenta**: Explora transmisiones en vivo, busca canales y reproduce directos, VODs y clips en Modo Espectador.
- **Vinculación opcional por código QR**: Vincula tu cuenta mediante OAuth Device Flow desde *Siguiendo* o *Ajustes* en `twitch.tv/activate`.
- **Selector multi-idioma (Inglés por defecto, 16 idiomas)**: Selector ordenado alfabéticamente (ABC) con el nombre propio de cada idioma disponible tanto en *Ajustes* como en la barra superior de *Login*: `Bahasa Indonesia`, `Deutsch`, `English`, `Español`, `Français`, `Italiano`, `Português`, `Русский`, `العربية`, `اردو`, `বাংলা`, `हिन्दी`, `日本語`, `한국어`, `简体中文` y `繁體中文`, con fuentes Unicode completas empaquetadas (DejaVu Sans, Noto Emoji, Noto Sans CJK, Noto Sans Arabic con modelado contextual y ordenamiento RTL, Noto Sans Devanagari y Noto Sans Bengali).

#### Reproducción y Calidades
- Decodificación acelerada por hardware nativo (`vita-hw-decoder`) para directos, VODs y clips.
- Selector de calidades: **HD** (720p en directos, 480p en VODs/clips para fluidez constante), **360p** (predeterminada), **240p** y **144p**.
- Menú de calidad no bloqueante, búfer HLS dinámico, normalización de marca de tiempo base PTS (evita el salto errático a la hora 26 por desbordamiento de 33 bits) y bloqueo bidireccional de desincronización A/V.

#### Navegación y Secciones
- **En vivo**, **Siguiendo**, **Ajustes**, **Búsqueda global** (Cuadrado □), **Mi canal** (SELECT) y **Perfil de Canal** con subpestañas *En vivo*, *Videos* y *Clips*.

---

### Controles

#### Botones físicos

| Botón | En Menús y Listas | En Reproductor de Video |
| :--- | :--- | :--- |
| **D-Pad / Stick Izquierdo** | Navegar entre elementos y tarjetas | Adelantar / Retroceder 10 segundos (VODs y Clips) |
| **Gatillos L / R** | Alternar pestañas o subpestañas de canal | En VODs: Salto rápido de 1 minuto (L: -1 min, R: +1 min) |
| **Cruz (✕)** | Seleccionar / Abrir stream, canal o clip | Pausar / Reanudar reproducción |
| **Círculo (◯)** | Salir de búsqueda / Volver / Cancelar | Salir del reproductor (`[◯] Salir`) |
| **Triángulo (△)** | Actualizar feed / Generar nuevo código QR | Abrir selector de calidad |
| **Cuadrado (□)** | Iniciar búsqueda global de canales | Seguir / Dejar de seguir streamer actual |
| **START** | Iniciar sesión con QR (en Siguiendo) | Pausar / Reanudar reproducción |
| **SELECT** | Abrir directamente "Mi canal" | Recargar señal del directo (en vivo) |

#### Pantalla táctil
- Toque directo sobre cualquier transmisión, barra de búsqueda o botón **"Mi canal"**.
- Controles táctiles en directo: **Pausar / Reanudar (`▶` / `⏸`)** y **Recargar señal (`⟳`)**.
- Barra de tiempo (*Release on Touch Up*) en VODs y Clips con previsualización del minutero en tiempo real.

---

### Consideraciones de rendimiento y alcance del proyecto

- **Soporte de VODs de hasta 48 horas y desbordamiento PTS**: Búfer HLS autoexpandible (`hls_buf_ensure`), límite seguro de 47h:59m:59s y extensión de signo de 33 a 64 bits relativa al inicio del stream.
- **Exclusión del chat interactivo**: Excluido intencionalmente para evitar contención SSL/IRC, fragmentación de memoria (`malloc`/`free`) en la RAM de 512 MB / CPU ARM Cortex-A9 y sobrecarga de FreeType por cuadro, dedicando el 100% de recursos a la decodificación de video.
- **Clips y calidad HD**: Twitch provee transcodificaciones escalables (`ClipPlayback`), permitiendo reproducción fluida en 360p/480p; "HD" mapea a 720p en directos CBR y a 480p en VODs/clips VBR para evitar micro-congelamientos en la pantalla de 960x544 de la Vita.

---

### Licencia

Distribuido bajo los términos de **GNU General Public License v3.0 (GPL-3.0)**.  
Copyright (C) 2026 **Benjamin Duarte** (<https://benjaminduarte.lat/>). Consulta [LICENSE](LICENSE).

### Avisos de Terceros y Créditos

Utiliza librerías y tipografías de código abierto (FFmpeg, libcurl, Mbed TLS, Jansson, libwebp, vita2dlib, qrcodegen, DejaVu Sans, Noto Emoji, Noto Sans CJK, Noto Sans Arabic, Noto Sans Devanagari y Noto Sans Bengali). Revisa [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

### Descargo de responsabilidad (Disclaimer)

- **Twitch** es una marca registrada de **Twitch Interactive, Inc.** o **Amazon.com, Inc.**
- **PlayStation Vita** y **PlayStation TV** son marcas registradas de **Sony Interactive Entertainment Inc.**
- Desarrollo independiente y de código abierto sin fines comerciales, no afiliado ni respaldado oficialmente por Twitch, Amazon o Sony.

</details>
