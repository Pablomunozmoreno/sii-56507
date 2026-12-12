# Sistemas Informáticos Industriales

![UPM](https://img.shields.io/badge/UPM-ETSIDI-red)
![Curso](https://img.shields.io/badge/Curso-2026--2027-blue)
![Lenguaje](https://img.shields.io/badge/C-Programming-00599C?logo=c)
![Linux](https://img.shields.io/badge/Linux-Ubuntu-E95420?logo=ubuntu)
![Git](https://img.shields.io/badge/Git-Version%20Control-F05032?logo=git)

Material docente de la asignatura **Sistemas Informáticos Industriales** de la **Escuela Técnica Superior de Ingeniería y Diseño Industrial (ETSIDI)** de la **Universidad Politécnica de Madrid (UPM)**.

---


## 📖 Descripción

# Sistemas Informáticos Industriales

**Asignatura:** Sistemas Informáticos Industriales
**Autor:** Pablo Muñoz Moreno

Este repositorio contiene el código de un juego de tenis interactivo en modo local para dos jugadores, desarrollado en C++ con las bibliotecas gráficas OpenGL y GLUT. El proyecto se desarrolla de forma incremental a lo largo de las prácticas de la asignatura, trabajando con el sistema operativo Linux, la compilación con CMake/Make, el control de versiones con Git y la comunicación entre procesos.

## Práctica 1: Entorno de desarrollo bajo Linux

- Familiarización con Linux y sus comandos básicos.
- Uso de Git (control de versiones), CMake (configuración de la compilación) y Make (compilación).
- Movimiento de las raquetas y de la esfera, haciendo el juego interactivo.
- Controles: raqueta izquierda con `w` / `s` (en la práctica 3 pasa a controlarla el bot), raqueta derecha con `o` / `l`.

## Práctica 2: Comunicación mediante tuberías con nombre (FIFO)

- Nuevo programa **logger**, que crea la tubería con nombre (`mkfifo`), la abre en modo lectura y muestra por pantalla los datos recibidos. Al terminar, la cierra y la destruye (`close` y `unlink`).
- El juego **tenis** abre la tubería en modo escritura (en `Init()` de `Mundo`) y envía al logger el jugador y su puntuación total cada vez que se marca un punto (en `OnTimer()`). La tubería se cierra en el destructor de `Mundo`.
- Tanto `tenis` como `logger` terminan cuando un jugador alcanza 3 puntos.
- Se ha añadido el ejecutable `logger` en el `CMakeLists.txt`.

### Compilación y ejecución

    mkdir build && cd build
    cmake ..
    make

Primero se debe ejecutar el logger y, en otra terminal, el juego:

    ./logger
    ./tenis

### Ejemplo de salida del logger

    Jugador 1 marca 1 punto, lleva un total de 1 puntos.
    Jugador 2 marca 1 punto, lleva un total de 1 puntos.
    Jugador 2 marca 1 punto, lleva un total de 2 puntos.


## Práctica 3: Comunicación mediante ficheros proyectados en memoria

- Nuevo programa **bot**, que controla automáticamente la raqueta izquierda.
- El **tenis** crea el fichero `datos` y lo proyecta en memoria (`open`, `ftruncate`, `mmap`) con la estructura `DatosMemCompartida` (esfera, raqueta1 y acción).
- En cada `OnTimer()` el tenis actualiza esos datos y aplica la acción decidida por el bot (arriba, abajo o nada).
- El bot lee la posición de la pelota y la raqueta cada 25 ms y decide la acción.
- Se ha añadido el ejecutable `bot` en el `CMakeLists.txt`.

### Ejecución

Los tres programas se ejecutan desde la carpeta `build`, cada uno en su terminal y en este orden:

    ./logger
    ./tenis
    ./bot

La raqueta izquierda la controla el bot y la derecha el jugador con `o` / `l`.

## Práctica 4: Concurrencia (cliente y servidor)

- El programa `tenis` se divide en dos: **servidor** (`servidor.cpp`, `MundoServidor`) y **cliente** (`cliente.cpp`, `MundoCliente`).
- El **servidor** lleva la física y los puntos. En cada `OnTimer()` envía las coordenadas de la pelota y las raquetas al cliente por la FIFO `fifo_coord` (`sprintf` y `write`). Un **hilo** (`pthread`) lee las teclas que llegan por la FIFO `fifo_teclas`. Sigue comunicado con el `logger` por la FIFO `tuberia`.
- El **cliente** lee las coordenadas (`read` y `sscanf`) y dibuja el juego. Envía las teclas pulsadas al servidor por `fifo_teclas`. Sigue comunicado con el `bot` por el fichero proyectado en memoria `datos`.
- El `CMakeLists.txt` genera los ejecutables `servidor`, `cliente`, `logger` y `bot`, y enlaza la biblioteca `pthread` en el servidor.
- Orden de ejecución, cada uno en su terminal y desde `build`: `./logger`, `./servidor`, `./cliente` y `./bot`.
- La partida termina cuando un jugador alcanza 3 puntos.


## Práctica 5: comunicación por sockets

Se sustituyen las FIFOs entre `servidor` y `cliente` por sockets TCP (clase `Socket`, copiada de `external/` a `include/` y `src/`).

* **Servidor** (`MundoServidor`): hace `InitServer` en 127.0.0.1:12345. Un hilo (`GestionaConexiones`) acepta clientes en bucle, recibe el nombre de cada uno y lo guarda junto a su socket en los vectores `conexiones` y `nombres`. Por cada cliente crea un hilo `RecibeComandosJugador(indice)`. Admite 2 clientes y la partida avanza cuando están los dos. En `OnTimer()` envía las coordenadas a todos los clientes. El cliente 1 controla la raqueta izquierda (`w` / `s`) y el cliente 2 la derecha (`o` / `l`).
* **Cliente** (`MundoCliente`): pide el nombre por teclado, se conecta a 127.0.0.1:12345 y lo envía. En `OnTimer()` recibe las coordenadas y en `OnKeyboardDown()` envía las teclas.
* `logger` (FIFO con el servidor) y `bot` (memoria compartida con el cliente) siguen funcionando igual.

Orden de ejecución, cada uno en una terminal distinta y desde `build`: `./logger`, `./servidor`, `./cliente`, `./bot` y un segundo `./cliente`.


---

## 📚 Wiki

La documentación detallada de cada una de las prácticas se encuentra en la Wiki del repositorio.

➡️ **Acceso a la Wiki:**  
https://github.com/raquelcedazo/sistemas-informaticos-industriales/wiki

---

## 🎓 Profesorado

Asignatura impartida por el **Departamento de Ingeniería Eléctrica, Electrónica, Automática y Física Aplicada** de la **Universidad Politécnica de Madrid**:

- **Raquel Cedazo** *(coordinadora de las prácticas)*
- **David Álvarez**
- **Imanol Izcara**

---

## 🤝 Contribuciones

Este repositorio tiene finalidad exclusivamente docente.

Si detectas algún error o tienes alguna sugerencia de mejora, puedes comunicarlo al profesorado de la asignatura.

