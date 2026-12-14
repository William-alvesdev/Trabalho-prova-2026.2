/*********************************************************/
/* Aluno: Felipe Dias da Cunha Soares                    */
/* Matricula: 20261045050531                             */
/* Avaliacao 04: Trabalho Final                          */
/* 04.505.23 - 2026.2 - Prof. Daniel Ferreira            */
/* Compilador: gcc (MinGW-w64) versao 16.2.0             */
/*********************************************************/

#ifndef PGM_H
#define PGM_H

typedef struct {
  int larg;
  int alt;
  int maxval;
  unsigned char *dados;
} Imagem;

int validar_dimensao(int larg, int alt);
Imagem *criar_imagem(int larg, int alt, int maxval);
void liberar_imagem(Imagem *img);
Imagem *ler_pgm(const char *caminho);
int salvar_pgm(const char *caminho, const Imagem *img, int binario);

#endif