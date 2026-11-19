# Kick Vita

[![Platform](https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=for-the-badge&logo=playstation)](https://github.com/)
[![Language](https://img.shields.io/badge/Language-C99-00599C.svg?style=for-the-badge&logo=c)](https://github.com/)
[![License](https://img.shields.io/badge/License-GPL%20v3-2ea44f.svg?style=for-the-badge)](LICENSE)
[![Toolchain](https://img.shields.io/badge/Toolchain-VitaSDK-ff69b4.svg?style=for-the-badge)](https://vitasdk.org/)
[![Firmware](https://img.shields.io/badge/Firmware-3.60%20%7C%203.65-blueviolet.svg?style=for-the-badge)](https://github.com/)

**Cliente nativo no oficial de Kick para las consolas PlayStation Vita y PlayStation TV**, desarrollado desde cero en lenguaje C haciendo uso del toolchain de desarrollo VitaSDK.

- **Creador del proyecto**: Benjamin Duarte
- **Sitio web**: [https://benjaminduarte.lat/](https://benjaminduarte.lat/)

El proyecto implementa un reproductor de transmisiones de alto rendimiento con decodificación de video acelerada por hardware nativo (`SceAvcdec`), integración con la API de Kick mediante el estándar Device Flow (vinculación por código QR), navegación adaptada tanto a mandos físicos como a pantalla táctil, y optimización integral del bus de memoria y la GPU de la consola.

---

## Tabla de Contenidos

1. [Requisitos de Instalación en la Consola](#requisitos-de-instalación-del-cliente-en-la-consola-playstation-vita--ps-tv)
2. [Instalación](#instalación)
3. [Requisitos de Compilación](#requisitos-de-desarrollo-y-compilación)
4. [Instrucciones de Compilación](#instrucciones-de-compilación)
5. [Características de la Aplicación](#características-de-la-aplicación)
   - [Acceso Directo y Modo Espectador](#acceso-directo-con-y-sin-cuenta-modo-espectador)
   - [Reproducción y Calidades](#reproducción-y-calidades)
   - [Optimizaciones para VODs hasta 48 horas](#grabaciones-vods-optimizadas-hasta-48-horas)
   - [Navegación e Interfaz](#navegación-y-secciones)
6. [Controles](#controles)
   - [Botones Físicos](#botones-físicos)
   - [Pantalla Táctil](#pantalla-táctil)
7. [Consideraciones de Rendimiento y Alcance](#consideraciones-de-rendimiento-y-alcance-del-proyecto)
   - [Exclusión del chat en vivo](#decisión-técnica-exclusión-del-sistema-de-chat-interactivo)
   - [Exclusión de clips](#decisión-técnica-exclusión-de-secciones-de-clips)
8. [Aviso Legal y Marcas Registradas](#aviso-legal-y-marcas-registradas)
9. [Licencia y Créditos](#licencia-y-créditos-a-terceros)

---

## Requisitos de Instalación del cliente en la consola (PlayStation Vita / PS TV)

Para instalar y ejecutar Kick en la consola, se requieren las siguientes condiciones y dependencias en el sistema:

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

## Instalación

Sigue estos pasos detallados para instalar el cliente de Kick en tu PlayStation Vita o PlayStation TV:

### Paso 1: Preparación previa
1. Enciende tu consola y abre la aplicación del sistema **Ajustes**.
2. Entra en **Ajustes de HENkaku** y asegúrate de que la casilla **"Activar homebrew no seguro"** (*Enable Unsafe Homebrew*) esté marcada. Esto es indispensable para que las aplicaciones multimedia puedan acceder a las funciones de red y aceleración de video por hardware.
3. Asegúrate de tener una conexión a internet Wi-Fi activa y configurada en la consola.

### Paso 2: Transferencia del archivo VPK a la consola
Descarga la versión más reciente del archivo `Kick.vpk` y transfiérelo a la tarjeta de memoria (`ux0:`) utilizando cualquiera de estos dos métodos en **VitaShell**:

#### Opción A: Mediante cable USB (Recomendado por velocidad)
1. Abre **VitaShell** en tu PS Vita.
2. Presiona el botón **START** para abrir los ajustes de VitaShell y verifica que en `USB device` esté seleccionada tu tarjeta principal (`Memory Card` o `sd2vita`) y en `SELECT button` esté configurado en `USB`.
3. Conecta la consola a tu ordenador mediante el cable USB.
4. Presiona el botón **SELECT** en VitaShell; la consola aparecerá en tu ordenador como una unidad de disco extraíble.
5. Copia el archivo `Kick.vpk` en la raíz de `ux0:` o dentro de una carpeta accesible (por ejemplo, `ux0:data/`).
6. Al finalizar la copia, presiona **Círculo (◯)** en la consola para desconectar de forma segura el modo USB.

#### Opción B: Mediante red local por FTP
1. Abre **VitaShell** en tu PS Vita.
2. Presiona el botón **START** y verifica que `SELECT button` esté configurado en `FTP`.
3. Presiona el botón **SELECT** para iniciar el servidor FTP. VitaShell mostrará en pantalla una dirección IP y un puerto (por ejemplo: `ftp://192.168.1.15:1337`).
4. Abre tu cliente FTP favorito en tu PC o teléfono (FileZilla, WinSCP o el explorador de archivos) e ingresa la dirección IP y el puerto indicados.
5. Navega al directorio `ux0:` (o `ux0:data/`) y transfiere el archivo `Kick.vpk`.
6. Presiona **Círculo (◯)** en la Vita para cerrar el servidor FTP.

### Paso 3: Instalación del paquete en VitaShell
1. Dentro del explorador de archivos de VitaShell, navega hasta la ruta donde copiaste el archivo (`ux0:` o `ux0:data/`).
2. Resalta el archivo `Kick.vpk` con el cursor y presiona el botón **Cruz (✕)**.
3. VitaShell te preguntará si deseas instalar el paquete: presiona **Cruz (✕)** para confirmar.
4. Si aparece una advertencia sobre permisos extendidos (*extended permissions / unsafe homebrew*), presiona **Cruz (✕)** nuevamente para autorizar la instalación.
5. Espera a que la barra de progreso complete el 100%.
6. *(Opcional)*: Una vez finalizada la instalación, puedes presionar **Triángulo (△)** sobre `Kick.vpk` y elegir **Delete** para borrar el archivo instalador y recuperar espacio en tu tarjeta de memoria.

### Paso 4: Ejecución desde el LiveArea
1. Presiona el botón físico **PlayStation** (PS) para regresar al menú principal de la consola (LiveArea).
2. Verás la nueva burbuja de **Kick** generada en la pantalla.
3. Toca la burbuja y pulsa **Iniciar** para comenzar a disfrutar de la aplicación.

---

## Requisitos de desarrollo y compilación

Para compilar el proyecto a partir del código fuente se requiere un entorno de desarrollo basado en Linux o WSL con las siguientes herramientas instaladas:

### Herramientas del sistema
- **CMake** (versión 3.20 o superior)
- **Make** o **Ninja**
- **Python 3**
- **Git**

### Toolchain y dependencias de VitaSDK
- **VitaSDK**: Toolchain de compilación cruzada `arm-vita-eabi-gcc`.
- Bibliotecas para VitaSDK (instalables mediante `vdpm` o el gestor de paquetes de VitaSDK):
  - `vita2d` (biblioteca de renderizado acelerado por GPU GXM)
  - `libcurl` (cliente de transferencia HTTP/HTTPS)
  - `libssl` y `libcrypto` (soporte criptográfico y TLS)
  - `jansson` (parseo y serialización de JSON)
  - `freetype` (renderizado tipográfico de alta definición)
  - `libpng`, `libjpeg-turbo`, `zlib` (decodificación de formatos gráficos)

---

## Instrucciones de compilación

1. Definir la variable de entorno que apunta al directorio de instalación de VitaSDK:

```bash
export VITASDK=/ruta/a/vitasdk
export PATH=$VITASDK/bin:$PATH
```

2. Configurar el proyecto con CMake utilizando el archivo toolchain de VitaSDK:

```bash
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release
```

3. Compilar el ejecutable y empaquetar el VPK:

```bash
cmake --build build -- -j$(nproc)
```

Al finalizar el proceso, se generará el archivo `Kick.vpk` en el directorio de compilación listo para ser transferido a la consola.

---

## Características de la aplicación

### Acceso directo con y sin cuenta (Modo Espectador)
- **Inicio inmediato**: La aplicación arranca de forma instantánea directo a la pantalla principal sin verificaciones bloqueantes de sesión ni pantallas forzadas de inicio de sesión.
- **Uso sin cuenta**: Permite explorar el catálogo completo de transmisiones en vivo, buscar canales y reproducir directos y grabaciones (VODs) libremente en Modo Espectador.
- **Vinculación opcional de cuenta por código QR**: En cualquier momento, el usuario puede vincular su cuenta mediante el estándar Device Flow desde la pestaña *Siguiendo* o desde *Ajustes*, generando un código QR y código alfanumérico para validar en `kick.com/tv/login`.
- **Carga transparente de sesión**: Si ya existe una sesión guardada, la aplicación la inicializa en segundo plano y sincroniza los canales seguidos de manera asíncrona sin demorar el arranque de la app.
- **Selector de idioma en login**: Selector de idioma integrado directamente en la pantalla de vinculación (Español, Inglés y Portugués).

### Reproducción y Calidades
- Decodificación acelerada por hardware nativo para transmisiones en directo y grabaciones (VODs).
- Selector de calidades optimizadas:
  - **HD**
  - **360p** (calidad predeterminada recomendada para balance óptimo de red y batería)
  - **240p**
  - **144p**
- Selector de calidad no bloqueante:
  - El menú de cambio de resolución se procesa dentro del bucle de presentación sin pausar el video de fondo ni congelar el ciclo de descarte de buffers (`render_complete`). Esto asegura que el video se mantenga reproduciéndose fluidamente a sus fotogramas por segundo originales sin desincronización de audio.
- Buffer dinámico y estabilidad de FPS:
  - Búfer de precarga HLS ampliado a 32 MB y 24 ranuras de segmentos, con política de retención estricta que impide descartar segmentos en memoria antes de ser leídos por los hilos de audio y video.
  - Ventana de tolerancia de cadencia (66 ms) que previene el descarte cíclico de cuadros ante pequeñas fluctuaciones de red, manteniendo una tasa de cuadros estable y constante a lo largo de sesiones prolongadas.
- Comportamiento diferenciado según el tipo de contenido:
  - **Transmisiones en vivo**: Reconexión limpia de la señal para sincronizar con la emisión en directo al modificar la calidad o al seguir/dejar de seguir al streamer.
  - **Grabaciones (VODs) optimizadas hasta 48 horas**:
    - **Capacidad ampliada de reproducción**: Motor HLS optimizado para indexar y decodificar transmisiones grabadas de hasta 48 horas (máximo permitido de 47h:59m:59s), incorporando reasignación dinámica de memoria para procesar decenas de miles de segmentos sin desbordamiento.
    - **Control y protección de límite del reproductor**: Si un VOD supera las 47h:59m:59s, la aplicación lo detecta preventivamente tanto desde los metadatos de la API como en la lectura del manifiesto, mostrando el mensaje *"No se puede reproducir este VOD porque supera el límite del reproductor"*, evitando bloqueos de memoria y protegiendo la estabilidad de la consola.
    - **Conmutación de calidad con preservación de posición**: Cambio de resolución instantáneo conservando el segundo exacto de reproducción (sin reiniciar a `0:00`). El decodificador por hardware (`SceAvcdec`) y el bus de audio se reinicializan limpiamente sin caídas de fotogramas ni desincronización. Seguir o dejar de seguir a un streamer durante un VOD no interrumpe el video.
    - **Navegación temporal precisa**: Barra de tiempo táctil (*Scrubber*) con tooltip flotante centrado y búsqueda rápida de 10 segundos hacia adelante o atrás mediante los botones direccionales **Izquierda** / **Derecha** del D-Pad.
    - **Búsqueda al soltar (*Release on Touch Up*)**: Al arrastrar la barra de tiempo con el dedo, el video se congela preventivamente y la posición de reproducción sólo se efectúa al levantar el dedo de la pantalla.
    - **Controles unificados en HUD**: Botones táctiles y físicos dedicados para Pausar (**START**) y Recargar stream (**SELECT**) conservando el minuto exacto de reproducción.

### Navegación y Secciones
- **En vivo**: Lista de transmisiones activas con miniaturas, categoría y número de espectadores en tiempo real.
- **Siguiendo**: Lista sincronizada de canales seguidos con indicador de estado en directo y acceso a streams o perfiles. Si no hay sesión iniciada, muestra un acceso directo con botón interactivo START para iniciar sesión con QR.
- **Ajustes**: Configuración de calidad por defecto, idioma de la interfaz (Español, Inglés, Portugués), filtro regional de contenido y gestión de cuenta de Kick. Al navegar entre opciones se muestra dinámicamente el indicador de Cruz (✕) en la opción activa, y al cerrar sesión se presenta un diálogo de confirmación interactivo con botones **SÍ (✕)** y **NO (◯)** accionables tanto por pantalla táctil como mediante los botones físicos de la consola.
- **Búsqueda global**: Accesible en todo momento mediante el botón físico Cuadrado (□) o pulsando sobre la barra de búsqueda superior, con visualización de resultados en vivo y salida rápida con Círculo (O).
- **Pestañas inferiores ergonómicas**: La barra inferior distribuye las 3 pestañas principales de manera equidistante dejando márgenes dedicados para los iconos de los gatillos **L** y **R**, evitando cualquier solapamiento visual entre la caja de selección activa y los iconos físicos.
- **Cancelación unificada de tareas**: Las pantallas de carga con spinner incorporan la indicación interactiva `"Toca para cancelar o acciona [◯]"`.
- **Barra superior táctil ampliada**: Cabecera rediseñada verticalmente más amplia y cómoda para la interacción táctil, incorporando el logotipo de Kick, buscador táctil, estado de batería y reloj, y botón directo a "Mi canal".
- **Guía visual con iconos de botones PlayStation Vita**: La interfaz incorpora indicadores gráficos con los iconos reales de los botones de la consola en cada elemento interactivo:
  - **Cuadrado (□)**: Dentro de la píldora de búsqueda superior y en el botón de Seguir / Dejar de seguir.
  - **START**: En el botón interactivo de "Iniciar sesión con QR" dentro de la pestaña Siguiendo (sin sesión) y para pausar/reanudar en el reproductor.
  - **SELECT**: Integrado en el botón verde "Mi canal" y para recargar la reproducción en el reproductor.
  - **Gatillos L y R**: En los extremos de las barras de pestañas principales y subpestañas de canales para indicar cambio rápido de sección.
  - **Cruz (✕)**: Indicador de apertura en tarjetas de transmisiones activas, botón de reproducción de directos y confirmaciones de inicio de sesión.
  - **Triángulo (△)**: En el botón de selector de calidad (`HD`, `360p`), recarga de seguidos y generación de nuevo código de vinculación.
  - **Círculo (◯)**: En los botones de retroceso, botón interactivo de Volver en la pantalla de vinculación de cuenta, salida de búsqueda y cierre del reproductor.
- **Optimización de recursos gráficos**: Iconos de botones pre-renderizados en dimensiones óptimas para la resolución de la pantalla de la consola (48x48 para botones frontales, 56x26 para gatillos y 52x30 para Start/Select), ahorrando más de 5 MB de memoria VRAM en la GPU y garantizando nitidez absoluta sin impacto en la tasa de cuadros.
- **Perfil de Canal**: Visualización de estado en vivo y catálogo paginado de grabaciones anteriores (VODs) con duración formateada.

---

## Controles

### Botones físicos

| Botón | En Menús y Listas | En Reproductor de Video |
| :--- | :--- | :--- |
| **D-Pad / Stick Izquierdo** | Navegar entre elementos y tarjetas | Adelantar / Retroceder 10 segundos (VODs) |
| **Gatillos L / R** | Alternar pestañas inferiores (En vivo, Siguiendo, Ajustes) | — |
| **Cruz (X)** | Seleccionar / Abrir stream o canal | Pausar / Reanudar reproducción |
| **Círculo (O)** | Salir de búsqueda / Volver en vinculación / Cancelar diálogos | Salir del reproductor (`[◯] Salir`) |
| **Triángulo** | Actualizar feed / Generar nuevo código QR (en login) | Abrir selector de calidad (HD, 360p, 240p, 144p) |
| **Cuadrado** | Iniciar búsqueda global de canales | Seguir / Dejar de seguir streamer actual |
| **START** | Iniciar sesión con QR (en pestaña Siguiendo sin sesión) | Pausar / Reanudar reproducción |
| **SELECT** | Abrir directamente "Mi canal" | Recargar reproducción (directo o posición actual en VODs) |

### Pantalla táctil

- **Navegación**: Toque directo sobre cualquier transmisión o ajuste. Barra inferior optimizada en tres secciones anchas (En vivo, Siguiendo, Ajustes) para pulsación táctil precisa y ergonómica.
- **Barra superior ampliada**: Toque directo en el campo de búsqueda para desplegar el teclado en pantalla, y botón táctil destacado "Mi canal" para acceder rápidamente al perfil propio.
- **Controles táctiles en reproductor (en vivo y VODs)**: Al tocar la pantalla se despliega el menú HUD con botones centrales representados por iconos limpios:
  - **Pausar / Reanudar (`▶` / `⏸` con icono START)**: Alterna la reproducción del stream o grabación.
  - **Recargar señal (`⟳` con icono SELECT)**: Reconecta el flujo (al directo en emisiones en vivo o conservando la posición exacta de reproducción en VODs).
- **Barra de tiempo interactiva en VODs (*Scrubber*)**: Al deslizar la barra de tiempo táctil, la reproducción se congela preventivamente y la posición **no cambia hasta soltar el dedo** (*release on touch up*), con un tooltip flotante centrado que muestra el minutero en tiempo real.
- **Barra superior del reproductor**: Botones táctiles para volver (`✕`), alternar estado de seguimiento (`Seguir` / `Siguiendo`) y abrir el selector de resolución (`⚙`).

---

## Consideraciones de rendimiento y alcance del proyecto

Se recomienda no añadir más funciones a las existentes en esta versión para preservar la estabilidad del sistema.

### Decisión técnica: exclusión del sistema de chat interactivo
Durante el desarrollo se evaluó e integró de forma experimental el chat en vivo; sin embargo, se determinó su exclusión definitiva para garantizar la estabilidad absoluta de la aplicación debido a las limitaciones arquitectónicas de la PlayStation Vita:

1. **Sobrecarga de cifrado SSL/TLS y WebSockets (Pusher)**:
   - Kick utiliza WebSockets seguros (`wss://`) basados en el protocolo Pusher. Mantener un socket bidireccional continuo con tráfico entrante constante compite directamente por ciclos de CPU y ancho de banda del adaptador Wi-Fi con el hilo de red HLS, el cual ya trabaja a máxima exigencia transfiriendo fragmentos de video y audio.
2. **Parseo intensivo de JSON y fragmentación de memoria**:
   - En canales activos, Kick transmite entre 15 y 60 eventos por segundo. Cada mensaje llega como un objeto JSON extenso con metadatos de usuario, roles, menciones y enlaces a insignias/emotes.
   - El deserializado recurrente en C (`jansson`) y los ciclos sucesivos de reserva y liberación de memoria (`malloc`/`free`) saturan los núcleos del procesador ARM Cortex-A9 (333–444 MHz) y fragmentan la memoria RAM de la consola (512 MB), produciendo micro-parones (*stuttering*), retrasos en el ciclo de descarte de buffers y desincronización de audio con el decodificador por hardware (`SceAvcdec`).
3. **Saturación en el renderizado tipográfico (FreeType)**:
   - El renderizado de fuentes en la consola rasteriza texto vectorial mediante FreeType directamente en la CPU. Dibujar decenas de nombres de usuario con colores dinámicos, textos con saltos de línea y desplazamiento vertical continuo a 30/60 fps consume los milisegundos de tiempo de cuadro que la GPU y el motor de video necesitan para presentar los fotogramas de forma fluida.

Prescindir del chat permite consagrar el 100% de la potencia y el ancho de banda del bus de memoria (~1.6 GB/s) a la decodificación nativa de video, permitiendo transmisiones estables y sin congelamientos incluso durante sesiones prolongadas.

### Decisión técnica: exclusión de secciones de clips
Se tomó la decisión técnica de remover las secciones y reproducción de clips, soportando exclusivamente transmisiones en vivo y grabaciones (VODs).

La plataforma Kick no ofrece configuraciones adaptativas ni manifiestos con resolución variable para los clips: estos se distribuyen únicamente en calidad máxima/original (generalmente 1080p a 60 fps con altos bitrates). La arquitectura de decodificación por hardware de la PlayStation Vita (`SceVideodec` acoplado al SoC Cortex-A9) cuenta con un techo operativo óptimo en torno a 540p. Intentar decodificar flujos directos en 1080p sobrecarga el ancho de banda del bus de memoria y colapsa los hilos de decodificación, provocando congelamientos y ahogamientos severos en el procesador de la consola. 

Por el contrario, las emisiones en vivo y los VODs cuentan con perfiles de transcodificación escalables (HD, 360p, 240p, 144p), lo cual permite una reproducción perfectamente fluida, fría y eficiente.

### Estado final del proyecto
En el estado actual, el consumo de recursos se encuentra balanceado: la reproducción de transmisiones y la navegación por la interfaz son fluidas y estables sin necesidad de recurrir a overclocking. Incrementar el número de peticiones al servidor o añadir subsistemas en segundo plano sobrecargaría innecesariamente la CPU. El proyecto se considera completo, estable y plenamente funcional como cliente nativo.

---

## Aviso Legal y Marcas Registradas

- **Kick**: "Kick" y el logotipo de Kick son marcas registradas de Kick Streaming Pty Ltd.
- **PlayStation / PS Vita / PS TV**: "PlayStation", "PlayStation Vita", "PS Vita" y "PS TV" son marcas registradas de Sony Interactive Entertainment Inc.
- **Descargo de responsabilidad**: Este proyecto es un desarrollo independiente de código abierto con fines educativos y de preservación de hardware. No está afiliado, respaldado, asociado ni patrocinado por Kick Streaming Pty Ltd, Sony Interactive Entertainment Inc., ni por ninguna de sus filiales. El software no distribuye ni almacena ningún contenido audiovisual protegido por derechos de autor.

---

## Licencia y Créditos a Terceros

- **Código fuente del proyecto**: Distribuido bajo la licencia **GNU General Public License Version 3 (GPLv3)**. Consulta el archivo [LICENSE](LICENSE) para más detalles.
- **Avisos de software de terceros**: Para consultar las licencias, autores originales y avisos de copyright de todas las bibliotecas utilizadas (vita2d, FFmpeg, Jansson, libwebp, FreeType, DejaVu Fonts, etc.), consulta el archivo [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
