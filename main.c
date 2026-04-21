#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct NoFila {
    int senha;
    char pedido[50];
    int valor;
    struct NoFila *proximo;
};

struct Fila {
    struct NoFila *inicio;
    struct NoFila *fim;
};

struct NoPilha {
    char produto[50];
    struct NoPilha *proximo;
};

struct Pilha {
    struct NoPilha *topo;
};

void inicializarFila(struct Fila *f);
void inicializarPilha(struct Pilha *p);
void push(struct Pilha *p, char produto[]);
char* pop(struct Pilha *p);
void enqueue(struct Fila *f, int senha, char pedido[], int valor);
char* dequeue(struct Fila *f);
void exibirPedidos(struct Fila *f);
void limparFila(struct Fila *f, int totalDia);
int obterIngredientes(char pedido[], char *receita[]);
bool verificarPedido(struct Pilha *p, char *receita[], int total);
void menuMontagem(struct Pilha *p);
void montarPedido(struct Fila *f, int *totalGanho);
void menu(int *escolha);
void gerarRecibo(int senha, char pedido[], int valor);
void mostrarRecibo(int senha, char pedido[], int valor);
void adicionarPedidoAFila(struct Fila *f);

void inicializarFila(struct Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

void inicializarPilha(struct Pilha *p) {
    p->topo = NULL;
}

void limparFila(struct Fila *f, int totalDia) {
    printf("\n========================================");
    printf("\n       RELATÓRIO DE FECHAMENTO         ");
    printf("\n========================================");
    printf("\n FATURAMENTO TOTAL: R$ %d,00", totalDia);
    printf("\n========================================\n");

    printf("\nObrigado por ter usado nosso programa!\n");
    while (f->inicio != NULL) {
        char *temp = dequeue(f);
        free(temp);
    }
}

void push(struct Pilha *p, char produto[]) {
    struct NoPilha *temp = malloc(sizeof(struct NoPilha));
    if (temp == NULL) return;

    strcpy(temp->produto, produto);
    temp->proximo = p->topo;
    p->topo = temp;
}

char* pop(struct Pilha *p) {
    if (p->topo == NULL) return NULL;

    struct NoPilha *temp = p->topo;
    char *produtoRetorno = malloc(50 * sizeof(char));
    if (produtoRetorno != NULL) {
        strcpy(produtoRetorno, temp->produto);
    }

    p->topo = temp->proximo;
    free(temp);
    return produtoRetorno;
}

void enqueue(struct Fila *f, int senha, char pedido[], int valor) {
    struct NoFila *temp = malloc(sizeof(struct NoFila));
    if (temp == NULL) return;

    strcpy(temp->pedido, pedido);
    temp->senha = senha;
    temp->valor = valor;
    temp->proximo = NULL;

    if (f->fim == NULL) {
        f->inicio = temp;
    } else {
        f->fim->proximo = temp;
    }
    f->fim = temp;
}

char* dequeue(struct Fila *f) {
    if (f->inicio == NULL) return NULL;

    struct NoFila *temp = f->inicio;
    char *pedidoRetorno = malloc(50 * sizeof(char));
    strcpy(pedidoRetorno, temp->pedido);

    f->inicio = temp->proximo;
    if (f->inicio == NULL) f->fim = NULL;

    free(temp);
    return pedidoRetorno;
}

void exibirPedidos(struct Fila *f) {
    struct NoFila *atual = f->inicio;
    printf("\n======== Pedidos na Fila ========\n");
    if (atual == NULL) {
        printf("Fila Vazia.\n");
    } else {
        while (atual != NULL) {
            printf("Senha: [%d] Pedido: %s\n", atual->senha, atual->pedido);
            atual = atual->proximo;
        }
    }
    printf("=================================\n\n");
}

int obterIngredientes(char pedido[], char *receita[]) {
    // Definimos a receita: o último ingrediente do array será o topo da pilha
    if (strcmp(pedido, "X-Burger") == 0) {
        receita[0] = "Pão";
        receita[1] = "Carne";
        receita[2] = "Queijo";
        receita[3] = "Pão";
        return 4;
    }
    // Caso queira adicionar mais lanches:
    if (strcmp(pedido, "X-Salada") == 0) {
        receita[0] = "Pão";
        receita[1] = "Carne";
        receita[2] = "Salada";
        receita[3] = "Pão";
        return 4;
    }
    return 0;
}

bool verificarPedido(struct Pilha *p, char *receita[], int total) {
    for (int i = total - 1; i >= 0; i--) {
        char *ingredienteNoTopo = pop(p);
        if (ingredienteNoTopo == NULL || strcmp(ingredienteNoTopo, receita[i]) != 0) {
            if (ingredienteNoTopo) free(ingredienteNoTopo);
            return false;
        }
        free(ingredienteNoTopo);
    }
    return (p->topo == NULL);
}

void menuMontagem(struct Pilha *p) {
    int escolha = 0;
    while (true) {
        printf("\nADICIONAR: 1.Pão | 2.Carne | 3.Queijo | 4.Salada | 5.Finalizar\n|> ");
        scanf("%d", &escolha);
        if (escolha == 1) push(p, "Pão");
        else if (escolha == 2) push(p, "Carne");
        else if (escolha == 3) push(p, "Queijo");
        else if (escolha == 4) push(p, "Salada");
        else if (escolha == 5) break;
    }
}

void montarPedido(struct Fila *f, int *totalGanho) {
    if (f->inicio == NULL) {
        printf("\nNenhum pedido na fila para montar!\n\n");
        return;
    }

    struct NoFila *noAtual = f->inicio;
    struct Pilha montagemAtual;
    inicializarPilha(&montagemAtual);

    char *receita[10];
    int total = obterIngredientes(noAtual->pedido, receita);

    if (total == 0) {
        printf("\nReceita não encontrada para: %s. Removendo...\n", noAtual->pedido);
        free(dequeue(f));
        return;
    }

    printf("\n>>> MONTANDO SENHA %d: %s <<<\n", noAtual->senha, noAtual->pedido);
    printf("Siga a ordem: ");
    for (int i = 0; i < total; i++) printf("[%s] ", receita[i]);
    printf("\n");

    while (true) {
        menuMontagem(&montagemAtual);
        if (verificarPedido(&montagemAtual, receita, total)) {
            printf("\nSUCESSO: Montagem correta!\n");

            *totalGanho += noAtual-> valor;

            mostrarRecibo(noAtual->senha, noAtual->pedido, noAtual->valor);
            free(dequeue(f));
            break;
        } else {
            printf("\nERRO: Montagem incorreta! Tente novamente.\n");
            while(montagemAtual.topo != NULL) free(pop(&montagemAtual));
        }
    }
}

void menu(int *escolha) {
    printf("\n========> HAMBURGUERIA TRADICIONAL BRASILEIRA DA SILVA <=========\n");
    printf("1. Adicionar Pedido na Fila\n");
    printf("2. Checar Fila\n");
    printf("3. Montar Pedido\n");
    printf("4. Sair\n|> ");
    scanf("%d", escolha);
}

void gerarRecibo(int senha, char pedido[], int valor) {
    printf("\n--- RECIBO GERADO ---");
    printf("\nSenha: %d | Item: %s | Valor: R$ %d,00", senha, pedido, valor);
    printf("\n---------------------\n");
}

void mostrarRecibo(int senha, char pedido[], int valor) {
    printf("\n========================================");
    printf("\n       RECIBO DE PAGAMENTO - FINAL      ");
    printf("\n========================================");
    printf("\n ID do Pedido: %03d", senha);
    printf("\n Item Consumido:  %s", pedido);
    printf("\n Total Pago:      R$ %d,00", valor);
    printf("\n========================================\n");
    printf("     Obrigado e volte sempre! \n\n");
}

void adicionarPedidoAFila(struct Fila *f) {
    static int contadorSenha = 1;
    
    int tipo, valorTotal;
    char nomePedido[50];

    printf("\n--- Novo Pedido ---\n");

    printf("Escolha o lanche:\n");
    printf("1. X-Burger (R$ 20)\n");
    printf("2. X-Salada (R$ 15)\n");
    printf("|> ");
    scanf("%d", &tipo);

    switch(tipo) {
        case 1:
            strcpy(nomePedido, "X-Burger");
            valorTotal = 20;
            break;
        case 2:
            strcpy(nomePedido, "X-Salada");
            valorTotal = 15;
            break;
        default:
            printf("Opção inválida! Usando 'X-Burger' por padrão.\n");
            strcpy(nomePedido, "X-Burger");
            valorTotal = 20;
            break;
    }

    enqueue(f, contadorSenha, nomePedido, valorTotal);
    gerarRecibo(contadorSenha, nomePedido, valorTotal);
    
    printf("Pedido %d (%s) adicionado à fila!\n\n", contadorSenha, nomePedido);
    
    contadorSenha++;
}

int main() {
    struct Fila f;
    inicializarFila(&f);
    int escolha, faturamentoDia = 0;

    while (true) {
        menu(&escolha);
        if (escolha == 1){
            adicionarPedidoAFila(&f);
        } else if (escolha == 2){
            exibirPedidos(&f);
        } else if (escolha == 3){
            montarPedido(&f, &faturamentoDia);
        } else if (escolha == 4){
            limparFila(&f, faturamentoDia);
            break;
        } else{
            printf("Opção inválida!\n");
        }
    }
    return 0;
}
