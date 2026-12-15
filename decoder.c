/*********************************************************/
/* Alunos:                                               */
/*   Felipe Dias da Cunha Soares - 20261045050531        */
/*   Ryan Felipe - 20261045050361                        */
/*   William Alves - 20261045050388                      */
/* Avaliacao 04: Trabalho Final                          */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira            */
/* Compilador: gcc (MinGW-w64) versao 16.2.0             */
/*********************************************************/

#include <stdio.h>
#include "src/pgm.h"
#include "src/btc.h"

int main(int argc, char *argv[]) {
  Imagem *img;

  if (argc != 3) {
    printf("Uso: %s <entrada.bin> <saida.pgm>\n", argv[0]);
    return 1;
  }

  img = decodificar_ambtc(argv[1]);
  if (!img) {
    printf("Erro ao decodificar o arquivo binario.\n");
    return 1;
  }

  if (!salvar_pgm(argv[2], img, 1)) {
    printf("Erro ao salvar a imagem PGM.\n");
    liberar_imagem(img);
    return 1;
  }

  liberar_imagem(img);
  printf("Decodificacao concluida com sucesso.\n");
  return 0;
}
