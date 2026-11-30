#include <stdio.h>
#include "paciente.h"

void ler_dados_clinicos(Paciente *p) {
    printf("Digite o peso (Apenas numeros): ");
    scanf("%f", &p->peso);

    printf("Digite a altura do paciente (ex: 1.70): ");
    scanf("%f", &p->altura);

    printf("Digite a pressao sistolica (ex: 120): ");
    scanf("%d", &p->sistolica);

    printf("Digite a pressao diastolica (ex: 80): ");
    scanf("%d", &p->diastolica);

    printf("Digite a data de nascimento (DD MM AAAA, com espacos): ");
    scanf("%d %d %d", &p->dia, &p->mes, &p->ano);

    printf("Insira a glicemia em jejum (mg/dL): ");
    scanf("%f", &p->glicemia);
}

int main(void) {
    Lista *clinica = criar_lista();
    if (clinica == NULL) {
        printf("Erro critico ao inicializar o sistema.\n");
        return 1;
    }

    int opcao = 0;

    do {
        printf("\n=--- Menu da Clinica (TAD Lista Encadeada) ---=\n");
        printf("1. Cadastrar novo paciente\n");
        printf("2. Buscar paciente por ID\n");
        printf("3. Listar todos os pacientes\n");
        printf("4. Deletar paciente\n");
        printf("5. Modificar dado(s) de paciente\n");
        printf("6. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            Paciente novo;
            printf("\nDigite o ID do novo paciente (Apenas numeros): ");
            scanf("%d", &novo.id);

            if (buscar_paciente(clinica, novo.id) != NULL) {
                printf("\nErro: O ID %d ja esta cadastrado no sistema!\n", novo.id);
            } else {
                ler_dados_clinicos(&novo);
                int status = inserir_paciente(clinica, novo);
                if (status == 1) {
                    printf("\nPaciente cadastrado com sucesso!\n");
                } else {
                    printf("\nErro ao alocar memoria para o paciente!\n");
                }
            }
        }

        else if (opcao == 2) {
            if (lista_vazia(clinica)) {
                printf("\nNao ha pacientes cadastrados.\n");
            } else {
                int id_busca;
                printf("\nDigite o ID do paciente que deseja buscar: ");
                scanf("%d", &id_busca);

                Paciente *encontrado = buscar_paciente(clinica, id_busca);
                if (encontrado != NULL) {
                    exibir_ficha_paciente(encontrado);
                } else {
                    printf("\nErro: Paciente com ID %d nao encontrado!\n", id_busca);
                }
            }
        }

        else if (opcao == 3) {
            listar_pacientes(clinica);
        }
        else if (opcao == 4) {
            if (lista_vazia(clinica)) {
                printf("\nNao ha pacientes cadastrados para excluir.\n");
            } else {
                int id_busca;
                printf("\nDigite o ID do paciente que deseja deletar: ");
                scanf("%d", &id_busca);

                if (remover_paciente(clinica, id_busca)) {
                    printf("\nPaciente deletado com sucesso!\n");
                } else {
                    printf("\nErro: Paciente nao encontrado!\n");
                }
            }
        }

        else if (opcao == 5) {
            if (lista_vazia(clinica)) {
                printf("\nNao ha pacientes cadastrados para modificar.\n");
            } else {
                int id_busca;
                printf("\nDigite o ID do paciente que deseja atualizar: ");
                scanf("%d", &id_busca);

                Paciente *atual = buscar_paciente(clinica, id_busca);
                if (atual != NULL) {
                    Paciente editado = *atual;
                    printf("\nAtualizando paciente ID %d (Peso atual: %.2f kg | Altura: %.2f m)\n",
                           atual->id, atual->peso, atual->altura);
                    ler_dados_clinicos(&editado);
                    atualizar_paciente(clinica, id_busca, editado);
                    printf("\nDados atualizados com sucesso!\n");
                } else {
                    printf("\nErro: Paciente nao encontrado!\n");
                }
            }
        }
        
        else if (opcao == 6) {
            printf("\nLiberando memoria e saindo do sistema... Ate logo!\n");
        }
        else {
            printf("\nOpcao invalida! Tente novamente.\n");
        }

    } while (opcao != 6);

    destruir_lista(clinica);
    return 0;
}