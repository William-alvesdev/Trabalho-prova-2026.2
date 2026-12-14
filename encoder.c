/***************************************************/
/* Aluno: Felipe Dias da Cunha Soares              */
/* Matricula: SUA_MATRICULA                        */
/* Avaliacao 04: Trabalho Final                    */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira      */
/* Compilador: gcc (MinGW/Linux) versao 13.2.0     */
/***************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "src/pgm.h"
#include "src/btc.h"

int main(int argc, char *argv[]) {
  Imagem *img;
  int tam_bloco;

  if (argc != 4) {
    printf("Uso: %s <entrada.pgm> <saida.bin> <tam_bloco>\n", argv[0]);
    return 1;
  }

  tam_bloco = atoi(argv[3]);
  img = ler_pgm(argv[1]);
  if (!img) {
    printf("Erro ao ler a imagem PGM.\n");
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