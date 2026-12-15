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
#include <time.h>
#include <dirent.h>
#include "src/pgm.h"
#include "src/btc.h"
#include "src/metricas.h"

static int termina_com_pgm(const char *nome) {
  size_t len = strlen(nome);
  return len >= 4 && (strcmp(nome + len - 4, ".pgm") == 0 || strcmp(nome + len - 4, ".PGM") == 0);
}

static void extrair_nome_base(const char *arquivo, char *dest, size_t cap) {
  const char *ponto = strrchr(arquivo, '.');
  size_t len = ponto ? (size_t)(ponto - arquivo) : strlen(arquivo);

  if (len >= cap) {
    len = cap - 1;
  }
  memcpy(dest, arquivo, len);
  dest[len] = '\0';
}

int main(int argc, char *argv[]) {
  const char *pasta = (argc >= 2) ? argv[1] : "pgm_images";
  int tam_bloco = (argc >= 3) ? atoi(argv[2]) : 4;
  int qtd_bits = (argc >= 4) ? atoi(argv[3]) : 7;
  DIR *dir;
  struct dirent *ent;
  FILE *csv;
  clock_t inicio;
  int total = 0;
  double soma_mse = 0.0, soma_psnr = 0.0, soma_bpp = 0.0, bpp_max = 0.0;

  if (argc > 4) {
    printf("Uso: %s [pasta_pgm] [tam_bloco] [qtd_bits]\n", argv[0]);
    return 1;
  }

  if (tam_bloco < 2 || (tam_bloco & (tam_bloco - 1)) != 0) {
    printf("Erro: tamanho de bloco invalido (%d).\n", tam_bloco);
    return 1;
  }

  if (qtd_bits < 1 || qtd_bits > 8) {
    printf("Erro: quantidade de bits por tom invalida (%d).\n", qtd_bits);
    return 1;
  }

  dir = opendir(pasta);
  csv = fopen("resultados.csv", "w");
  if (!dir || !csv) {
    printf("Erro ao abrir pasta '%s' ou criar resultados.csv.\n", pasta);
    if (dir) closedir(dir);
    if (csv) fclose(csv);
    return 1;
  }

  fprintf(csv, "imagem,largura,altura,bytes,bpp,mse,psnr,parametros\n");
  inicio = clock();

  while ((ent = readdir(dir)) != NULL) {
    char nome_base[256], caminho_in[1024], caminho_bin[512], caminho_rec[512];
    Imagem *orig, *rec;
    long bytes;
    double bpp, mse, psnr;

    if (!termina_com_pgm(ent->d_name)) {
      continue;
    }

    extrair_nome_base(ent->d_name, nome_base, sizeof(nome_base));
    snprintf(caminho_in, sizeof(caminho_in), "%s/%s", pasta, ent->d_name);
    snprintf(caminho_bin, sizeof(caminho_bin), "output/compressed/%s.bin", nome_base);
    snprintf(caminho_rec, sizeof(caminho_rec), "output/reconstructed/%s-r.pgm", nome_base);

    orig = ler_pgm(caminho_in);
    if (!orig || !codificar_ambtc(orig, caminho_bin, tam_bloco, qtd_bits)) {
      liberar_imagem(orig);
      continue;
    }

    rec = decodificar_ambtc(caminho_bin);
    bytes = obter_tamanho_arquivo(caminho_bin);
    if (!rec || bytes <= 0 || !salvar_pgm(caminho_rec, rec, 1)) {
      liberar_imagem(rec);
      liberar_imagem(orig);
      continue;
    }

    bpp = calcular_bpp(bytes, orig->larg, orig->alt);
    mse = calcular_mse(orig, rec);
    psnr = calcular_psnr(mse);

    fprintf(csv, "%s,%d,%d,%ld,%.4f,%.4f,%.2f,bloco=%d;bits=%d\n",
            ent->d_name, orig->larg, orig->alt, bytes, bpp, mse, psnr, tam_bloco, qtd_bits);

    soma_mse += mse;
    soma_psnr += psnr;
    soma_bpp += bpp;
    if (total == 0 || bpp > bpp_max) {
      bpp_max = bpp;
    }
    total++;

    liberar_imagem(rec);
    liberar_imagem(orig);
  }

  closedir(dir);
  fclose(csv);

  if (total == 0) {
    printf("Nenhuma imagem .pgm processada.\n");
    return 1;
  }

  printf("=== Resumo do Processamento em Lote (AMBTC) ===\n");
  printf("Imagens processadas: %d\n", total);
  printf("Tamanho do bloco:    %dx%d\n", tam_bloco, tam_bloco);
  printf("Bits por tom:        %d\n", qtd_bits);
  printf("MSE medio:           %.4f\n", soma_mse / total);
  printf("PSNR medio:          %.2f dB\n", soma_psnr / total);
  printf("BPP medio:           %.4f bpp\n", soma_bpp / total);
  printf("BPP maximo:          %.4f bpp\n", bpp_max);
  printf("Tempo de execucao:   %.3f s\n", (double)(clock() - inicio) / CLOCKS_PER_SEC);

  return 0;
}
