#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include "arvore_rubro_negra.h"

int salvarArvore(const Arvore *arvore, const char *nomeArquivo);
int carregarArvore(Arvore *arvore, const char *nomeArquivo);
#endif
