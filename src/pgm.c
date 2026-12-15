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
#include <ctype.h>
#include "pgm.h"

static void pular_comentarios(FILE *fp) {
  int ch;
  while ((ch = fgetc(fp)) != EOF) {
    if (isspace(ch)) {
      continue;
    }
    if (ch == '#') {
      while ((ch = fgetc(fp)) != EOF && ch != '\n');
    } else {
      ungetc(ch, fp);
      break;
    }
  }
}

int validar_dimensao(int larg, int alt) {
  if (larg != alt) {
    return 0;
  }
  if (larg == 128 || larg == 256 || larg == 512 || larg == 1024) {
    return 1;
  }
  return 0;
}

Imagem *criar_imagem(int larg, int alt, int maxval) {
  Imagem *img = (Imagem *)malloc(sizeof(Imagem));
  if (!img) {
    return NULL;
  }
  img->larg = larg;
  img->alt = alt;
  img->maxval = maxval;
  img->dados = (unsigned char *)malloc((size_t)(larg * alt));
  if (!img->dados) {
    free(img);
    return NULL;
  }
  return img;
}

void liberar_imagem(Imagem *img) {
  if (img) {
    free(img->dados);
    free(img);
  }
}

Imagem *ler_pgm(const char *caminho) {
  FILE *fp = fopen(caminho, "rb");
  char tipo[3];
  int larg, alt, maxval, i, total, val;
  Imagem *img;

  if (!fp) {
    return NULL;
  }

  pular_comentarios(fp);
  if (fscanf(fp, "%2s", tipo) != 1) {
    fclose(fp);
    return NULL;
  }

  if (tipo[0] != 'P' || (tipo[1] != '2' && tipo[1] != '5')) {
    fclose(fp);
    return NULL;
  }

  pular_comentarios(fp);
  if (fscanf(fp, "%d", &larg) != 1) {
    fclose(fp);
    return NULL;
  }

  pular_comentarios(fp);
  if (fscanf(fp, "%d", &alt) != 1) {
    fclose(fp);
    return NULL;
  }

  pular_comentarios(fp);
  if (fscanf(fp, "%d", &maxval) != 1) {
    fclose(fp);
    return NULL;
  }

  if (larg <= 0 || alt <= 0 || maxval <= 0 || maxval > 255) {
    fclose(fp);
    return NULL;
  }

  img = criar_imagem(larg, alt, maxval);
  if (!img) {
    fclose(fp);
    return NULL;
  }

  total = larg * alt;
  if (tipo[1] == '5') {
    fgetc(fp);
    if (fread(img->dados, 1, (size_t)total, fp) != (size_t)total) {
      liberar_imagem(img);
      fclose(fp);
      return NULL;
    }
  } else {
    for (i = 0; i < total; i++) {
      pular_comentarios(fp);
      if (fscanf(fp, "%d", &val) != 1) {
        liberar_imagem(img);
        fclose(fp);
        return NULL;
      }
      img->dados[i] = (unsigned char)val;
    }
  }

  fclose(fp);
  return img;
}

int salvar_pgm(const char *caminho, const Imagem *img, int binario) {
  FILE *fp = fopen(caminho, binario ? "wb" : "w");
  int i, total;

  if (!fp || !img) {
    return 0;
  }

  total = img->larg * img->alt;
  if (binario) {
    fprintf(fp, "P5\n%d %d\n%d\n", img->larg, img->alt, img->maxval);
    fwrite(img->dados, 1, (size_t)total, fp);
  } else {
    fprintf(fp, "P2\n%d %d\n%d\n", img->larg, img->alt, img->maxval);
    for (i = 0; i < total; i++) {
      fprintf(fp, "%d", img->dados[i]);
      if ((i + 1) % img->larg == 0) {
        fprintf(fp, "\n");
      } else {
        fprintf(fp, " ");
      }
    }
  }

  fclose(fp);
  return 1;
}