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
#include <stdlib.h>
#include <string.h>
#include "src/pgm.h"
#include "src/metricas.h"

static const char *extrair_nome_arquivo(const char *caminho) {
  const char *barra = strrchr(caminho, '/');
  const char *contra = strrchr(caminho, '\\');
  const char *sep = (contra && (!barra || contra > barra)) ? contra : barra;
  return sep ? sep + 1 : caminho;
}

static int ler_cabecalho_bin(const char *caminho_bin, int *tam_bloco, int *qtd_bits) {
  FILE *fp = fopen(caminho_bin, "rb");
  unsigned char cab[3];
  int ok;

  if (!fp) {
    return 0;
  }
  ok = (fread(cab, 1, 3, fp) == 3);
  fclose(fp);

  if (!ok || cab[1] < 1 || cab[1] > 10 || cab[2] < 1 || cab[2] > 8) {
    return 0;
  }
  *tam_bloco = 1 << cab[1];
  *qtd_bits = (int)cab[2];
  return 1;
}

int main(int argc, char *argv[]) {
  Imagem *orig, *rec;
  FILE *csv;
  int tam_bloco, qtd_bits, precisa_cabecalho;
  long bytes;
  double mse, psnr, bpp;
  char params[128];

  if (argc < 4 || argc > 5) {
    printf("Uso: %s <entrada.pgm> <reconstruida.pgm> <saida.bin> [parametros]\n", argv[0]);
    return 1;
  }

  orig = ler_pgm(argv[1]);
  rec = ler_pgm(argv[2]);
  if (!orig || !rec || orig->larg != rec->larg || orig->alt != rec->alt || orig->larg <= 0) {
    printf("Erro ao carregar imagens ou dimensoes incompativeis.\n");
    liberar_imagem(rec);
    liberar_imagem(orig);
    return 1;
  }

  bytes = obter_tamanho_arquivo(argv[3]);
  if (bytes <= 0 || !ler_cabecalho_bin(argv[3], &tam_bloco, &qtd_bits)) {
    printf("Erro ao ler arquivo binario '%s'.\n", argv[3]);
    liberar_imagem(rec);
    liberar_imagem(orig);
    return 1;
  }

  if (argc == 5) {
    snprintf(params, sizeof(params), "%s", argv[4]);
  } else {
    snprintf(params, sizeof(params), "bloco=%d;bits=%d", tam_bloco, qtd_bits);
  }

  mse = calcular_mse(orig, rec);
  psnr = calcular_psnr(mse);
  bpp = calcular_bpp(bytes, orig->larg, orig->alt);

  precisa_cabecalho = (obter_tamanho_arquivo("resultados.csv") <= 0);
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
          extrair_nome_arquivo(argv[1]), orig->larg, orig->alt, bytes, bpp, mse, psnr, params);

  fclose(csv);
  liberar_imagem(rec);
  liberar_imagem(orig);

  printf("MSE: %.4f | PSNR: %.2f dB | BPP: %.4f\n", mse, psnr, bpp);
  return 0;
}
