# Sistema de Triagem Clínica — CRUD com TAD e Lista Encadeada em C

## Sobre o Projeto
Este projeto é um sistema de gerenciamento e triagem de pacientes desenvolvido em linguagem C, refatorado de um modelo monolítico com vetores estáticos para uma arquitetura modular baseada em **Tipo Abstrato de Dados (TAD)** e **Lista Encadeada Simples**.

A estrutura separa a interface pública (`paciente.h`), a implementação encapsulada com alocação dinâmica de memória (`paciente.c`) e a camada de interação com o usuário (`main.c`), ocultando os ponteiros internos e eliminando o limite fixo de cadastros. Além do armazenamento dinâmico, o sistema gera laudos clínicos automatizados com indicadores de saúde.

## Estrutura do Projeto
- **`paciente.h`:** Interface pública do TAD, contendo a definição da `struct Paciente`, o ponteiro opaco `Lista*` e os protótipos das operações.
- **`paciente.c`:** Implementação interna dos nós encadeados (`struct no`), gerenciamento de memória dinâmica (`malloc` e `free`), regras de triagem clínica e operações de CRUD.
- **`main.c`:** Menu interativo no terminal e leitura dos dados de entrada.

## Funcionalidades
- **Cadastrar Novo Paciente:** Alocação dinâmica de um novo nó na lista encadeada com validação de ID único (impede cadastros duplicados) e capacidade ilimitada conforme a memória disponível.
- **Buscar Paciente por ID:** Localiza um paciente específico na lista e exibe sua ficha clínica individual.
- **Listar Todos os Pacientes:** Percorre a lista encadeada exibindo o laudo completo de cada paciente cadastrado:
  - Cálculo automático do **IMC** e classificação (*Baixo Peso*, *Peso Normal*, *Excesso de Peso*, *Obesidade*, *Obesidade Extrema*).
  - Classificação da **Pressão Arterial** com sistema de bandeiras (*Normal: bandeira verde*, *Pré-Hipertensão: bandeira amarela*, *Hipertensão: bandeira vermelha*).
  - Cálculo dinâmico da **Idade** a partir da data de nascimento.
  - Classificação da **Glicemia em Jejum** (*Hipoglicemia*, *Glicemia Normal*, *Pré-diabetes*, *Possível diabetes*).
- **Deletar Paciente:** Remove o nó correspondente ao ID informado, religa os ponteiros da lista e libera a memória alocada com `free`.
- **Modificar Dados do Paciente:** Busca o registro pelo ID e atualiza os dados clínicos (peso, altura, pressão, data de nascimento e glicemia), recalculando os indicadores na próxima consulta.
- **Liberação Segura de Memória:** Ao encerrar o programa, a função `destruir_lista` percorre e libera todos os nós alocados na *heap*.

## Ambiente de Desenvolvimento
O código foi desenvolvido e testado no **Visual Studio Code** em ambiente Windows, utilizando o compilador **GCC** (via pacote **MSYS2**).

## Como Compilar e Executar
Como o projeto é dividido em múltiplos arquivos (`.h` e `.c`), a compilação deve ser feita pelo terminal integrado do VS Code (`Ctrl + '`) integrando os dois arquivos-fonte:

1. **Compile o projeto:**
   ```bash
   gcc main.c paciente.c -o clinica
   ```

2. **Execute o programa:**
   - **No Windows (PowerShell / CMD):**
     ```powershell
     .\clinica.exe
     ```
   - **No Linux / macOS:**
     ```bash
     ./clinica
     ```

3. Interaja com o menu numérico (opções `1` a `6`) diretamente pelo terminal.

---

## Equipe — Universidade Federal do Maranhão (UFMA)

| Nome Completo | Curso | Matrícula |
| :--- | :--- | :--- |
| **Adrean Israel Alves de Oliveira** | Ciência e Tecnologia (CCET/UFMA) | `20250037310` |
| **Jeisyely Paloma de Andrade Cunha** | Engenharia Ambiental e Sanitária (CCET/UFMA) | `20240000853` |
| **Ricardo Vinicius Penha Cateb** | Ciência e Tecnologia (CCET/UFMA) | `20260045899` |