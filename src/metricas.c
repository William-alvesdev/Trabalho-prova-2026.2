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
#include <math.h>
#include "metricas.h"

double calcular_mse(const Imagem *orig, const Imagem *rec) {
  int i, total = orig->larg * orig->alt;
  double soma = 0.0, diff;

  for (i = 0; i < total; i++) {
    diff = (double)orig->dados[i] - (double)rec->dados[i];
    soma += diff * diff;
  }
  return soma / total;
}

double calcular_psnr(double mse) {
  if (mse == 0.0) {
    return 99.99;
  }
  return 10.0 * log10((255.0 * 255.0) / mse);
}

long obter_tamanho_arquivo(const char *caminho) {
  FILE *fp = fopen(caminho, "rb");
  long tamanho;

  if (!fp) {
    return -1;
  }
  fseek(fp, 0, SEEK_END);
  tamanho = ftell(fp);
  fclose(fp);
  return tamanho;
}

double calcular_bpp(long bytes, int larg, int alt) {
  return (double)(bytes * 8) / ((double)larg * (double)alt);
}
