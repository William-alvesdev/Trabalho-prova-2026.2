/*********************************************************/
/* Alunos:                                               */
/*   Felipe Dias da Cunha Soares - 20261045050531        */
/*   Ryan Felipe - 20261045050361                        */
/*   William Alves - 20261045050388                      */
/* Avaliacao 04: Trabalho Final                          */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira            */
/* Compilador: gcc (MinGW-w64) versao 16.2.0             */
/*********************************************************/

#ifndef METRICAS_H
#define METRICAS_H

#include "pgm.h"

double calcular_mse(const Imagem *orig, const Imagem *rec);
double calcular_psnr(double mse);
long obter_tamanho_arquivo(const char *caminho);
double calcular_bpp(long bytes, int larg, int alt);

#endif
