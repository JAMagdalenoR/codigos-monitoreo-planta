#!/bin/bash
set -e

ARCHIVO_SQL="/tmp/planta_acuatica.sql"
CONFIG_USER="/home/jorgemagdaleno/.config/rclone/rclone.conf"

# 1. Exportar estructura y datos ordenados por fecha en formato SQL
/usr/bin/mysqldump -u root -pTU_PASSWORD_DB --skip-comments --order-by-primary planta_acuatica > "$ARCHIVO_SQL"

# 2. Subir y sobrescribir el archivo SQL en Google Drive
/usr/bin/rclone --config "$CONFIG_USER" copy "$ARCHIVO_SQL" gdrive:Monitoreo_Planta --contimeout 10s --timeout 20s

# 3. Eliminar temporal local
/bin/rm -f "$ARCHIVO_SQL"
