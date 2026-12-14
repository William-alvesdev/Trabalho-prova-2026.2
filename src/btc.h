/***************************************************/
/* Aluno: Felipe Dias da Cunha Soares              */
/* Matricula: SUA_MATRICULA                        */
/* Avaliacao 04: Trabalho Final                    */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira      */
/* Compilador: gcc (MinGW/Linux) versao 13.2.0     */
/***************************************************/

#ifndef BTC_H
#define BTC_H

#include "pgm.h"

int codificar_ambtc(const Imagem *img, const char *saida_bin, int tam_bloco);
Imagem *decodificar_ambtc(const char *entrada_bin);

#endif