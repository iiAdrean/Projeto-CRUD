#ifndef PACIENTE_H
#define PACIENTE_H


typedef struct {
    int id;
    float peso;
    float altura;
    int sistolica;
    int diastolica;
    float glicemia;
    int dia;
    int mes;
    int ano;
} Paciente;


typedef struct lista Lista;


Lista* criar_lista(void);
void destruir_lista(Lista *l);
int lista_vazia(Lista *l);


int inserir_paciente(Lista *l, Paciente p);
Paciente* buscar_paciente(Lista *l, int id);
int atualizar_paciente(Lista *l, int id, Paciente novos_dados);
int remover_paciente(Lista *l, int id);


void exibir_ficha_paciente(const Paciente *p);
void listar_pacientes(Lista *l);

#endif