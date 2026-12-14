/*********************************************************/
/* Aluno: Felipe Dias da Cunha Soares                    */
/* Matricula: 20261045050531                             */
/* Avaliacao 04: Trabalho Final                          */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira            */
/* Compilador: gcc (MinGW-w64) versao 16.2.0             */
/*********************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "src/pgm.h"

static double calcular_mse(const Imagem *orig, const Imagem *rec) {
  int i, total = orig->larg * orig->alt;
  double soma = 0.0, diff;

  for (i = 0; i < total; i++) {
    diff = (double)orig->dados[i] - (double)rec->dados[i];
    soma += diff * diff;
  }
  return soma / total;
}

static double calcular_psnr(double mse, int maxval) {
  if (mse == 0.0) {
    return 99.99;
  }
  return 10.0 * log10(((double)maxval * (double)maxval) / mse);
}

static const char *extrair_nome_arquivo(const char *caminho) {
  const char *barra = strrchr(caminho, '/');
  const char *contra_barra = strrchr(caminho, '\\');
  const char *sep = barra;

  if (contra_barra && (!sep || contra_barra > sep)) {
    sep = contra_barra;
  }
  return sep ? sep + 1 : caminho;
}

int main(int argc, char *argv[]) {
  Imagem *orig, *rec;
  FILE *fp_bin, *fp_check, *csv;
  unsigned char cabecalho[2];
  int tam_bloco, precisa_cabecalho;
  long bytes;
  double mse, psnr, bpp;
  char params[128];
  const char *nome_img;

  if (argc < 4 || argc > 5) {
    printf("Uso: %s <entrada.pgm> <reconstruida.pgm> <saida.bin> [parametros]\n", argv[0]);
    return 1;
  }

  orig = ler_pgm(argv[1]);
  if (!orig) {
    printf("Erro ao abrir imagem original.\n");
    return 1;
  }

  rec = ler_pgm(argv[2]);
  if (!rec) {
    printf("Erro ao abrir imagem reconstruida.\n");
    liberar_imagem(orig);
    return 1;
  }

  if (orig->larg != rec->larg || orig->alt != rec->alt || orig->larg <= 0 || orig->alt <= 0) {
    printf("Erro: dimensoes incompativeis entre original (%dx%d) e reconstruida (%dx%d).\n",
           orig->larg, orig->alt, rec->larg, rec->alt);
    liberar_imagem(rec);
    liberar_imagem(orig);
    return 1;
  }

  fp_bin = fopen(argv[3], "rb");
  if (!fp_bin) {
    printf("Erro ao abrir arquivo binario.\n");
    liberar_imagem(rec);
    liberar_imagem(orig);
    return 1;
  }

  if (fread(cabecalho, 1, 2, fp_bin) != 2) {
    printf("Erro ao ler cabecalho do arquivo binario.\n");
    fclose(fp_bin);
    liberar_imagem(rec);
    liberar_imagem(orig);
    return 1;
  }
  tam_bloco = (int)cabecalho[1];

  fseek(fp_bin, 0, SEEK_END);
  bytes = ftell(fp_bin);
  fclose(fp_bin);

  if (bytes <= 0) {
    printf("Erro ao obter tamanho do arquivo binario.\n");
    liberar_imagem(rec);
    liberar_imagem(orig);
    return 1;
  }

  if (argc == 5) {
    snprintf(params, sizeof(params), "%s", argv[4]);
  } else {
    snprintf(params, sizeof(params), "bloco=%d;bits=8", tam_bloco);
  }

  mse = calcular_mse(orig, rec);
  psnr = calcular_psnr(mse, orig->maxval);
  bpp = (double)(bytes * 8) / ((double)orig->larg * (double)orig->alt);
  nome_img = extrair_nome_arquivo(argv[1]);

  fp_check = fopen("resultados.csv", "rb");
  if (fp_check) {
    fseek(fp_check, 0, SEEK_END);
    precisa_cabecalho = (ftell(fp_check) <= 0);
    fclose(fp_check);
  } else {
    precisa_cabecalho = 1;
  }

  csv = fopen("resultados.csv", "a");
  if (!csv) {
    printf("Erro ao abrir resultados.csv.\n");
    liberar_imagem(rec);
    liberar_imagem(orig);
    return 1;
  }

  if (precisa_cabecalho) {
    fprintf(csv, "imagem,largura,altura,bytes,bpp,mse,psnr,parametros\n");
  }

  fprintf(csv, "%s,%d,%d,%ld,%.4f,%.4f,%.2f,%s\n",
          nome_img, orig->larg, orig->alt, bytes, bpp, mse, psnr, params);

  fclose(csv);
  liberar_imagem(rec);
  liberar_imagem(orig);

  printf("MSE: %.4f | PSNR: %.2f dB | BPP: %.4f\n", mse, psnr, bpp);
  return 0;
}
