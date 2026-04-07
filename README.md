# 🌱 Fotobiorreactor Inteligente para Cultivo de Spirulina (ESP32 + IoT + IA Ready)

## 📌 Descripción del Proyecto

Este proyecto consiste en el diseño e implementación de un **fotobiorreactor a escala de laboratorio** utilizando un microcontrolador ESP32.

El sistema permite **monitorear y controlar variables críticas** para el crecimiento de microalgas (Spirulina), integrando sensores, actuadores y comunicación IoT.

Además, el sistema genera **datos estructurados en series temporales**, preparados para futuros modelos de Inteligencia Artificial (IA), como redes neuronales recurrentes (RNN).

---

## 🎯 Objetivos

* Monitorear variables ambientales en tiempo real
* Automatizar el control del sistema (luz y bomba)
* Visualizar datos en un dashboard web
* Enviar datos a Google Sheets (IoT)
* Generar datos listos para entrenamiento de modelos de IA

---

## ⚙️ Tecnologías Utilizadas

* ESP32 (WiFi integrado)
* Arduino Framework
* HTML, CSS, JavaScript (Dashboard Web)
* Chart.js (gráficas en tiempo real)
* Google Apps Script (almacenamiento en la nube)

---

## 🔌 Componentes de Hardware

| Componente         | Función               |
| ------------------ | --------------------- |
| ESP32              | Control principal     |
| DS18B20            | Sensor de temperatura |
| LDR                | Sensor de luz         |
| Sensor de turbidez | Medición de biomasa   |
| Relé               | Control de foco       |
| Relé               | Control de bomba      |

---

## 📊 Variables Monitoreadas

* 🌡️ Temperatura (°C)
* 💡 Luz (valor analógico)
* 🌊 Turbidez (proxy de biomasa)
* 🔄 Estado de bomba (ON/OFF)
* 💡 Estado de foco (ON/OFF)
* 📈 Estado de crecimiento:

  * Óptimo
  * Mejorable
  * Malo

---

## 🤖 Lógica de Control

### Iluminación (Foco)

* Se enciende si:

  * Temperatura < 26°C
  * O baja iluminación
* Se apaga si:

  * Temperatura > 32°C
  * O luz suficiente
* ⚠️ Sin parpadeo (control estable)

### Bomba

* Funcionamiento cíclico:

  * 15 min encendida
  * 25 min apagada

---

## 🌐 Dashboard Web

El sistema incluye una interfaz web accesible desde el navegador:

* Visualización en tiempo real
* Gráfica de temperatura
* Indicador visual de turbidez (verde, amarillo, rojo)
* Control manual:

  * Encendido/apagado de bomba
  * Encendido/apagado de foco
  * Modo automático

---

## ☁️ Integración IoT (Google Sheets)

Los datos se envían automáticamente cada 5 minutos a Google Sheets con la siguiente estructura:

| Día | Hora | Temperatura | Turbidez | Luz | Bomba | Foco | Estado de crecimiento |

Esto permite:

* Análisis histórico
* Entrenamiento de modelos de IA
* Visualización externa

---

## 📡 Configuración WiFi

```cpp
const char* ssid = "TU_WIFI";
const char* password = "TU_PASSWORD";
```

---

## 🔗 Endpoint Google Sheets

El sistema envía datos a:

```
https://script.google.com/macros/s/TU_SCRIPT_ID/exec
```

---

## ▶️ Cómo Ejecutar el Proyecto

1. Conectar sensores y actuadores al ESP32
2. Cargar el código en Arduino IDE
3. Configurar WiFi y URL de Google Sheets
4. Abrir el monitor serial
5. Acceder al dashboard desde el navegador usando la IP del ESP32

---

## 📈 Frecuencia de Muestreo

* Dashboard: cada 3 segundos
* Envío a la nube: cada 5 minutos

---

## 🧠 Preparación para IA

El sistema genera datos en formato de series de tiempo que permiten:

* Predicción de crecimiento de microalgas
* Optimización de condiciones ambientales
* Implementación futura de modelos RNN o FEM-RNN

---

## 🎥 Evidencia

El proyecto incluye:

* Monitoreo en tiempo real
* Activación automática de actuadores
* Dashboard web
* Registro de datos en la nube

---

## 👩‍💻 Autor

Proyecto desarrollado por:
**Miriam Becerril**
** Saul Mejía **

---

## 📌 Notas

* El sensor de pH fue omitido según indicaciones del proyecto
* El sistema está optimizado para evitar sobrecarga del ESP32
* Diseño enfocado en estabilidad y escalabilidad

---
