#include <stdio.h>
#include <stdlib.h>
#include "paciente.h"

/* Estrutura interna do no (encapsulada, invisivel fora deste arquivo) */
typedef struct no {
    Paciente dados;
    struct no *prox;
} No;

struct lista {
    No *inicio;
};

Lista* criar_lista(void) {
    Lista *l = (Lista*) malloc(sizeof(Lista));
    if (l != NULL) {
        l->inicio = NULL;
    }
    return l;
}

int lista_vazia(Lista *l) {
    return (l == NULL || l->inicio == NULL);
}

/* Retorna: 1 = sucesso | 0 = ID duplicado | -1 = erro de memoria */
int inserir_paciente(Lista *l, Paciente p) {
    if (l == NULL) return -1;

    if (buscar_paciente(l, p.id) != NULL) {
        return 0;
    }

    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        return -1;
    }

    novo->dados = p;
    novo->prox = NULL;

    /* Insere no final para manter a ordem de cadastro */
    if (l->inicio == NULL) {
        l->inicio = novo;
    } else {
        No *atual = l->inicio;
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = novo;
    }

    return 1;
}

Paciente* buscar_paciente(Lista *l, int id) {
    if (lista_vazia(l)) return NULL;

    No *atual = l->inicio;
    while (atual != NULL) {
        if (atual->dados.id == id) {
            return &(atual->dados);
        }
        atual = atual->prox;
    }
    return NULL;
}

int atualizar_paciente(Lista *l, int id, Paciente novos_dados) {
    Paciente *p = buscar_paciente(l, id);
    if (p == NULL) {
        return 0;
    }

    novos_dados.id = id; /* Garante que o ID original nao seja alterado */
    *p = novos_dados;
    return 1;
}

int remover_paciente(Lista *l, int id) {
    if (lista_vazia(l)) return 0;

    No *ant = NULL;
    No *atual = l->inicio;

    while (atual != NULL && atual->dados.id != id) {
        ant = atual;
        atual = atual->prox;
    }

    if (atual == NULL) {
        return 0; /* Paciente nao encontrado */
    }

    if (ant == NULL) {
        l->inicio = atual->prox; /* Remove o primeiro no */
    } else {
        ant->prox = atual->prox; /* Remove no intermediario ou final */
    }

    free(atual);
    return 1;
}

void exibir_ficha_paciente(const Paciente *p) {
    if (p == NULL) return;

    float imc = p->peso / (p->altura * p->altura);

    printf("\n----------------------------------------\n");
    printf("Id: %d | Peso: %.2f kg | Altura: %.2f m\n", p->id, p->peso, p->altura);

    printf("IMC: %.2f -> ", imc);
    if (imc < 18.5f) {
        printf("BAIXO PESO\n");
    } else if (imc < 25.0f) {
        printf("PESO NORMAL\n");
    } else if (imc < 30.0f) {
        printf("EXCESSO DE PESO\n");
    } else if (imc < 35.0f) {
        printf("OBESIDADE\n");
    } else {
        printf("OBESIDADE EXTREMA\n");
    }

    printf("Pressao: %dx%d mmHg -> ", p->sistolica, p->diastolica);
    if (p->sistolica >= 140 || p->diastolica >= 90) {
        printf("[HIPERTENSAO: bandeira vermelha!]\n");
    } else if ((p->sistolica >= 121 && p->sistolica <= 139) ||
               (p->diastolica >= 81 && p->diastolica <= 89)) {
        printf("[PRE-HIPERTENSAO: bandeira amarela!]\n");
    } else {
        printf("[Pressao Normal: bandeira verde]\n");
    }

    int idade = 2026 - p->ano;
    if (p->mes > 10 || (p->mes == 10 && p->dia > 14)) {
        idade--;
    }
    printf("Idade: %d anos\n", idade);

    printf("Glicemia: %.2f mg/dL -> Classificacao: ", p->glicemia);
    if (p->glicemia < 70.0f) {
        printf("Hipoglicemia.\n");
    } else if (p->glicemia < 100.0f) {
        printf("Glicemia Normal.\n");
    } else if (p->glicemia < 126.0f) {
        printf("Pre-diabetes.\n");
    } else {
        printf("Possivel diabetes.\n");
    }
    printf("----------------------------------------\n");
}

void listar_pacientes(Lista *l) {
    if (lista_vazia(l)) {
        printf("\nNao ha pacientes cadastrados.\n");
        return;
    }

    No *atual = l->inicio;
    while (atual != NULL) {
        exibir_ficha_paciente(&(atual->dados));
        atual = atual->prox;
    }
}

void destruir_lista(Lista *l) {
    if (l == NULL) return;

    No *atual = l->inicio;
    while (atual != NULL) {
        No *temp = atual->prox;
        free(atual);
        atual = temp;
    }
    free(l);
}