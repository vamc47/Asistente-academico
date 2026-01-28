📟 Asistente Académico Físico (ESP32 + Python)
🧠 Descripción general

Este proyecto implementa un asistente académico físico basado en ESP32, con una pantalla LCD 16x2, keypad 4x4 y un backend en Python que corre 24/7.
Su propósito es reducir la carga mental asociada a revisar constantemente plataformas académicas (como Microsoft Teams), mostrando solo el estado académico general, de forma discreta y permanente.

El sistema no reemplaza las plataformas académicas ni muestra contenido largo.
Funciona como un avisador físico pasivo, pensado para uso diario real.

🎯 Objetivo del proyecto

Evitar que se pasen tareas o avisos importantes

Mostrar el estado académico de forma clara y resumida

Eliminar la dependencia del celular

Mantener un sistema simple, estable y siempre disponible

Automatizar la decisión (urgente / pendiente / todo al día), no solo la captura de datos

🧩 Arquitectura del sistema
Plataforma académica / correo
        ↓
Python (backend 24/7)
        ↓ HTTP (JSON)
ESP32
        ↓
LCD 16x2 + Keypad + Pulsador

Backend (Python)

Corre de forma continua (PC o Raspberry Pi)

Analiza tareas y avisos

Determina el estado académico (NORMAL, URGENTE, etc.)

Envía información resumida al ESP32 mediante HTTP

Tolera que el ESP32 esté apagado o desconectado

Dispositivo físico (ESP32)

Mantiene conexión WiFi activa

Expone un endpoint HTTP para recibir el estado

Muestra información corta en el LCD

Permite navegación básica mediante keypad

Controla la pantalla mediante un pulsador dedicado

📟 Interfaz de usuario (UX)
Pantallas

MENÚ: muestra estado general

LISTA: muestra tareas resumidas

Controles

5 → entrar a la lista

2 → avanzar

8 → retroceder

* → volver al menú

📌 Se descartó el scroll y la lectura de texto largo por razones de usabilidad en LCD 16x2.

🔘 Control de pantalla

El ESP32 permanece encendido 24/7

La pantalla inicia apagada

Un pulsador permite:

encender el backlight

apagarlo nuevamente (toggle)

El sistema sigue recibiendo información aunque la pantalla esté apagada

Esta decisión evita problemas de deep sleep y garantiza que no se pierdan notificaciones.

⚙️ Tecnologías utilizadas

ESP32

Python

LCD 16x2 I2C (PCF8574)

Keypad 4x4

HTTP + JSON

ArduinoJson

WiFi (ESP32)

📌 Decisiones técnicas importantes
❌ Descartado

Deep sleep del ESP32

Triggers directos de Microsoft Teams

Scraping web

Mostrar contenido largo en pantalla

✅ Adoptado

ESP32 siempre encendido

Pantalla controlada por backlight

Python como cerebro del sistema

Comunicación simple y robusta por HTTP

Diseño tolerante a desconexiones e IP dinámica

📍 Estado actual del proyecto
Implementado

Comunicación Python ↔ ESP32

Menú y navegación con keypad

Control de pantalla por pulsador

Manejo correcto de desconexiones

Arquitectura estable y funcional

Pendiente / Futuro

LED avisador de urgencia

Apagado automático de pantalla por tiempo

Integración con IA para apoyo académico

Historial local

Documentación adicional

🧠 Filosofía del proyecto

Priorizar estabilidad sobre complejidad

Diseñar para uso diario real

Evitar soluciones frágiles o dependientes del celular

Mantener una arquitectura clara y mantenible

Separar responsabilidades:
Python decide, el ESP32 muestra

🚀 Conclusión

Este proyecto demuestra cómo un dispositivo físico simple puede mejorar la organización académica sin invadir la atención del usuario.
Está pensado para crecer, pero parte de una base sólida, realista y funcional.
