# Monitoreo de luminosidad con panel web local

Proyecto 100 % virtual que lee un sensor de luminosidad con un ESP32, clasifica el nivel de luz en tres estados (**Oscuro**, **Medio** y **Brillante**) y muestra las lecturas por el monitor serial y, cuando la red lo permite, en una página web local.

El proyecto se desarrolla y simula sin componentes físicos, usando **Visual Studio Code**, **PlatformIO** y **Wokwi**.

## Integrantes

- Alexander Faustino Quispe
- Mijael Lino


**Docente:** César Castellares Torres
**Curso:** Tecnologias Emergentes

## Diagrama del sistema

```mermaid
flowchart LR
    P[Potenciómetro<br/>simula LDR] -->|SIG: GPIO 34| E[ESP32]
    E --> S[Monitor serial<br/>cada 1 s]
    E -->|Wi-Fi Wokwi-GUEST| W[Página web<br/>puerto 80]
```

## Componentes virtuales

| Componente | Función |
|---|---|
| ESP32 DevKit v1 (Wokwi) | Lee el ADC, clasifica la luz y ejecuta el servidor web |
| Potenciómetro (Wokwi) | Simula un sensor de luz (LDR) con un divisor de tensión |
| Wi-Fi virtual de Wokwi | Red `Wokwi-GUEST`, sin contraseña |

## Conexiones

| Potenciómetro | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND.1 |
| SIG | GPIO 34 (ADC1) |

## Requisitos

- Visual Studio Code
- Extensión **PlatformIO IDE**
- Extensión **Wokwi Simulator** (licencia gratuita desde wokwi.com)

## Cómo ejecutar el proyecto

1. Clona este repositorio:
   ```bash
   git clone https://github.com/AlexanderFtn06/Monitor_Luminosidad.git
   ```
2. Abre la carpeta `Monitor_Luminosidad` en VS Code.
3. Compila con el botón ✓ de la barra inferior de PlatformIO.
4. Presiona **F1**, escribe `Wokwi: Start Simulator` y ejecútalo.
5. Abre la pestaña **Terminal** de Wokwi y gira el potenciómetro para cambiar el nivel de luz.

## Salida esperada

El monitor serial muestra una línea por segundo con este formato:

```
ADC=2889 | Luz=70.5 % | Estado=Brillante
```

Si el Wi-Fi virtual conecta, también aparece `Wi-Fi conectado. IP: 10.13.37.2`.

## Lógica de clasificación

| Porcentaje de luz | Estado |
|---|---|
| Menor de 33 % | Oscuro |
| De 33 % a 66 % | Medio |
| Mayor de 66 % | Brillante |

La lectura del ADC (0 a 4095 con 12 bits) se convierte a porcentaje con `porcentaje = lecturaRaw * 100.0 / 4095.0`.

## Resultados

| Lectura | ADC | Luz (%) | Estado |
|---|---|---|---|
| 1 | 1041 | 25.4 | Oscuro |
| 2 | 1621 | 39.6 | Medio |
| 3 | 2009 | 49.1 | Medio |
| 4 | 2889 | 70.5 | Brillante |



## Estructura del proyecto

```
Monitor_Luminosidad/
├── src/
│   └── main.cpp          # Código principal
├── include/              # Cabeceras (vacío)
├── lib/                  # Librerías locales (vacío)
├── test/                 # Pruebas (vacío)
├── diagram.json          # Circuito de Wokwi
├── wokwi.toml            # Configuración del simulador
├── platformio.ini        # Configuración de PlatformIO
└── README.md
```