#include <stdio.h>

extern int maximo(int *, int);
extern int minimo(int *, int);
extern int sumatoria(int *, int);

int main(void) {
  int longitud = 0;
  int valido = 0;
  int arreglo[5];

  do {
    printf("Ingresa el Numero de elementos del arreglo (1-5): ");
    scanf("%d", &longitud);

    valido = (longitud > 0 && longitud <= 5);
  } while (!valido);

  for (int i = 0; i < longitud; i++) {
    printf("Ingresa el numero para el elemento %d: ", i);
    scanf("%d", &arreglo[i]);
  }

  printf("\nElementos del arreglo: ");

  for (int i = 0; i < longitud; i++) {
    printf("%d ", arreglo[i]);
  }

  printf("\n");

  printf("\nEl elemento mayor es: %d\n", maximo(arreglo, longitud));
  printf("El elemento menor es: %d\n", minimo(arreglo, longitud));
  printf("La sumatoria del arreglo es: %d\n", sumatoria(arreglo, longitud));

  return 0;
}