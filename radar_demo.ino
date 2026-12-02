// ============================================================
// Radar animado - Prueba de display GC9A01 240x240 (TFT_eSPI)
// Fondo negro, líneas de radar en verde, barrido giratorio,
// puntos rojos (enemigos) y azules (aliados) moviéndose random
// ============================================================

#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

// --- Configuración del radar ---
const int CX = 120;      // Centro X (pantalla 240x240)
const int CY = 120;      // Centro Y
const int RADIUS = 110;  // Radio del radar

const int NUM_ENEMIGOS = 4;
const int NUM_ALIADOS  = 3;

struct Punto {
  float x, y;       // Posición actual
  float targetX, targetY; // Punto objetivo hacia donde se mueve
  float speed;
};

Punto enemigos[NUM_ENEMIGOS];
Punto aliados[NUM_ALIADOS];

float sweepAngle = 0; // Ángulo del barrido giratorio (radianes)

// ---------- Utilidades ----------

// Genera un punto aleatorio dentro del círculo del radar
void randomPuntoEnRadar(float &x, float &y) {
  float angle = random(0, 360) * DEG_TO_RAD;
  float r = sqrt(random(0, 100) / 100.0) * (RADIUS - 15); // -15 margen del borde
  x = CX + cos(angle) * r;
  y = CY + sin(angle) * r;
}

void initPunto(Punto &p) {
  randomPuntoEnRadar(p.x, p.y);
  randomPuntoEnRadar(p.targetX, p.targetY);
  p.speed = random(3, 8) / 10.0; // velocidad lenta variable
}

// Mueve el punto hacia su objetivo; si llega, elige nuevo objetivo
void updatePunto(Punto &p) {
  float dx = p.targetX - p.x;
  float dy = p.targetY - p.y;
  float dist = sqrt(dx * dx + dy * dy);

  if (dist < 2.0) {
    randomPuntoEnRadar(p.targetX, p.targetY);
  } else {
    p.x += (dx / dist) * p.speed;
    p.y += (dy / dist) * p.speed;
  }
}

// ---------- Dibujo del radar estático ----------

void dibujarFondoRadar() {
  tft.fillScreen(TFT_BLACK);

  // Círculos concéntricos
  for (int r = RADIUS; r > 0; r -= RADIUS / 4) {
    tft.drawCircle(CX, CY, r, TFT_GREEN);
  }

  // Cruz central (líneas horizontal y vertical)
  tft.drawLine(CX - RADIUS, CY, CX + RADIUS, CY, TFT_GREEN);
  tft.drawLine(CX, CY - RADIUS, CX, CY + RADIUS, TFT_GREEN);

  // Líneas diagonales (opcional, look más "radar")
  float diag = RADIUS * 0.7071; // 45 grados
  tft.drawLine(CX - diag, CY - diag, CX + diag, CY + diag, TFT_GREEN);
  tft.drawLine(CX - diag, CY + diag, CX + diag, CY - diag, TFT_GREEN);
}

// ---------- Barrido giratorio ----------

float prevSweepAngle = -1;

void actualizarBarrido() {
  // Borra el barrido anterior (redibujando en negro)
  if (prevSweepAngle >= 0) {
    int px = CX + cos(prevSweepAngle) * RADIUS;
    int py = CY + sin(prevSweepAngle) * RADIUS;
    tft.drawLine(CX, CY, px, py, TFT_BLACK);
    // Volvemos a dibujar lo que el barrido pudo haber borrado (círculos/cruz)
    // Solución simple: redibujar fondo solo si es necesario (ver nota abajo)
  }

  // Dibuja el nuevo barrido
  int nx = CX + cos(sweepAngle) * RADIUS;
  int ny = CY + sin(sweepAngle) * RADIUS;
  tft.drawLine(CX, CY, nx, ny, TFT_GREEN);

  prevSweepAngle = sweepAngle;
  sweepAngle += 0.12; // velocidad de giro
  if (sweepAngle > TWO_PI) sweepAngle -= TWO_PI;
}

// ---------- Setup y loop ----------

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(0)); // semilla aleatoria real

  tft.init();
  tft.setRotation(0);

  dibujarFondoRadar();

  for (int i = 0; i < NUM_ENEMIGOS; i++) initPunto(enemigos[i]);
  for (int i = 0; i < NUM_ALIADOS; i++) initPunto(aliados[i]);
}

void loop() {
  // Borra posiciones anteriores de los puntos (dibujando fondo circular)
  for (int i = 0; i < NUM_ENEMIGOS; i++) {
    tft.fillCircle(enemigos[i].x, enemigos[i].y, 4, TFT_BLACK);
  }
  for (int i = 0; i < NUM_ALIADOS; i++) {
    tft.fillCircle(aliados[i].x, aliados[i].y, 4, TFT_BLACK);
  }

  // Actualiza posiciones
  for (int i = 0; i < NUM_ENEMIGOS; i++) updatePunto(enemigos[i]);
  for (int i = 0; i < NUM_ALIADOS; i++) updatePunto(aliados[i]);

  // Redibuja el fondo del radar (las líneas se van borrando poco a poco
  // por los círculos negros de arriba, así que refrescamos completo)
  dibujarFondoRadar();

  // Dibuja el barrido giratorio
  int nx = CX + cos(sweepAngle) * RADIUS;
  int ny = CY + sin(sweepAngle) * RADIUS;
  tft.drawLine(CX, CY, nx, ny, TFT_GREEN);
  sweepAngle += 0.12;
  if (sweepAngle > TWO_PI) sweepAngle -= TWO_PI;

  // Dibuja enemigos (rojo) y aliados (azul) en su nueva posición
  for (int i = 0; i < NUM_ENEMIGOS; i++) {
    tft.fillCircle(enemigos[i].x, enemigos[i].y, 4, TFT_RED);
  }
  for (int i = 0; i < NUM_ALIADOS; i++) {
    tft.fillCircle(aliados[i].x, aliados[i].y, 4, TFT_BLUE);
  }

  delay(40); // ~25 fps aprox
}
