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
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <dirent.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#include "src/pgm.h"
#include "src/btc.h"

static void criar_diretorio_se_necessario(const char *caminho) {
#ifdef _WIN32
  _mkdir(caminho);
#else
  mkdir(caminho, 0755);
#endif
}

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

static long obter_tamanho_arquivo(const char *caminho) {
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

static int eh_inteiro_positivo(const char *s) {
  size_t i;
  if (!s || s[0] == '\0') {
    return 0;
  }
  for (i = 0; s[i] != '\0'; i++) {
    if (!isdigit((unsigned char)s[i])) {
      return 0;
    }
  }
  return 1;
}

static int termina_com_pgm(const char *nome) {
  size_t len = strlen(nome);
  if (len < 4) {
    return 0;
  }
  return tolower((unsigned char)nome[len - 4]) == '.' &&
         tolower((unsigned char)nome[len - 3]) == 'p' &&
         tolower((unsigned char)nome[len - 2]) == 'g' &&
         tolower((unsigned char)nome[len - 1]) == 'm';
}

static int comparar_strings(const void *a, const void *b) {
  const char *sa = *(const char *const *)a;
  const char *sb = *(const char *const *)b;
  return strcmp(sa, sb);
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
  char pasta_entrada[512] = "pgm_images";
  int tam_bloco = 4;
  size_t len_pasta, cap_lista = 64, total_arquivos = 0, i;
  DIR *dir;
  struct dirent *ent;
  char **arquivos = NULL;
  FILE *csv;
  clock_t inicio, fim;
  double tempo_exec;
  int total_processadas = 0;
  double soma_mse = 0.0, soma_psnr = 0.0, soma_bpp = 0.0, bpp_max = 0.0;

  if (argc == 2) {
    if (eh_inteiro_positivo(argv[1])) {
      DIR *teste = opendir(argv[1]);
      if (teste) {
        closedir(teste);
        snprintf(pasta_entrada, sizeof(pasta_entrada), "%s", argv[1]);
      } else {
        tam_bloco = atoi(argv[1]);
      }
    } else {
      snprintf(pasta_entrada, sizeof(pasta_entrada), "%s", argv[1]);
    }
  } else if (argc == 3) {
    snprintf(pasta_entrada, sizeof(pasta_entrada), "%s", argv[1]);
    tam_bloco = atoi(argv[2]);
  } else if (argc > 3) {
    printf("Uso: %s [pasta_pgm] [tam_bloco]\n", argv[0]);
    return 1;
  }

  if (tam_bloco < 2 || (tam_bloco & (tam_bloco - 1)) != 0) {
    printf("Erro: tamanho de bloco invalido (%d). Deve ser potencia de 2 >= 2.\n", tam_bloco);
    return 1;
  }

  len_pasta = strlen(pasta_entrada);
  while (len_pasta > 0 && (pasta_entrada[len_pasta - 1] == '/' || pasta_entrada[len_pasta - 1] == '\\')) {
    pasta_entrada[--len_pasta] = '\0';
  }

  dir = opendir(pasta_entrada);
  if (!dir) {
    printf("Erro ao abrir o diretorio '%s'.\n", pasta_entrada);
    return 1;
  }

  arquivos = (char **)malloc(cap_lista * sizeof(char *));
  if (!arquivos) {
    closedir(dir);
    printf("Erro de alocacao de memoria.\n");
    return 1;
  }

  while ((ent = readdir(dir)) != NULL) {
    if (!termina_com_pgm(ent->d_name)) {
      continue;
    }
    if (total_arquivos == cap_lista) {
      char **novo;
      cap_lista *= 2;
      novo = (char **)realloc(arquivos, cap_lista * sizeof(char *));
      if (!novo) {
        for (i = 0; i < total_arquivos; i++) {
          free(arquivos[i]);
        }
        free(arquivos);
        closedir(dir);
        printf("Erro de realocacao de memoria.\n");
        return 1;
      }
      arquivos = novo;
    }
    arquivos[total_arquivos] = (char *)malloc(strlen(ent->d_name) + 1);
    if (!arquivos[total_arquivos]) {
      for (i = 0; i < total_arquivos; i++) {
        free(arquivos[i]);
      }
      free(arquivos);
      closedir(dir);
      printf("Erro de alocacao de memoria.\n");
      return 1;
    }
    strcpy(arquivos[total_arquivos], ent->d_name);
    total_arquivos++;
  }
  closedir(dir);

  if (total_arquivos == 0) {
    free(arquivos);
    printf("Nenhum arquivo .pgm encontrado em '%s'.\n", pasta_entrada);
    return 1;
  }

  qsort(arquivos, total_arquivos, sizeof(char *), comparar_strings);

  criar_diretorio_se_necessario("output");
  criar_diretorio_se_necessario("output/compressed");
  criar_diretorio_se_necessario("output/reconstructed");

  csv = fopen("resultados.csv", "w");
  if (!csv) {
    for (i = 0; i < total_arquivos; i++) {
      free(arquivos[i]);
    }
    free(arquivos);
    printf("Erro ao criar o arquivo resultados.csv.\n");
    return 1;
  }

  fprintf(csv, "imagem,largura,altura,bytes,bpp,mse,psnr,parametros\n");

  inicio = clock();

  for (i = 0; i < total_arquivos; i++) {
    char nome_base[256];
    char caminho_in[1024];
    char caminho_bin[1024];
    char caminho_rec[1024];
    Imagem *orig, *rec;
    long bytes;
    double bpp, mse, psnr;

    extrair_nome_base(arquivos[i], nome_base, sizeof(nome_base));
    snprintf(caminho_in, sizeof(caminho_in), "%s/%s", pasta_entrada, arquivos[i]);
    snprintf(caminho_bin, sizeof(caminho_bin), "output/compressed/%s.bin", nome_base);
    snprintf(caminho_rec, sizeof(caminho_rec), "output/reconstructed/%s-r.pgm", nome_base);

    orig = ler_pgm(caminho_in);
    if (!orig) {
      printf("Aviso: falha ao ler '%s'.\n", caminho_in);
      continue;
    }

    if (!codificar_ambtc(orig, caminho_bin, tam_bloco)) {
      printf("Aviso: falha ao codificar '%s'.\n", caminho_in);
      liberar_imagem(orig);
      continue;
    }

    rec = decodificar_ambtc(caminho_bin);
    if (!rec) {
      printf("Aviso: falha ao decodificar '%s'.\n", caminho_bin);
      liberar_imagem(orig);
      continue;
    }

    if (!salvar_pgm(caminho_rec, rec, 1)) {
      printf("Aviso: falha ao salvar '%s'.\n", caminho_rec);
      liberar_imagem(rec);
      liberar_imagem(orig);
      continue;
    }

    bytes = obter_tamanho_arquivo(caminho_bin);
    if (bytes < 0) {
      printf("Aviso: falha ao obter tamanho de '%s'.\n", caminho_bin);
      liberar_imagem(rec);
      liberar_imagem(orig);
      continue;
    }

    bpp = (double)(bytes * 8) / ((double)orig->larg * (double)orig->alt);
    mse = calcular_mse(orig, rec);
    psnr = calcular_psnr(mse, orig->maxval);

    fprintf(csv, "%s,%d,%d,%ld,%.4f,%.4f,%.2f,bloco=%d;bits=8\n",
            arquivos[i], orig->larg, orig->alt, bytes, bpp, mse, psnr, tam_bloco);

    soma_mse += mse;
    soma_psnr += psnr;
    soma_bpp += bpp;
    if (total_processadas == 0 || bpp > bpp_max) {
      bpp_max = bpp;
    }
    total_processadas++;

    liberar_imagem(rec);
    liberar_imagem(orig);
  }

  fim = clock();
  tempo_exec = (double)(fim - inicio) / CLOCKS_PER_SEC;

  fclose(csv);
  for (i = 0; i < total_arquivos; i++) {
    free(arquivos[i]);
  }
  free(arquivos);

  if (total_processadas == 0) {
    printf("Nenhuma imagem foi processada com sucesso.\n");
    return 1;
  }

  printf("=== Resumo do Processamento em Lote (AMBTC) ===\n");
  printf("Imagens processadas: %d\n", total_processadas);
  printf("Tamanho do bloco:    %dx%d\n", tam_bloco, tam_bloco);
  printf("MSE medio:           %.4f\n", soma_mse / total_processadas);
  printf("PSNR medio:          %.2f dB\n", soma_psnr / total_processadas);
  printf("BPP medio:           %.4f bpp\n", soma_bpp / total_processadas);
  printf("BPP maximo:          %.4f bpp\n", bpp_max);
  printf("Tempo de execucao:   %.3f s\n", tempo_exec);

  return 0;
}
