#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[100];
    char telefone[20];
    char email[100];
} Contato;

void criar_contato(Contato *contatos, int indice);
void exibir_contato(Contato contato);
int buscar_contato(Contato *contatos, int quantidade, char nome[]);
int validar_email(char email[]);
void listar_todos(Contato *contatos, int quantidade);
void liberar_memoria(Contato *contatos);
int contar_contatos(int quantidade);

int main() {

    Contato *contatos = NULL;
    int quantidade = 0;
    int opcao;
    char nome[100];
    int indice, i;

    do {

        printf("\n===== GERENCIADOR DE CONTATOS =====\n");
        printf("1 - Adicionar contato\n");
        printf("2 - Listar contatos\n");
        printf("3 - Buscar contato\n");
        printf("4 - Remover contato\n");
        printf("5 - Contar contatos\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {

        case 1:
            quantidade++;
            contatos = (Contato *) realloc(contatos, quantidade * sizeof(Contato));
            if(contatos == NULL) {
                printf("Erro de memoria!\n");
                return 1;
            }
            criar_contato(contatos, quantidade - 1);
            break;

        case 2:
            listar_todos(contatos, quantidade);
            break;

        case 3:
            printf("Digite o nome: ");
            fgets(nome, 100, stdin);
            nome[strcspn(nome, "\n")] = '\0';

            indice = buscar_contato(contatos, quantidade, nome);

            if(indice != -1)
                exibir_contato(contatos[indice]);
            else
                printf("Contato nao encontrado!\n");
            break;

        case 4:

            printf("Digite o nome do contato: ");
            fgets(nome, 100, stdin);
            nome[strcspn(nome, "\n")] = '\0';
            indice = buscar_contato(contatos, quantidade, nome);

            if(indice == -1) {
                printf("Contato nao encontrado!\n");

            } else {
                for(i = indice; i < quantidade - 1; i++) {
                    contatos[i] = contatos[i + 1];
                }
                quantidade--;
                contatos = (Contato *) realloc(contatos, quantidade * sizeof(Contato));
                printf("Contato removido com sucesso!\n");
            }
            break;

        case 5:
            printf("Total de contatos: %d\n", contar_contatos(quantidade));
            break;

        case 0:
            liberar_memoria(contatos);
            printf("Programa encerrado!\n");
            break;
        default:
            printf("Opcao invalida!\n");
        }

    } while(opcao != 0);

    return 0;
}

void criar_contato(Contato *contatos, int indice) {

    printf("Nome: ");
    fgets(contatos[indice].nome, 100, stdin);
    contatos[indice].nome[strcspn(contatos[indice].nome, "\n")] = '\0';

    printf("Telefone: ");
    fgets(contatos[indice].telefone, 20, stdin);
    contatos[indice].telefone[strcspn(contatos[indice].telefone, "\n")] = '\0';

    do {

        printf("Email: ");
        fgets(contatos[indice].email, 100, stdin);
        contatos[indice].email[strcspn(contatos[indice].email, "\n")] = '\0';

        if(!validar_email(contatos[indice].email))
            printf("Email invalido! Digite novamente.\n");

    } while(!validar_email(contatos[indice].email));

}

void exibir_contato(Contato contato) {
    printf("\n-------------------------\n");
    printf("Nome: %s\n", contato.nome);
    printf("Telefone: %s\n", contato.telefone);
    printf("Email: %s\n", contato.email);

}

int buscar_contato(Contato *contatos, int quantidade, char nome[]) {
    int i;
    for(i = 0; i < quantidade; i++) {
        if(strcmp(contatos[i].nome, nome) == 0)
            return i;
    }

    return -1;

}


int validar_email(char email[]) {

    if(strchr(email, '@') != NULL)
        return 1;
    return 0;

}
void listar_todos(Contato *contatos, int quantidade) {

    int i;

    if(quantidade == 0) {
        printf("Nenhum contato cadastrado!\n");
        return;
    }

    for(i = 0; i < quantidade; i++) {
        exibir_contato(contatos[i]);
    }

}

void liberar_memoria(Contato *contatos) {

    free(contatos);

}
int contar_contatos(int quantidade) {
    return quantidade;
}