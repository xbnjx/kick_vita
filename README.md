# Kick Vita

[![Platform](https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=for-the-badge&logo=playstation)](https://github.com/)
[![Language](https://img.shields.io/badge/Language-C99-00599C.svg?style=for-the-badge&logo=c)](https://github.com/)
[![License](https://img.shields.io/badge/License-GPL%20v3-2ea44f.svg?style=for-the-badge)](LICENSE)
[![Toolchain](https://img.shields.io/badge/Toolchain-VitaSDK-ff69b4.svg?style=for-the-badge)](https://vitasdk.org/)
[![Firmware](https://img.shields.io/badge/Firmware-3.60%20%7C%203.65-blueviolet.svg?style=for-the-badge)](https://github.com/)

---

<details>
<summary><strong>🇺🇸 English</strong></summary>

**Unofficial native Kick client for PlayStation Vita and PlayStation TV**, written from scratch in C using the VitaSDK toolchain.

- **Project creator**: Benjamin Duarte
- **Website**: [https://benjaminduarte.lat/](https://benjaminduarte.lat/)

The project implements a high-performance stream player with native hardware-accelerated video decoding (`SceAvcdec`), Kick API integration via the standard Device Flow (QR code linking), navigation tailored for both physical controls and touchscreen, and full memory bus / GPU optimization.

<p align="center">
  <img src="https://benjaminduarte.lat/static/uploads/galeria/kick-vita-ingles.webp?v=1798639720" alt="Kick Vita Screenshot" loading="lazy">
</p>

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
   - [Exclusion of Live Chat](#en-no-chat)
   - [Exclusion of Clips](#en-no-clips)
8. [Legal Notice & Trademarks](#en-legal)
9. [License & Third-Party Credits](#en-license)

---

<a id="en-console-requirements"></a>
### Console Installation Requirements (PlayStation Vita / PS TV)

To install and run Kick on your console, the following system requirements apply:

1. **Modded console**:
   - Compatible firmware (3.60 or 3.65 recommended) with HENkaku / Enso installed.
   - **"Enable Unsafe Homebrew"** checked in `Settings > HENkaku Settings`.
2. **VitaShell**:
   - File manager required to transfer packages via USB or FTP and install the `.vpk` file.
3. **iTLS-Enso (Essential)**:
   - Adds OS-level support for TLS 1.2 and TLS 1.3 with updated root certificates. Kick and its CDNs strictly reject connections without modern TLS.
4. **Recommended kernel plugins**:
   - `fd_fix.skprx`: Fixes file descriptor issues when suspending/resuming applications.
   - `kubridge.skprx`: Provides kernel bridge interoperability required by media apps.

---

<a id="en-installation"></a>
### Installation

1. **Prepare the console**: Enable **Unsafe Homebrew** in `Settings > HENkaku Settings` and connect to a Wi-Fi network.
2. **Transfer `Kick.vpk`**: Copy `Kick.vpk` via USB or FTP in **VitaShell** to any folder you like on the console (creating a `ux0:vpk/` folder is recommended).
3. **Install**: Highlight `Kick.vpk` in **VitaShell**, press **Cross (✕)** to install, and confirm extended permissions if prompted.
4. **Launch**: Return to the **LiveArea**, tap the **Kick** bubble, and press **Start**.

---

<a id="en-build-requirements"></a>
### Build Requirements

A Linux or WSL environment with:
- **CMake** (3.20+), **Make** or **Ninja**, **Python 3**, **Git**
- **VitaSDK** (`arm-vita-eabi-gcc`) with `vita2d`, `libcurl`, `mbedtls`, `jansson`, `freetype`, `libpng`, `libjpeg-turbo`, `zlib`.

---

<a id="en-build-instructions"></a>
### Build Instructions

```bash
export VITASDK=/path/to/vitasdk
export PATH=$VITASDK/bin:$PATH
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build -- -j$(nproc)
```

This produces `Kick.vpk` inside the `build/` directory.

---

<a id="en-features"></a>
### Application Features

<a id="en-viewer-mode"></a>
#### Direct Access & Viewer Mode
- **Instant startup**: Launches straight into the main screen without blocking login prompts.
- **Account-free browsing**: Browse live streams, search channels, and watch live broadcasts and VODs in Viewer Mode.
- **Optional QR Device Flow Login**: Link your Kick account anytime from *Following* or *Settings* using a QR code / code at `kick.com/tv/login`.
- **Language switcher in login & settings**: Integrated language selector accessible directly from both the QR login screen and *Settings*.

<a id="en-playback"></a>
#### Playback & Qualities
- Native hardware-accelerated decoding (`SceAvcdec`) for live streams and VODs.
- Quality selector: **HD**, **360p** (default), **240p**, **144p** — non-blocking, keeping video playback smooth while switching.
- Expanded 32 MB / 24-slot HLS buffer with 66 ms cadence tolerance for stable FPS.
- **VODs up to 48 hours**: Supports VODs up to `47h:59m:59s` with position-preserving quality switching, ±10s D-Pad seeking, release-on-touch-up scrubber, and pause/reload HUD controls.

<a id="en-languages"></a>
#### Multi-Language & Font Support (16 Languages)
- **Default language**: **English**.
- **16 languages** in alphabetical order, each displayed in its own native script for instant recognition:
  - `Bahasa Indonesia`, `Deutsch`, `English`, `Español`, `Français`, `Italiano`, `Português`, `Русский`, `العربية`, `اردو`, `हिन्दी`, `বাংলা`, `简体中文`, `繁體中文`, `日本語`, `한국어`
- **Zero missing glyphs (no tofu/boxes)**: Bundled lazy-loaded Noto fonts (`font.ttf`, `emoji.ttf`, `font_arabic.ttf`, `font_deva.ttf`, `font_bengali.ttf`, `font_cjk.ttc`) plus contextual Arabic/Urdu shaping and RTL run rendering ensure every script renders cleanly.

<a id="en-navigation"></a>
#### Navigation & Sections
- **Live**, **Following**, **Settings**, **Global Search** (Square `□` or top search bar), **My channel** (`SELECT`), and **Channel Profile** (live status + paginated VODs).
- **PlayStation Vita button icons**: On-screen prompts using native Vita button icons (`✕`, `◯`, `△`, `□`, `L`, `R`, `START`, `SELECT`).

---

<a id="en-controls"></a>
### Controls

<a id="en-physical-buttons"></a>
#### Physical Buttons

| Button | Menus & Lists | Video Player |
| :--- | :--- | :--- |
| **D-Pad / Left Stick** | Navigate items and cards | Seek ±10 seconds (VODs) |
| **L / R Triggers** | Switch bottom tabs (Live, Following, Settings) | — |
| **Cross (✕)** | Select / Open stream or channel | Pause / Resume playback |
| **Circle (◯)** | Exit search / Back / Cancel dialogs | Exit player |
| **Triangle (△)** | Refresh feed / Generate new QR code (login) | Open quality selector (HD, 360p, 240p, 144p) |
| **Square (□)** | Open global channel search | Follow / Unfollow current streamer |
| **START** | Sign in with QR (in Following tab when logged out) | Pause / Resume playback |
| **SELECT** | Open "My channel" | Reload stream (live or current VOD timestamp) |

<a id="en-touchscreen"></a>
#### Touchscreen
- Direct tap on streams, tabs, search bar, "My channel", and settings rows.
- In the player, tap the screen for the HUD (Pause/Resume, Reload, Back, Follow/Unfollow, Quality, and release-on-touch-up VOD scrubber).

---

<a id="en-performance"></a>
### Performance & Scope Considerations

<a id="en-no-chat"></a>
#### Exclusion of Live Chat
Live chat (Pusher `wss://` + high-frequency JSON parsing + FreeType per-frame text rasterization) was excluded so 100% of CPU and memory bus bandwidth (~1.6 GB/s) stays dedicated to smooth hardware video decoding without stuttering or audio desync.

<a id="en-no-clips"></a>
#### Exclusion of Clips
Kick serves clips only at source quality (typically 1080p60), exceeding the Vita hardware decoder's ~540p optimal ceiling. Live streams and VODs provide adaptive transcodes (HD, 360p, 240p, 144p) for cool, fluid playback.

---

<a id="en-legal"></a>
### Legal Notice & Trademarks
- **Kick** and the Kick logo are trademarks of Kick Streaming Pty Ltd.
- **PlayStation / PS Vita / PS TV** are trademarks of Sony Interactive Entertainment Inc.
- Independent open-source project for educational and hardware preservation purposes; not affiliated with or endorsed by Kick or Sony.

---

<a id="en-license"></a>
### License & Third-Party Credits
- **Source code**: **GNU General Public License v3 (GPLv3)** — see [LICENSE](LICENSE).
- **Third-party notices**: See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

</details>

<details>
<summary><strong>🇪🇸 Español</strong></summary>

**Cliente nativo no oficial de Kick para PlayStation Vita y PlayStation TV**, desarrollado desde cero en lenguaje C haciendo uso del toolchain VitaSDK.

- **Creador del proyecto**: Benjamin Duarte
- **Sitio web**: [https://benjaminduarte.lat/](https://benjaminduarte.lat/)

El proyecto implementa un reproductor de transmisiones de alto rendimiento con decodificación de video acelerada por hardware nativo (`SceAvcdec`), integración con la API de Kick mediante el estándar Device Flow (vinculación por código QR), navegación adaptada tanto a mandos físicos como a pantalla táctil, y optimización integral del bus de memoria y la GPU de la consola.

<p align="center">
  <img src="https://benjaminduarte.lat/static/uploads/galeria/vita-vita-espanol.webp?v=1798639677" alt="Kick Vita Captura" loading="lazy">
</p>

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
   - [Exclusión del chat en vivo](#es-sin-chat)
   - [Exclusión de clips](#es-sin-clips)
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
   - Añade soporte a nivel de sistema operativo para TLS 1.2 y TLS 1.3 con certificados raíz modernos. Kick y sus CDN rechazan conexiones sin TLS moderno.
4. **Plugins de kernel recomendados**:
   - `fd_fix.skprx`: Corrige errores de descriptores de archivos al suspender o reanudar.
   - `kubridge.skprx`: Puente de funciones de kernel requerido por aplicaciones multimedia.

---

<a id="es-instalacion"></a>
### Instalación

1. **Preparación previa**: Activa **"Activar homebrew no seguro"** en `Ajustes > Ajustes de HENkaku` y conéctate a una red Wi-Fi.
2. **Transferencia de `Kick.vpk`**: Copia `Kick.vpk` por USB o FTP usando **VitaShell** a la carpeta que prefieras en la consola (se recomienda crear una carpeta llamada `vpk` en `ux0:`, es decir, `ux0:vpk/`).
3. **Instalación**: Selecciona `Kick.vpk` en **VitaShell**, presiona **Cruz (✕)** para instalar y confirma los permisos extendidos si se solicitan.
4. **Ejecución**: Regresa al **LiveArea**, toca la burbuja de **Kick** y pulsa **Iniciar**.

---

<a id="es-requisitos-compilacion"></a>
### Requisitos de Compilación

Entorno Linux o WSL con:
- **CMake** (3.20+), **Make** o **Ninja**, **Python 3**, **Git**
- **VitaSDK** (`arm-vita-eabi-gcc`) con `vita2d`, `libcurl`, `mbedtls`, `jansson`, `freetype`, `libpng`, `libjpeg-turbo`, `zlib`.

---

<a id="es-instrucciones-compilacion"></a>
### Instrucciones de Compilación

```bash
export VITASDK=/ruta/a/vitasdk
export PATH=$VITASDK/bin:$PATH
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build -- -j$(nproc)
```

Al finalizar se generará `Kick.vpk` dentro de la carpeta `build/`.

---

<a id="es-caracteristicas"></a>
### Características de la Aplicación

<a id="es-modo-espectador"></a>
#### Acceso Directo y Modo Espectador
- **Inicio inmediato**: Arranca directamente a la pantalla principal sin bloqueos de sesión.
- **Uso sin cuenta**: Explora transmisiones en vivo, busca canales y reproduce directos y VODs en Modo Espectador.
- **Vinculación opcional por código QR**: Vincula tu cuenta en cualquier momento desde *Siguiendo* o *Ajustes* en `kick.com/tv/login`.
- **Selector de idioma en login y ajustes**: Selector integrado tanto en la pantalla de vinculación QR como en *Ajustes*.

<a id="es-reproduccion"></a>
#### Reproducción y Calidades
- Decodificación acelerada por hardware nativo (`SceAvcdec`) para directos y VODs.
- Selector de calidades: **HD**, **360p** (predeterminada), **240p**, **144p** — no bloqueante, manteniendo la fluidez del video al cambiar resolución.
- Búfer HLS ampliado a 32 MB / 24 ranuras con tolerancia de cadencia de 66 ms para FPS estables.
- **VODs hasta 48 horas**: Soporta grabaciones de hasta `47h:59m:59s` conservando el segundo exacto al cambiar calidad, búsqueda ±10s con D-Pad, barra temporal *release on touch up* y controles de pausa/recarga en el HUD.

<a id="es-idiomas"></a>
#### Soporte Multilenguaje y Fuentes (16 Idiomas)
- **Idioma por defecto**: **English (Inglés)**.
- **16 idiomas** en orden alfabético, mostrados en su propio idioma para identificarse fácilmente:
  - `Bahasa Indonesia`, `Deutsch`, `English`, `Español`, `Français`, `Italiano`, `Português`, `Русский`, `العربية`, `اردو`, `हिन्दी`, `বাংলা`, `简体中文`, `繁體中文`, `日本語`, `한국어`
- **Cero cuadrados / caracteres faltantes**: Fuentes Noto cargadas bajo demanda (`font.ttf`, `emoji.ttf`, `font_arabic.ttf`, `font_deva.ttf`, `font_bengali.ttf`, `font_cjk.ttc`) junto con modelado contextual árabe/urdú y renderizado RTL para que todos los caracteres se vean perfectos.

<a id="es-navegacion"></a>
#### Navegación y Secciones
- **En vivo**, **Siguiendo**, **Ajustes**, **Búsqueda global** (Cuadrado `□` o barra superior), **Mi canal** (`SELECT`) y **Perfil de Canal** (estado en vivo + VODs paginados).
- **Iconos reales de PlayStation Vita**: Indicadores gráficos nativos (`✕`, `◯`, `△`, `□`, `L`, `R`, `START`, `SELECT`).

---

<a id="es-controles"></a>
### Controles

<a id="es-botones-fisicos"></a>
#### Botones Físicos

| Botón | En Menús y Listas | En Reproductor de Video |
| :--- | :--- | :--- |
| **D-Pad / Stick Izquierdo** | Navegar entre elementos y tarjetas | Adelantar / Retroceder 10 segundos (VODs) |
| **Gatillos L / R** | Alternar pestañas inferiores (En vivo, Siguiendo, Ajustes) | — |
| **Cruz (✕)** | Seleccionar / Abrir stream o canal | Pausar / Reanudar reproducción |
| **Círculo (◯)** | Salir de búsqueda / Volver / Cancelar diálogos | Salir del reproductor |
| **Triángulo (△)** | Actualizar feed / Generar nuevo código QR (en login) | Abrir selector de calidad (HD, 360p, 240p, 144p) |
| **Cuadrado (□)** | Iniciar búsqueda global de canales | Seguir / Dejar de seguir streamer actual |
| **START** | Iniciar sesión con QR (en Siguiendo sin sesión) | Pausar / Reanudar reproducción |
| **SELECT** | Abrir "Mi canal" | Recargar reproducción (directo o posición en VODs) |

<a id="es-pantalla-tactil"></a>
#### Pantalla Táctil
- Toque directo sobre streams, pestañas, barra de búsqueda, "Mi canal" y ajustes.
- En el reproductor, toca la pantalla para mostrar el HUD (Pausar/Reanudar, Recargar, Volver, Seguir/Dejar de seguir, Calidad y barra temporal *release on touch up* en VODs).

---

<a id="es-rendimiento"></a>
### Consideraciones de Rendimiento y Alcance

<a id="es-sin-chat"></a>
#### Exclusión del chat en vivo
Se excluyó el chat en vivo (WebSockets Pusher `wss://` + parseo JSON intensivo + rasterización FreeType continua) para dedicar el 100% de la CPU y el bus de memoria (~1.6 GB/s) a la decodificación nativa de video sin micro-parones ni desincronización de audio.

<a id="es-sin-clips"></a>
#### Exclusión de clips
Kick distribuye los clips únicamente en calidad origen (generalmente 1080p60), superando el techo óptimo de ~540p del decodificador por hardware de la PS Vita. Las transmisiones en vivo y los VODs ofrecen perfiles adaptativos (HD, 360p, 240p, 144p) para una reproducción fluida.

---

<a id="es-legal"></a>
### Aviso Legal y Marcas Registradas
- **Kick** y el logotipo de Kick son marcas registradas de Kick Streaming Pty Ltd.
- **PlayStation / PS Vita / PS TV** son marcas registradas de Sony Interactive Entertainment Inc.
- Proyecto independiente de código abierto con fines educativos y de preservación de hardware; no está afiliado ni respaldado por Kick ni por Sony.

---

<a id="es-licencia"></a>
### Licencia y Créditos a Terceros
- **Código fuente**: **GNU General Public License Version 3 (GPLv3)** — consulta [LICENSE](LICENSE).
- **Avisos de terceros**: Consulta [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

</details>
