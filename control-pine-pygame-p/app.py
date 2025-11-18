import serial
import serial.tools.list_ports
import pygame
import sys
import time

# --- Buscar automáticamente el puerto del ESP32 ---
def find_esp32_port():
    ports = serial.tools.list_ports.comports()
    for port in ports:
        if ("USB" in port.description 
            or "UART" in port.description
            or "COM" in port.device):
            print(f"ESP32 fue encontrado en: {port.device}")
            return port.device
    print("No se encontró automáticamente el ESP32.")
    print("Conecta el ESP32 y revisa con: ls /dev/tty.*")
    sys.exit(1)

port_name = find_esp32_port()

# --- Configurar conexión serial ---
ser = serial.Serial(port_name, 115200, timeout=0.1)
time.sleep(2)  # pequeña pausa para estabilizar conexión

# --- Inicializar Pygame ---
pygame.init()
WIDTH, HEIGHT = 600, 400
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Control con ESP32 TouchPad (4 direcciones)")
clock = pygame.time.Clock()

# --- Variables del personaje ---
player = pygame.Rect(WIDTH // 2 - 15, HEIGHT // 2 - 15, 30, 30)
speed = 5

# --- Colores ---
BLACK = (0, 0, 0)
BLUE = (0, 200, 255)

print("-- Toca los pines para mover al jugador --")
print("(Arriba (13), Abajo (12), Izquierda (14), Derecha (27)")

# --- Bucle principal ---
while True:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            ser.close()
            pygame.quit()
            sys.exit()

    # --- Leer señal del ESP32 ---
    try:
        line = ser.readline().decode().strip()
        if line:
            print(f"Tocaste: {line}")

            if line == "ARRIBA":
                player.y -= speed

            elif line == "ABAJO":
                player.y += speed

            elif line == "IZQUIERDA":
                player.x -= speed

            elif line == "DERECHA":
                player.x += speed

    except Exception as e:
        print(f"Error leyendo serial: {e}")

    # --- Limitar movimiento dentro de la ventana ---
    player.x = max(0, min(WIDTH - player.width, player.x))
    player.y = max(0, min(HEIGHT - player.height, player.y))

    # --- Dibujar en pantalla ---
    screen.fill(BLACK)
    pygame.draw.rect(screen, BLUE, player)
    pygame.display.flip()
    clock.tick(60)