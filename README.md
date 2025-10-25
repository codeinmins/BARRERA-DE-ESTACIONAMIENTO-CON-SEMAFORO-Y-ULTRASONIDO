# 🚦 BARRERA DE ESTACIONAMIENTO CON SEMÁFORO Y ULTRASONIDO — Arduino + Tinkercad

Este proyecto muestra la simulación de una **barrera automática de estacionamiento** construida en **Tinkercad** y programada en **Arduino UNO**.  
El sistema usa un **sensor ultrasónico (HC-SR04)** para detectar la presencia de un vehículo o persona, gestiona un **semáforo (rojo/amarillo/verde)** y controla una **barrera con servo** que se abre y cierra de forma automática según la distancia medida.

---

## 🧠 Descripción del proyecto

La lógica implementa un flujo claro:

1. **Reposo:** semáforo en **rojo**, barrera **cerrada**.  
2. **Detección a ≤ THRESHOLD_CM:** enciende **amarillo** durante `YELLOW_MS`.  
3. Si la presencia continúa, cambia a **verde**, **abre** la barrera (servo), y permanece abierta mientras haya objeto.  
4. Cuando el área queda libre, espera estabilidad `CLEAR_MS`, **cierra** la barrera y vuelve a **rojo**.

Parámetros ajustables en el sketch:
- `THRESHOLD_CM` (distancia de detección, por defecto **30 cm**)  
- `YELLOW_MS` (tiempo de precaución en amarillo, por defecto **2000 ms**)  
- `CLEAR_MS` (tiempo de zona despejada antes de cerrar, por defecto **1000 ms**)  
- `SERVO_CLOSED_DEG` / `SERVO_OPEN_DEG` (ángulos del servo para cerrado/abierto, **0°/90°** por defecto)

---

## ⚙️ Componentes utilizados

- 1 × Arduino UNO  
- 1 × **HC-SR04** (sensor ultrasónico)  
- 1 × **Servo** (SG90 o similar)  
- 3 × LEDs (rojo, amarillo, verde)  
- 3 × Resistencias **220 Ω** (o 330 Ω) para los LEDs  
- 1 × Protoboard  
- Cables de conexión (jumpers)

---

## 🧩 Archivos del proyecto

- `sketch.ino` → Código principal del proyecto  
- `/images/schema.png` → Imagen del circuito simulado  
- `README.md` → Documentación del proyecto  

---

## 📸 Circuito en Tinkercad

![Circuito en Tinkercad](images/schema.png)

---

## 🚀 Cómo probar el proyecto

1. Descarga este repositorio.  
2. Abre el archivo `sketch.ino` en el **Arduino IDE**.  
3. Conecta tu **Arduino UNO** y sube el programa.  
4. Verifica el cableado:
   - **HC-SR04:** `TRIG → D8`, `ECHO → D9`, VCC (5 V), GND.  
   - **Semáforo (LEDs):** Rojo → **D12**, Amarillo → **D11**, Verde → **D10** (cada uno con resistencia a GND).  
   - **Servo:** Señal → **D3**, VCC (5 V), GND (compartido).  
5. Observa el comportamiento: al detectar presencia a **≤ THRESHOLD_CM**, el sistema pasa por **amarillo**, luego **verde** y **abre** la barrera; cuando el área queda libre y estable, **cierra** y vuelve a **rojo**.

---

## 🎥 Redes sociales

Sigue el desarrollo y las demostraciones de este y otros proyectos:

- 📱 **TikTok:** [code.in.mins](https://www.tiktok.com/@code.in.mins)  
- ▶️ **YouTube:** [code-in-mins](https://youtube.com/@code-in-mins)

---

## 🧾 Licencia

Este proyecto está disponible bajo la licencia **MIT**.  
Puedes usarlo, modificarlo y compartirlo con fines educativos o personales, citando al autor.

---

## 👨‍💻 Autor

Proyecto desarrollado por **Code in mins**  
> Experimentos, simulaciones y prototipos para aprender electrónica y robótica de forma práctica.