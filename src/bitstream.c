/*********************************************************/
/* Alunos:                                               */
/*   Felipe Dias da Cunha Soares - 20261045050531        */
/*   Ryan Felipe - 20261045050361                        */
/*   William Alves - 20261045050388                      */
/* Avaliacao 04: Trabalho Final                          */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira            */
/* Compilador: gcc (MinGW-w64) versao 16.2.0             */
/*********************************************************/

#include <stdlib.h>
#include "bitstream.h"

BitStream *abrir_bitstream_escrita(const char *caminho) {
  BitStream *bs = (BitStream *)malloc(sizeof(BitStream));
  if (!bs) {
    return NULL;
  }
  bs->fp = fopen(caminho, "wb");
  if (!bs->fp) {
    free(bs);
    return NULL;
  }
  bs->buffer = 0;
  bs->cont_bits = 0;
  bs->modo_escrita = 1;
  return bs;
}

BitStream *abrir_bitstream_leitura(const char *caminho) {
  BitStream *bs = (BitStream *)malloc(sizeof(BitStream));
  if (!bs) {
    return NULL;
  }
  bs->fp = fopen(caminho, "rb");
  if (!bs->fp) {
    free(bs);
    return NULL;
  }
  bs->buffer = 0;
  bs->cont_bits = 0;
  bs->modo_escrita = 0;
  return bs;
}

void escrever_bit(BitStream *bs, int bit) {
  bs->buffer = (unsigned char)((bs->buffer << 1) | (bit & 1));
  bs->cont_bits++;
  if (bs->cont_bits == 8) {
    fwrite(&bs->buffer, 1, 1, bs->fp);
    bs->buffer = 0;
    bs->cont_bits = 0;
  }
}

void escrever_bits(BitStream *bs, unsigned int valor, int qtd_bits) {
  int i;
  for (i = qtd_bits - 1; i >= 0; i--) {
    escrever_bit(bs, (valor >> i) & 1);
  }
}

int ler_bit(BitStream *bs) {
  int bit;
  if (bs->cont_bits == 0) {
    if (fread(&bs->buffer, 1, 1, bs->fp) != 1) {
      return -1;
    }
    bs->cont_bits = 8;
  }
  bs->cont_bits--;
  bit = (bs->buffer >> bs->cont_bits) & 1;
  return bit;
}

unsigned int ler_bits(BitStream *bs, int qtd_bits) {
  unsigned int valor = 0;
  int i, bit;
  for (i = 0; i < qtd_bits; i++) {
    bit = ler_bit(bs);
    if (bit < 0) {
      return 0;
    }
    valor = (valor << 1) | (unsigned int)bit;
  }
  return valor;
}

void fechar_bitstream(BitStream *bs) {
  if (!bs) {
    return;
  }
  if (bs->modo_escrita && bs->cont_bits > 0) {
    bs->buffer = (unsigned char)(bs->buffer << (8 - bs->cont_bits));
    fwrite(&bs->buffer, 1, 1, bs->fp);
  }
  fclose(bs->fp);
  free(bs);
}