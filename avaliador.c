/***************************************************/
/* Aluno: Felipe Dias da Cunha Soares              */
/* Matricula: SUA_MATRICULA                        */
/* Avaliacao 04: Trabalho Final                    */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira      */
/* Compilador: gcc (MinGW/Linux) versao 13.2.0     */
/***************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "src/pgm.h"
#include "src/btc.h"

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

int main(int argc, char *argv[]) {
  Imagem *orig, *rec;
  FILE *fp_orig, *fp_bin, *csv;
  long tam_orig, tam_bin;
  double mse, psnr, bpp, taxa_comp;
  int blocos[] = {2, 4, 8, 16};
  int idx, tam_bloco;
  char arq_bin[256], arq_rec[256];

  if (argc != 3) {
    printf("Uso: %s <imagem_original.pgm> <relatorio.csv>\n", argv[0]);
    return 1;
  }

  orig = ler_pgm(argv[1]);
  if (!orig) {
    printf("Erro ao abrir imagem original.\n");
    return 1;
  }

  fp_orig = fopen(argv[1], "rb");
  fseek(fp_orig, 0, SEEK_END);
  tam_orig = ftell(fp_orig);
  fclose(fp_orig);

  csv = fopen(argv[2], "w");
  if (!csv) {
    printf("Erro ao criar o CSV.\n");
    liberar_imagem(orig);
    return 1;
  }

  fprintf(csv, "imagem,largura,altura,bloco,bytes_orig,bytes_comp,bpp,taxa_compressao,mse,psnr\n");

  for (idx = 0; idx < 4; idx++) {
    tam_bloco = blocos[idx];
    if (tam_bloco > orig->larg) {
      continue;
    }

    snprintf(arq_bin, sizeof(arq_bin), "temp_b%d.bin", tam_bloco);
    snprintf(arq_rec, sizeof(arq_rec), "temp_b%d.pgm", tam_bloco);

    if (!codificar_ambtc(orig, arq_bin, tam_bloco)) {
      continue;
    }

    rec = decodificar_ambtc(arq_bin);
    if (!rec) {
      continue;
    }

    salvar_pgm(arq_rec, rec, 1);

    fp_bin = fopen(arq_bin, "rb");
    fseek(fp_bin, 0, SEEK_END);
    tam_bin = ftell(fp_bin);
    fclose(fp_bin);

    mse = calcular_mse(orig, rec);
    psnr = calcular_psnr(mse, orig->maxval);
    bpp = (double)(tam_bin * 8) / (orig->larg * orig->alt);
    taxa_comp = (tam_orig > 0) ? ((double)tam_bin / (double)tam_orig) : 0.0;

    fprintf(csv, "%s,%d,%d,%d,%ld,%ld,%.4f,%.4f,%.4f,%.2f\n",
            argv[1], orig->larg, orig->alt, tam_bloco,
            tam_orig, tam_bin, bpp, taxa_comp, mse, psnr);

    liberar_imagem(rec);
  }

  fclose(csv);
  liberar_imagem(orig);
  printf("Avaliacao salva em %s\n", argv[2]);
  return 0;
}