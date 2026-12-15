/*********************************************************/
/* Alunos:                                               */
/*   Felipe Dias da Cunha Soares - 20261045050531        */
/*   Ryan Felipe - 20261045050361                        */
/*   William Alves - 20261045050388                      */
/* Avaliacao 04: Trabalho Final                          */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira            */
/* Compilador: gcc (MinGW-w64) versao 16.2.0             */
/*********************************************************/

#ifndef BITSTREAM_H
#define BITSTREAM_H

#include <stdio.h>

typedef struct {
  FILE *fp;
  unsigned char buffer;
  int cont_bits;
  int modo_escrita;
} BitStream;

BitStream *abrir_bitstream_escrita(const char *caminho);
BitStream *abrir_bitstream_leitura(const char *caminho);
void escrever_bit(BitStream *bs, int bit);
void escrever_bits(BitStream *bs, unsigned int valor, int qtd_bits);
int ler_bit(BitStream *bs);
unsigned int ler_bits(BitStream *bs, int qtd_bits);
void fechar_bitstream(BitStream *bs);

#endif