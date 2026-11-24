#include <stdio.h>
#include <stdlib.h>

extern void set_bit(unsigned char *valor, unsigned char bit);
extern unsigned char get_bit(unsigned char valor, unsigned char bit);

void update_temp(int *temperaturas);
void update_flags(int *temperaturas, int *temperaturas_anteriores, unsigned char *banderas);
void print_sensor_status(int identificador, int temperatura, unsigned char banderas);

int main(void) {
  unsigned char banderas[2] = {0, 0};
  int lectura_anterior[2] = {25, 25};
  int temperaturas_sensores[2] = {25, 25};
  int opcion = 0;

  set_bit(&banderas[0], 0);
  set_bit(&banderas[1], 0);

  do {
    printf("\n===================================\n");
    print_sensor_status(1, temperaturas_sensores[0], banderas[0]);
    print_sensor_status(2, temperaturas_sensores[1], banderas[1]);
    printf("===================================\n");
    printf("1) Actualizar\n");
    printf("2) Salir\n");
    printf("Seleccionar opcion: ");

    if (scanf("%d", &opcion) != 1) {
      while (getchar() != '\n') {
      }
      continue;
    }

    if (opcion == 1) {
      update_temp(temperaturas_sensores);
      update_flags(temperaturas_sensores, lectura_anterior, banderas);
    }
  } while (opcion != 2);

  return 0;
}

void update_temp(int *temperaturas) {
  for (int i = 0; i < 2; i++) {
    int cambio = (rand() % 11) - 5;
    temperaturas[i] += cambio;
  }
}

void update_flags(int *temperaturas, int *temperaturas_anteriores, unsigned char *banderas) {
  for (int i = 0; i < 2; i++) {
    int diferencia = temperaturas[i] - temperaturas_anteriores[i];
    banderas[i] = 0;

    if (diferencia == 0) {
      set_bit(&banderas[i], 0);
    } else if (diferencia > 0) {
      set_bit(&banderas[i], 5);

      if (diferencia == 1)
        set_bit(&banderas[i], 1);
      else if (diferencia == 2)
        set_bit(&banderas[i], 2);
      else if (diferencia >= 3)
        set_bit(&banderas[i], 3);
    } else {
      set_bit(&banderas[i], 4);
      int diferencia_absoluta = -diferencia;

      if (diferencia_absoluta == 1)
        set_bit(&banderas[i], 1);
      else if (diferencia_absoluta == 2)
        set_bit(&banderas[i], 2);
      else if (diferencia_absoluta >= 3)
        set_bit(&banderas[i], 3);
    }

    temperaturas_anteriores[i] = temperaturas[i];
  }
}

void print_sensor_status(int identificador, int temperatura, unsigned char banderas) {
  printf("SENSOR %d: ~ %d°C ", identificador, temperatura);

  if (get_bit(banderas, 0)) {
    printf("-");
  } else if (get_bit(banderas, 4)) {
    if (get_bit(banderas, 1))
      printf("<");
    else if (get_bit(banderas, 2))
      printf("<<");
    else if (get_bit(banderas, 3))
      printf("<<<");
  } else if (get_bit(banderas, 5)) {
    if (get_bit(banderas, 1))
      printf(">");
    else if (get_bit(banderas, 2))
      printf(">>");
    else if (get_bit(banderas, 3))
      printf(">>>");
  }

  printf("\n");
}