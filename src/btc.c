/*********************************************************/
/* Aluno: Felipe Dias da Cunha Soares                    */
/* Matricula: 20261045050531                             */
/* Avaliacao 04: Trabalho Final                          */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira            */
/* Compilador: gcc (MinGW-w64) versao 16.2.0             */
/*********************************************************/

#include <stdlib.h>
#include <math.h>
#include "btc.h"
#include "bitstream.h"

static int calcular_expoente(int lado) {
  int exp = 0;
  while (lado > 1) {
    lado >>= 1;
    exp++;
  }
  return exp;
}

static int potencia_de_dois(int n) {
  return n >= 2 && (n & (n - 1)) == 0;
}

int codificar_ambtc(const Imagem *img, const char *saida_bin, int tam_bloco) {
  BitStream *bs;
  int bx, by, i, j, m, q;
  double soma, media, soma_a, soma_b;
  unsigned char a, b, pix;
  unsigned char *mapa;

  if (!img || !validar_dimensao(img->larg, img->alt)) {
    return 0;
  }
  if (!potencia_de_dois(tam_bloco) || tam_bloco > img->larg) {
    return 0;
  }

  bs = abrir_bitstream_escrita(saida_bin);
  if (!bs) {
    return 0;
  }

  m = tam_bloco * tam_bloco;
  mapa = (unsigned char *)malloc((size_t)m);
  if (!mapa) {
    fechar_bitstream(bs);
    return 0;
  }

  escrever_bits(bs, (unsigned int)calcular_expoente(img->larg), 8);
  escrever_bits(bs, (unsigned int)tam_bloco, 8);

  for (by = 0; by < img->alt; by += tam_bloco) {
    for (bx = 0; bx < img->larg; bx += tam_bloco) {
      soma = 0.0;
      for (i = 0; i < tam_bloco; i++) {
        for (j = 0; j < tam_bloco; j++) {
          pix = img->dados[(by + i) * img->larg + (bx + j)];
          soma += pix;
        }
      }
      media = soma / m;

      q = 0;
      soma_a = 0.0;
      soma_b = 0.0;
      for (i = 0; i < tam_bloco; i++) {
        for (j = 0; j < tam_bloco; j++) {
          pix = img->dados[(by + i) * img->larg + (bx + j)];
          if ((double)pix >= media) {
            mapa[i * tam_bloco + j] = 1;
            soma_a += pix;
            q++;
          } else {
            mapa[i * tam_bloco + j] = 0;
            soma_b += pix;
          }
        }
      }

      if (q == m || q == 0) {
        a = (unsigned char)round(media);
        b = a;
      } else {
        a = (unsigned char)round(soma_a / q);
        b = (unsigned char)round(soma_b / (m - q));
      }

      escrever_bits(bs, a, 8);
      escrever_bits(bs, b, 8);
      for (i = 0; i < m; i++) {
        escrever_bit(bs, mapa[i]);
      }
    }
  }

  free(mapa);
  fechar_bitstream(bs);
  return 1;
}

Imagem *decodificar_ambtc(const char *entrada_bin) {
  BitStream *bs = abrir_bitstream_leitura(entrada_bin);
  int exp, lado, tam_bloco, bx, by, i, j, bit;
  unsigned char a, b;
  Imagem *img;

  if (!bs) {
    return NULL;
  }

  exp = (int)ler_bits(bs, 8);
  tam_bloco = (int)ler_bits(bs, 8);
  lado = 1 << exp;

  if (!validar_dimensao(lado, lado) || !potencia_de_dois(tam_bloco)) {
    fechar_bitstream(bs);
    return NULL;
  }

  img = criar_imagem(lado, lado, 255);
  if (!img) {
    fechar_bitstream(bs);
    return NULL;
  }

  for (by = 0; by < lado; by += tam_bloco) {
    for (bx = 0; bx < lado; bx += tam_bloco) {
      a = (unsigned char)ler_bits(bs, 8);
      b = (unsigned char)ler_bits(bs, 8);
      for (i = 0; i < tam_bloco; i++) {
        for (j = 0; j < tam_bloco; j++) {
          bit = ler_bit(bs);
          img->dados[(by + i) * lado + (bx + j)] = (bit == 1) ? a : b;
        }
      }
    }
  }

  fechar_bitstream(bs);
  return img;
}