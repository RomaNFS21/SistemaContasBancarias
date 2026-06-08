#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura do cliente com tamanho fixo
typedef struct {
    int numeroConta;
    char nome[50];
    float saldo;
    int ativo; // 1 = ativo, 0 = encerrado
} Cliente;

#define ARQUIVO_NOME "contas.bin"
#define TAM_NOME 50

// Funcao para cadastrar um novo cliente em uma posicao específica
int cadastrarCliente(FILE *fp, int posicao) {
    Cliente cliente;
    
    // Verificar se a posicao ja existe e tem cliente ativo
    Cliente clienteExistente;
    fseek(fp, posicao * sizeof(Cliente), SEEK_SET);
    fread(&clienteExistente, sizeof(Cliente), 1, fp);
    
    if (clienteExistente.ativo == 1) {
        printf("Erro: Posicao %d ja possui um cliente ativo.\n", posicao);
        return 0;
    }
    
    // Limpar dados
    cliente.numeroConta = 0;
    memset(cliente.nome, 0, TAM_NOME);
    cliente.saldo = 0.0;
    cliente.ativo = 0;
    
    printf("\n=== CADASTRAR NOVO CLIENTE ===\n");
    printf("Posicao: %d\n", posicao);
    
    printf("Numero da conta: ");
    scanf("%d", &cliente.numeroConta);
    
    // Verificar se numero da conta ja existe
    fseek(fp, 0, SEEK_SET);
    Cliente check;
    int i = 0;
    while (fread(&check, sizeof(Cliente), 1, fp) == 1) {
        if (check.ativo == 1 && check.numeroConta == cliente.numeroConta) {
            printf("Erro: Numero da conta %d ja existe!\n", cliente.numeroConta);
            return 0;
        }
        i++;
    }
    
    printf("Nome do cliente: ");
    scanf("%49s", cliente.nome); // Limita a 49 caracteres
    
    printf("Saldo inicial: ");
    scanf("%f", &cliente.saldo);
    
    cliente.ativo = 1;
    
    // Escrever na posicao específica
    fseek(fp, posicao * sizeof(Cliente), SEEK_SET);
    fwrite(&cliente, sizeof(Cliente), 1, fp);
    
    printf("Cliente cadastrado com sucesso na posicao %d!\n", posicao);
    return 1;
}

// Funcao para consultar um cliente pelo numero da conta
int consultarCliente(FILE *fp, int numeroConta) {
    fseek(fp, 0, SEEK_SET);
    Cliente cliente;
    
    while (fread(&cliente, sizeof(Cliente), 1, fp) == 1) {
        if (cliente.ativo == 1 && cliente.numeroConta == numeroConta) {
            printf("\n=== DADOS DO CLIENTE ===\n");
            printf("Numero da conta: %d\n", cliente.numeroConta);
            printf("Nome: %s\n", cliente.nome);
            printf("Saldo: R$ %.2f\n", cliente.saldo);
            return 1;
        }
    }
    
    printf("Cliente com conta %d nao encontrado.\n", numeroConta);
    return 0;
}

// Funcao para atualizar o saldo de um cliente
int atualizarSaldo(FILE *fp, int numeroConta) {
    fseek(fp, 0, SEEK_SET);
    Cliente cliente;
    int posicao = 0;
    
    while (fread(&cliente, sizeof(Cliente), 1, fp) == 1) {
        if (cliente.ativo == 1 && cliente.numeroConta == numeroConta) {
            printf("\n=== ATUALIZAR SALDO ===\n");
            printf("Numero da conta: %d\n", cliente.numeroConta);
            printf("Nome: %s\n", cliente.nome);
            printf("Saldo atual: R$ %.2f\n", cliente.saldo);
            
            float novoSaldo;
            printf("Novo saldo: ");
            scanf("%f", &novoSaldo);
            
            cliente.saldo = novoSaldo;
            
            // Escrever na mesma posicao
            fseek(fp, posicao * sizeof(Cliente), SEEK_SET);
            fwrite(&cliente, sizeof(Cliente), 1, fp);
            
            printf("Saldo atualizado com sucesso!\n");
            return 1;
        }
        posicao++;
    }
    
    printf("Cliente com conta %d nao encontrado.\n", numeroConta);
    return 0;
}

// Funcao para encerrar conta (remover cliente)
int encerrarConta(FILE *fp, int numeroConta) {
    fseek(fp, 0, SEEK_SET);
    Cliente cliente;
    int posicao = 0;
    
    while (fread(&cliente, sizeof(Cliente), 1, fp) == 1) {
        if (cliente.ativo == 1 && cliente.numeroConta == numeroConta) {
            printf("\n=== ENCERRAR CONTA ===\n");
            printf("Numero da conta: %d\n", cliente.numeroConta);
            printf("Nome: %s\n", cliente.nome);
            printf("Saldo: R$ %.2f\n", cliente.saldo);
            
            printf("Deseja encerrar esta conta? (1-sim/0-nao): ");
            int confirmacao;
            scanf("%d", &confirmacao);
            
            if (confirmacao == 1) {
                cliente.ativo = 0;
                
                // Escrever na mesma posicao
                fseek(fp, posicao * sizeof(Cliente), SEEK_SET);
                fwrite(&cliente, sizeof(Cliente), 1, fp);
                
                printf("Conta encerrada com sucesso!\n");
                return 1;
            }
            printf("Conta nao foi encerrada.\n");
            return 0;
        }
        posicao++;
    }
    
    printf("Cliente com conta %d nao encontrado.\n", numeroConta);
    return 0;
}

// Funcao para listar todos os clientes
void listarTodosClientes(FILE *fp) {
    fseek(fp, 0, SEEK_SET);
    Cliente cliente;
    int posicao = 0;
    int encontrado = 0;
    
    printf("\n=== LISTA DE TODOS OS CLIENTES ===\n");
    printf("Posicao | Conta | Nome | Saldo | Status\n");
    printf("------------------------------------------------------------\n");
    
    while (fread(&cliente, sizeof(Cliente), 1, fp) == 1) {
        if (cliente.ativo == 1) {
            printf("%7d | %5d | %s | R$ %.2f | ATIVO\n", 
                   posicao, cliente.numeroConta, cliente.nome, cliente.saldo);
            encontrado = 1;
        }
        posicao++;
    }
    
    if (!encontrado) {
        printf("Nenhum cliente ativo encontrado.\n");
    }
    printf("------------------------------------------------------------\n");
}

// Funcao principal com menu
int main() {
    FILE *fp;
    int opcao;
    
    // Abrir arquivo binario para leitura e escrita, criando se nao existir
    fp = fopen(ARQUIVO_NOME, "r+b");
    if (fp == NULL) {
        fp = fopen(ARQUIVO_NOME, "w+b");
        if (fp == NULL) {
            printf("Erro ao criar arquivo!\n");
            return 1;
        }
        // Inicializar arquivo com registros vazios
        Cliente clienteInicial;
        clienteInicial.numeroConta = 0;
        memset(clienteInicial.nome, 0, TAM_NOME);
        clienteInicial.saldo = 0.0;
        clienteInicial.ativo = 0;
        
        // Criar 10 registros inicialmente
        for (int i = 0; i < 10; i++) {
            fwrite(&clienteInicial, sizeof(Cliente), 1, fp);
        }
    }
    
    do {
        printf("\n=== SISTEMA DE MANUTENCAO DE CONTAS ===\n");
        printf("1. Cadastrar um novo cliente em uma posicao específica\n");
        printf("2. Consultar um cliente pelo numero da conta\n");
        printf("3. Atualizar o saldo de um cliente\n");
        printf("4. Encerrar conta (remover cliente)\n");
        printf("5. Listar todos os clientes\n");
        printf("6. Restaurar a leitura do arquivo do inicio (rewind)\n");
        printf("7. Encerrar\n");
        printf("===========================================\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);
        
        switch (opcao) {
            case 1: {
                int posicao;
                printf("Digite a posicao para cadastro (0-9): ");
                scanf("%d", &posicao);
                if (posicao < 0 || posicao >= 10) {
                    printf("Posicao invalida! Use 0-9.\n");
                } else {
                    cadastrarCliente(fp, posicao);
                }
                break;
            }
            case 2: {
                int numeroConta;
                printf("Digite o numero da conta: ");
                scanf("%d", &numeroConta);
                consultarCliente(fp, numeroConta);
                break;
            }
            case 3: {
                int numeroConta;
                printf("Digite o numero da conta: ");
                scanf("%d", &numeroConta);
                atualizarSaldo(fp, numeroConta);
                break;
            }
            case 4: {
                int numeroConta;
                printf("Digite o numero da conta: ");
                scanf("%d", &numeroConta);
                encerrarConta(fp, numeroConta);
                break;
            }
            case 5: {
                listarTodosClientes(fp);
                break;
            }
            case 6: {
                // Restaurar a leitura do arquivo do inicio com rewind()
                rewind(fp);
                printf("Leitura restaurada para o inicio do arquivo.\n");
                printf("Listando todos os clientes novamente:\n");
                listarTodosClientes(fp);
                break;
            }
            case 7: {
                printf("Encerrando sistema...\n");
                break;
            }
            default: {
                printf("Opcao invalida! Escolha 1-7.\n");
            }
        }
    } while (opcao != 7);
    
    fclose(fp);
    return 0;
}