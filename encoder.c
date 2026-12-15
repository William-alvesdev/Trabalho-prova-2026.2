#include <stdio.h>
#include <stdlib.h>
#include "src/pgm.h"
#include "src/btc.h"

int main(int argc, char *argv[]) {
  Imagem *img;
  int tam_bloco = 4;

  if (argc < 3 || argc > 4) {
    printf("Uso: %s <entrada.pgm> <saida.bin> [tam_bloco]\n", argv[0]);
    return 1;
  }

  if (argc == 4) {
    tam_bloco = atoi(argv[3]);
  }

  img = ler_pgm(argv[1]);
  if (!img) {
    printf("Erro ao ler a imagem PGM.\n");
    return 1;
  }

  if (!validar_dimensao(img->larg, img->alt)) {
    printf("Erro: dimensoes invalidas (%dx%d). A imagem deve ser quadrada com lado 128, 256, 512 ou 1024.\n",
           img->larg, img->alt);
    liberar_imagem(img);
    return 1;
  }

  if (tam_bloco < 2 || (tam_bloco & (tam_bloco - 1)) != 0 || tam_bloco > img->larg) {
    printf("Erro: tamanho de bloco invalido (%d). Deve ser potencia de 2 entre 2 e %d.\n",
           tam_bloco, img->larg);
    liberar_imagem(img);
    return 1;
  }

  if (!codificar_ambtc(img, argv[2], tam_bloco)) {
    printf("Erro ao codificar em AMBTC.\n");
    liberar_imagem(img);
    return 1;
  }

  liberar_imagem(img);
  printf("Codificacao concluida com sucesso.\n");
  return 0;
}
