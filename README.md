# Sistema IoT de Monitoreo de Calidad de Agua en Planta Acuática

Sistema integral para adquisición en tiempo real, almacenamiento relacional, respaldo automatizado en Google Drive y visualización en Grafana de **pH**, **Temperatura (DS18B20)** y **TDS**.

## Estructura del Repositorio
* `firmware/esp32_sensores/`: Código C++ para ESP32 con lectura de sensores y envío HTTP POST (`JSON`).
* `backend/`: API REST en Python (`Flask`) que recibe lecturas y las inserta en MariaDB.
* `database/`: Esquema SQL (`CREATE TABLE`) de la base de datos `planta_acuatica`.
* `automation/`: Script Bash (`mysqldump` + `rclone`) y unidades `systemd` (`.service` y `.timer`).
