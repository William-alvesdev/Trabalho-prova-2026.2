/*********************************************************/
/* Aluno: Felipe Dias da Cunha Soares                    */
/* Matricula: 20261045050531                             */
/* Avaliacao 04: Trabalho Final                          */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira            */
/* Compilador: gcc (MinGW-w64) versao 16.2.0             */
/*********************************************************/

#ifndef BTC_H
#define BTC_H

#include "pgm.h"

int codificar_ambtc(const Imagem *img, const char *saida_bin, int tam_bloco);
Imagem *decodificar_ambtc(const char *entrada_bin);

#endif