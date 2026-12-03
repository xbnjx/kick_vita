# Kick Vita

[![Platform](https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=for-the-badge&logo=playstation)](https://github.com/)
[![Language](https://img.shields.io/badge/Language-C11-00599C.svg?style=for-the-badge&logo=c)](https://github.com/)
[![License](https://img.shields.io/badge/License-GPL%20v3-2ea44f.svg?style=for-the-badge)](LICENSE)
[![Toolchain](https://img.shields.io/badge/Toolchain-VitaSDK-ff69b4.svg?style=for-the-badge)](https://vitasdk.org/)
[![Firmware](https://img.shields.io/badge/Firmware-3.60%20%7C%203.65-blueviolet.svg?style=for-the-badge)](https://github.com/)

**Language / Idioma:** [🇺🇸 English](#english) | [🇪🇸 Español](#español)

---

<a id="english"></a>
<details open>
<summary><h2>🇺🇸 English</h2></summary>

**Unofficial native Kick client for PlayStation Vita and PlayStation TV**, built from the ground up in C using the VitaSDK toolchain.

- **Creator**: Benjamin Duarte
- **Website**: [https://benjaminduarte.lat/](https://benjaminduarte.lat/)

The project implements a high-performance stream player with native hardware-accelerated video decoding (`SceAvcdec`), Kick API integration via the Device Flow standard (QR code linking), navigation tailored for both physical controls and touch screen, full multi-language UI support (16 languages, English by default), and comprehensive memory-bus and GPU optimizations.

---

### Table of Contents

1. [Console Installation Requirements](#console-installation-requirements-playstation-vita--ps-tv)
2. [Installation](#installation)
3. [Build Requirements](#development-and-build-requirements)
4. [Build Instructions](#build-instructions)
5. [Application Features](#application-features)
   - [Direct Access & Viewer Mode](#direct-access-with-and-without-account-viewer-mode)
   - [Multi-language Support & Fonts](#multi-language-support-and-font-rendering)
   - [Playback & Quality](#playback-and-qualities)
   - [48-Hour VOD Optimizations](#vods-optimized-up-to-48-hours)
   - [Navigation & Sections](#navigation-and-sections)
6. [Controls](#controls)
   - [Physical Buttons](#physical-buttons)
   - [Touch Screen](#touch-screen)
7. [Performance Considerations & Project Scope](#performance-considerations-and-project-scope)
8. [Legal Notice & Trademarks](#legal-notice-and-trademarks)
9. [License & Third-Party Credits](#license-and-third-party-credits)

---

### Console Installation Requirements (PlayStation Vita / PS TV)

1. **Modded console**:
   - Compatible firmware (3.60 or 3.65 recommended) with HENkaku / Enso installed.
   - **"Enable Unsafe Homebrew"** enabled under `Settings > HENkaku Settings`.
2. **VitaShell**:
   - File manager required to transfer packages via USB or FTP and install `.vpk` files.
3. **iTLS-Enso (Required)**:
   - Adds OS-level support for TLS 1.2 and TLS 1.3 with updated root certificates. Kick and its CDNs strictly reject connections without modern TLS.
4. **Recommended kernel plugins**:
   - `fd_fix.skprx`: Prevents file descriptor crashes when suspending/resuming apps.
   - `kubridge.skprx`: Kernel bridge used by media applications.

---

### Installation

1. Open **Settings > HENkaku Settings** and ensure **Enable Unsafe Homebrew** is checked, and connect your console to Wi-Fi.
2. Transfer `Kick.vpk` to `ux0:` (or `ux0:data/`) via **VitaShell** (USB or FTP).
3. In **VitaShell**, select `Kick.vpk`, press **Cross (✕)** to install, and confirm extended permissions if prompted.
4. Open the **Kick** bubble from the LiveArea.

---

### Development and Build Requirements

- **System tools**: CMake (3.20+), Make or Ninja, Python 3, Git.
- **VitaSDK**: `arm-vita-eabi-gcc` cross-compiler toolchain and libraries (`vita2d`, `libcurl`, `mbedtls`, `jansson`, `freetype`, `libpng`, `libjpeg-turbo`, `zlib`).

---

### Build Instructions

```bash
export VITASDK=/path/to/vitasdk
export PATH=$VITASDK/bin:$PATH
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build -- -j$(nproc)
```

`Kick.vpk` will be generated in the `build/` directory.

---

### Application Features

#### Direct Access with and without Account (Viewer Mode)
- **Instant startup**: Launches directly into the main feed without blocking login prompts.
- **Account-free browsing**: Browse live streams, search channels, and watch live broadcasts and VODs in Viewer Mode.
- **Optional QR Device Flow login**: Link your account anytime from *Following* or *Settings* via QR code or `kick.com/tv/login`.
- **Language selector on login**: Integrated language switcher directly in the login screen.

#### Multi-Language Support and Font Rendering
- **16 supported languages** (default: **English**), listed alphabetically in each language's own script for easy identification:
  - `Bahasa Indonesia`, `Deutsch`, `English`, `Español`, `Français`, `Italiano`, `Português`, `Русский`, `العربية`, `اردو`, `हिन्दी`, `বাংলা`, `简体中文`, `繁體中文`, `日本語`, `한국어`.
- **Complete glyph coverage (no missing-character boxes)**: Bundles DejaVu Sans (`font.ttf`), Noto Emoji (`emoji.ttf`), and lazy-loaded Noto fallback fonts (`font_arabic.ttf`, `font_deva.ttf`, `font_bengali.ttf`, `font_cjk.ttc`) with FreeType coverage detection and contextual Arabic/Urdu RTL shaping.

#### Playback and Qualities
- Native hardware-accelerated decoding for live streams and VODs (`HD`, `360p` default, `240p`, `144p`).
- Non-blocking quality selector inside the presentation loop.
- Dynamic HLS buffer (32 MB, 24 segments) and 66 ms cadence tolerance window.

#### VODs Optimized up to 48 Hours
- Supports VODs up to `47h:59m:59s` with protective limit checks.
- Instant quality switching preserving exact playback timestamp.
- Touch scrubber with *Release on Touch Up* and 10-second D-Pad seeking.

#### Navigation and Sections
- **Live**, **Following**, **Settings**, **Global Search** (Square button or top bar), and **Channel Profile** (Live status + paginated VODs).
- Visual PlayStation Vita button icons (`✕`, `◯`, `△`, `□`, `L`, `R`, `START`, `SELECT`) across the UI.

---

### Controls

#### Physical Buttons

| Button | Menus & Lists | Video Player |
| :--- | :--- | :--- |
| **D-Pad / Left Stick** | Navigate items and cards | Seek +/- 10 seconds (VODs) |
| **L / R Triggers** | Switch bottom tabs (Live, Following, Settings) | — |
| **Cross (✕)** | Select / Open stream or channel | Pause / Resume playback |
| **Circle (◯)** | Exit search / Back / Cancel dialogs | Exit player (`[◯] Exit`) |
| **Triangle (△)** | Refresh feed / Generate new QR code (login) | Open quality selector (HD, 360p, 240p, 144p) |
| **Square (□)** | Global channel search | Follow / Unfollow current streamer |
| **START** | QR Sign In (in Following tab) | Pause / Resume playback |
| **SELECT** | Open "My channel" | Reload stream (live or current VOD position) |

#### Touch Screen
- Direct tap on streams, settings rows, search bar, "My channel" button, bottom tabs, and player HUD controls (Pause/Resume, Reload, Back, Follow, Quality, and VOD Scrubber).

---

### Performance Considerations and Project Scope

- **Live Chat Excluded**: Real-time Pusher WebSockets (`wss://`), high-frequency JSON parsing, and FreeType chat rendering would compete with the HLS network thread and hardware video decoder on PS Vita's Cortex-A9 / 512 MB RAM, causing stuttering and audio desync.
- **Clips Excluded**: Kick clips are served only at source quality (often 1080p60), exceeding `SceVideodec`'s optimal ~540p ceiling, whereas live streams and VODs provide adaptive transcodes (`HD`, `360p`, `240p`, `144p`).

---

### Legal Notice and Trademarks

- **Kick** and the Kick logo are registered trademarks of Kick Streaming Pty Ltd.
- **PlayStation**, **PlayStation Vita**, **PS Vita**, and **PS TV** are registered trademarks of Sony Interactive Entertainment Inc.
- **Disclaimer**: Independent open-source project for educational and hardware preservation purposes; not affiliated with or endorsed by Kick Streaming Pty Ltd or Sony Interactive Entertainment Inc.

---

### License and Third-Party Credits

- **Source code**: Licensed under **GNU General Public License v3 (GPLv3)** — see [LICENSE](LICENSE).
- **Third-party notices**: See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) (vita2d, FFmpeg, Jansson, libwebp, FreeType, DejaVu Fonts, Noto Fonts, etc.).

</details>

---

<a id="español"></a>
<details>
<summary><h2>🇪🇸 Español</h2></summary>

**Cliente nativo no oficial de Kick para las consolas PlayStation Vita y PlayStation TV**, desarrollado desde cero en lenguaje C haciendo uso del toolchain de desarrollo VitaSDK.

- **Creador del proyecto**: Benjamin Duarte
- **Sitio web**: [https://benjaminduarte.lat/](https://benjaminduarte.lat/)

El proyecto implementa un reproductor de transmisiones de alto rendimiento con decodificación de video acelerada por hardware nativo (`SceAvcdec`), integración con la API de Kick mediante el estándar Device Flow (vinculación por código QR), navegación adaptada tanto a mandos físicos como a pantalla táctil, soporte completo para 16 idiomas (inglés por defecto), y optimización integral del bus de memoria y la GPU de la consola.

---

### Tabla de Contenidos

1. [Requisitos de Instalación en la Consola](#requisitos-de-instalación-del-cliente-en-la-consola-playstation-vita--ps-tv)
2. [Instalación](#instalación)
3. [Requisitos de Compilación](#requisitos-de-desarrollo-y-compilación)
4. [Instrucciones de Compilación](#instrucciones-de-compilación)
5. [Características de la Aplicación](#características-de-la-aplicación)
   - [Acceso Directo y Modo Espectador](#acceso-directo-con-y-sin-cuenta-modo-espectador)
   - [Soporte Multi-idioma y Fuentes](#soporte-multi-idioma-y-renderizado-de-fuentes)
   - [Reproducción y Calidades](#reproducción-y-calidades)
   - [Optimizaciones para VODs hasta 48 horas](#grabaciones-vods-optimizadas-hasta-48-horas)
   - [Navegación e Interfaz](#navegación-y-secciones)
6. [Controles](#controles)
   - [Botones Físicos](#botones-físicos)
   - [Pantalla Táctil](#pantalla-táctil)
7. [Consideraciones de Rendimiento y Alcance](#consideraciones-de-rendimiento-y-alcance-del-proyecto)
8. [Aviso Legal y Marcas Registradas](#aviso-legal-y-marcas-registradas)
9. [Licencia y Créditos](#licencia-y-créditos-a-terceros)

---

### Requisitos de Instalación del cliente en la consola (PlayStation Vita / PS TV)

1. **Consola liberada**:
   - Firmware compatible (3.60 o 3.65 recomendado) con HENkaku / Enso instalado.
   - Opción **"Activar homebrew no seguro"** (*Enable Unsafe Homebrew*) habilitada en `Ajustes > Ajustes de HENkaku`.
2. **VitaShell**:
   - Administrador de archivos esencial para transferir paquetes mediante USB o FTP e instalar el archivo `.vpk`.
3. **iTLS-Enso (Imprescindible)**:
   - Añade soporte a nivel de sistema operativo para los protocolos TLS 1.2 y TLS 1.3 con certificados raíz modernos actualizados. Kick y sus redes de distribución de contenido (CDN) rechazan estrictamente conexiones que no utilicen TLS moderno.
4. **Plugins de kernel recomendados**:
   - `fd_fix.skprx`: Corrige errores y caídas en los descriptores de archivos al suspender o reanudar aplicaciones.
   - `kubridge.skprx`: Facilita la interoperabilidad y puente de funciones de kernel requeridas por aplicaciones multimedia.

---

### Instalación

1. Abre **Ajustes > Ajustes de HENkaku**, asegúrate de marcar **"Activar homebrew no seguro"** y conecta la consola a una red Wi-Fi.
2. Transfiere `Kick.vpk` a `ux0:` (o `ux0:data/`) mediante **VitaShell** (USB o FTP).
3. En **VitaShell**, selecciona `Kick.vpk`, presiona **Cruz (✕)** para instalar y confirma los permisos extendidos si aparecen.
4. Abre la burbuja de **Kick** desde el LiveArea.

---

### Requisitos de desarrollo y compilación

- **Herramientas del sistema**: CMake (3.20+), Make o Ninja, Python 3, Git.
- **Toolchain y dependencias de VitaSDK**: `arm-vita-eabi-gcc` y bibliotecas `vita2d`, `libcurl`, `mbedtls`, `jansson`, `freetype`, `libpng`, `libjpeg-turbo`, `zlib`.

---

### Instrucciones de compilación

```bash
export VITASDK=/ruta/a/vitasdk
export PATH=$VITASDK/bin:$PATH
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build -- -j$(nproc)
```

Al finalizar el proceso, se generará el archivo `Kick.vpk` en el directorio `build/` listo para ser transferido a la consola.

---

### Características de la aplicación

#### Acceso directo con y sin cuenta (Modo Espectador)
- **Inicio inmediato**: La aplicación arranca directamente en la pantalla principal sin verificaciones bloqueantes de sesión.
- **Uso sin cuenta**: Explora transmisiones en vivo, busca canales y reproduce directos y VODs en Modo Espectador.
- **Vinculación opcional por QR**: Vincula tu cuenta en cualquier momento desde *Siguiendo* o *Ajustes* mediante código QR o `kick.com/tv/login`.
- **Selector de idioma en login**: Selector de idioma integrado directamente en la pantalla de vinculación.

#### Soporte multi-idioma y renderizado de fuentes
- **16 idiomas soportados** (por defecto: **English**), ordenados alfabéticamente y mostrados en el idioma nativo de cada uno para identificarlos fácilmente:
  - `Bahasa Indonesia`, `Deutsch`, `English`, `Español`, `Français`, `Italiano`, `Português`, `Русский`, `العربية`, `اردو`, `हिन्दी`, `বাংলা`, `简体中文`, `繁體中文`, `日本語`, `한국어`.
- **Cobertura completa de caracteres (sin cuadrados)**: Incluye DejaVu Sans (`font.ttf`), Noto Emoji (`emoji.ttf`) y fuentes Noto bajo demanda (`font_arabic.ttf`, `font_deva.ttf`, `font_bengali.ttf`, `font_cjk.ttc`) con verificación de glifos en FreeType y conformación contextual RTL para árabe y urdú.

#### Reproducción y Calidades
- Decodificación acelerada por hardware nativo para transmisiones en directo y VODs (`HD`, `360p` predeterminada, `240p`, `144p`).
- Selector de calidad no bloqueante dentro del bucle de presentación.
- Búfer HLS dinámico (32 MB, 24 segmentos) y ventana de tolerancia de cadencia de 66 ms.

#### Grabaciones (VODs) optimizadas hasta 48 horas
- Motor HLS optimizado para grabaciones de hasta `47h:59m:59s` con protección preventiva de límite.
- Conmutación de calidad instantánea conservando el segundo exacto de reproducción.
- Barra de tiempo táctil (*Release on Touch Up*) y búsqueda rápida de 10 segundos con el D-Pad.

#### Navegación y Secciones
- **En vivo**, **Siguiendo**, **Ajustes**, **Búsqueda global** (botón Cuadrado o barra superior) y **Perfil de Canal** (estado en vivo y VODs paginados).
- Guía visual con iconos de botones reales de PlayStation Vita (`✕`, `◯`, `△`, `□`, `L`, `R`, `START`, `SELECT`).

---

### Controles

#### Botones físicos

| Botón | En Menús y Listas | En Reproductor de Video |
| :--- | :--- | :--- |
| **D-Pad / Stick Izquierdo** | Navegar entre elementos y tarjetas | Adelantar / Retroceder 10 segundos (VODs) |
| **Gatillos L / R** | Alternar pestañas inferiores (En vivo, Siguiendo, Ajustes) | — |
| **Cruz (✕)** | Seleccionar / Abrir stream o canal | Pausar / Reanudar reproducción |
| **Círculo (◯)** | Salir de búsqueda / Volver / Cancelar diálogos | Salir del reproductor (`[◯] Salir`) |
| **Triángulo (△)** | Actualizar feed / Generar nuevo código QR (en login) | Abrir selector de calidad (HD, 360p, 240p, 144p) |
| **Cuadrado (□)** | Iniciar búsqueda global de canales | Seguir / Dejar de seguir streamer actual |
| **START** | Iniciar sesión con QR (en pestaña Siguiendo) | Pausar / Reanudar reproducción |
| **SELECT** | Abrir directamente "Mi canal" | Recargar reproducción (directo o posición actual en VODs) |

#### Pantalla táctil
- Toque directo sobre transmisiones, ajustes, barra de búsqueda, botón "Mi canal", pestañas inferiores y controles HUD del reproductor (Pausar/Reanudar, Recargar, Salir, Seguir, Calidad y barra de tiempo en VODs).

---

### Consideraciones de rendimiento y alcance del proyecto

- **Exclusión del chat en vivo**: Mantener WebSockets seguros (`wss://`), parsear JSON de alta frecuencia y rasterizar texto dinámico con FreeType competiría por CPU, RAM (512 MB) y ancho de banda con el hilo HLS y el decodificador `SceAvcdec`.
- **Exclusión de clips**: Los clips de Kick solo se distribuyen en calidad original (habitualmente 1080p60), superando el techo operativo óptimo (~540p) de `SceVideodec`, mientras que directos y VODs ofrecen transcodificaciones adaptativas (`HD`, `360p`, `240p`, `144p`).

---

### Aviso Legal y Marcas Registradas

- **Kick** y el logotipo de Kick son marcas registradas de Kick Streaming Pty Ltd.
- **PlayStation**, **PlayStation Vita**, **PS Vita** y **PS TV** son marcas registradas de Sony Interactive Entertainment Inc.
- **Descargo de responsabilidad**: Desarrollo independiente de código abierto con fines educativos y de preservación de hardware; no está afiliado ni respaldado por Kick Streaming Pty Ltd ni Sony Interactive Entertainment Inc.

---

### Licencia y Créditos a Terceros

- **Código fuente del proyecto**: Distribuido bajo **GNU General Public License Version 3 (GPLv3)** — consulta [LICENSE](LICENSE).
- **Avisos de software de terceros**: Consulta [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) (vita2d, FFmpeg, Jansson, libwebp, FreeType, DejaVu Fonts, Noto Fonts, etc.).

</details>
