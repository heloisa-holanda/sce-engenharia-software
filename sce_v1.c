#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "sqlite3.h"

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

// Login:
// admin / 1234
// operador / 0000
//Comando pra atualizar o exectutavel 
//=> gcc.exe sce_v1.c sqlite3.o -o sce_v1.exe
//Comando pra rodar => .\sce_v1.exe

typedef struct produto {
    int codigo, quantidade;
    char nome[51];
    double preco;
    char fornecedor[21];
    struct produto *next;
} Produto;

int quantDeProduto = 0;
sqlite3 *db = NULL;

int adicionarFornecedorSeNecessario(const char *tabela) {
    char sql[150];
    sqlite3_stmt *stmt;
    int encontrou = 0;

    snprintf(sql, sizeof(sql), "PRAGMA table_info(%s);", tabela);

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("Erro ao verificar tabela: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char *nomeColuna = sqlite3_column_text(stmt, 1);

        if (nomeColuna != NULL &&
            strcmp((const char*)nomeColuna, "fornecedor") == 0) {
            encontrou = 1;
            break;
        }
    }

    sqlite3_finalize(stmt);

    if (encontrou) {
        return 1;
    }

    snprintf(sql, sizeof(sql),
        "ALTER TABLE %s ADD COLUMN fornecedor TEXT NOT NULL DEFAULT '';",
        tabela);

    char *errMsg = NULL;

    if (sqlite3_exec(db, sql, NULL, NULL, &errMsg) != SQLITE_OK) {
        printf("Erro ao adicionar fornecedor: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 0;
    }

    return 1;
}

int abrirBanco() {
    if (sqlite3_open("estoque.db", &db) != SQLITE_OK) {
        printf("Erro ao abrir banco!\n");
        return 0;
    }

    char *errMsg = NULL;

    const char *sqlProdutos =
        "CREATE TABLE IF NOT EXISTS produtos ("
        "codigo INTEGER PRIMARY KEY,"
        "nome TEXT NOT NULL,"
        "quantidade INTEGER NOT NULL,"
        "preco REAL NOT NULL,"
        "fornecedor TEXT NOT NULL DEFAULT '');";

    if (sqlite3_exec(db, sqlProdutos, NULL, NULL, &errMsg) != SQLITE_OK) {
        printf("Erro ao criar tabela produtos: %s\n", errMsg);
        sqlite3_free(errMsg);
        sqlite3_close(db);
        db = NULL;
        return 0;
    }

    /* Tabela que guarda o histórico de exclusões */
    const char *sqlExcluidos =
    "CREATE TABLE IF NOT EXISTS produtos_excluidos ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "codigo INTEGER NOT NULL,"
    "nome TEXT NOT NULL,"
    "quantidade INTEGER NOT NULL,"
    "preco REAL NOT NULL,"
    "fornecedor TEXT NOT NULL DEFAULT '',"
    "data_exclusao TEXT NOT NULL DEFAULT (datetime('now','localtime')));";

    if (sqlite3_exec(db, sqlExcluidos, NULL, NULL, &errMsg) != SQLITE_OK) {
        printf("Erro ao criar tabela produtos_excluidos: %s\n", errMsg);
        sqlite3_free(errMsg);
        sqlite3_close(db);
        db = NULL;
        return 0;
    }

    if (!adicionarFornecedorSeNecessario("produtos") ||
        !adicionarFornecedorSeNecessario("produtos_excluidos")) {
        sqlite3_close(db);
        db = NULL;
        return 0;
    }

    return 1;
}

// Le a senha sem mostrar os caracteres digitados.
void lerSenha(char senha[]) {
    int i = 0;
    int c;

#ifdef _WIN32
    while ((c = _getch()) != '\r') {
        if (c == '\b') {
            if (i > 0) {
                printf("\b \b");
                i--;
            }
        } else if (c == 0 || c == -32) {
            _getch();
        } else if (i < 9) {
            senha[i++] = (char)c;
            printf("*");
        }
    }
#else
    struct termios antigo, novo;

    if (tcgetattr(STDIN_FILENO, &antigo) == 0) {
        novo = antigo;
        novo.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &novo);

        while ((c = getchar()) != '\n' && c != EOF) {
            if (c == 127 || c == '\b') {
                if (i > 0) {
                    printf("\b \b");
                    i--;
                }
            } else if (i < 9) {
                senha[i++] = (char)c;
                printf("*");
            }
            fflush(stdout);
        }

        tcsetattr(STDIN_FILENO, TCSANOW, &antigo);
    } else {
        while ((c = getchar()) != '\n' && c != EOF) {
            if (i < 9) {
                senha[i++] = (char)c;
                printf("*");
            }
        }
    }
#endif

    senha[i] = '\0';
    printf("\n");
}

int realizarLogin() {
    char usuario[10];
    char senha[10];

    while (1) {
        printf("\n========== CONTROLE DE ESTOQUE ==========\n");

        printf("Usuario: ");
        scanf("%9s", usuario);

        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }

        printf("Senha: ");
        lerSenha(senha);

        if ((strcmp(usuario, "admin") == 0 ||
             strcmp(usuario, "Admin") == 0) &&
            strcmp(senha, "1234") == 0) {
            printf("\nLogin realizado com sucesso! Perfil: Administrador.\n");
            return 1;
        }

        else if ((strcmp(usuario, "operador") == 0 ||
                  strcmp(usuario, "Operador") == 0) &&
                 strcmp(senha, "0000") == 0) {
            printf("\nLogin realizado com sucesso! Perfil: Operador.\n");
            return 2;
        }

        else {
            printf("\nUsuario ou senha incorretos. Tente novamente.\n");
        }
    }
}

int menu(int perfil) {
    printf("\n=== ESTOQUE - PROTOTIPO V1 ===\n");

    if (perfil == 1) {
        printf("-> Perfil: Administrador\n");
    } else {
        printf("-> Perfil: Operador\n");
    }

    printf("1 - Cadastrar produto\n");
    printf("2 - Listar produtos\n");
    printf("3 - Buscar produto\n");

    if (perfil == 1) {
        printf("4 - Atualizar produto\n");
        printf("5 - Remover produto\n");
        printf("6 - Relatorio de produtos cadastrados\n");
        printf("7 - Relatorio de produtos excluidos\n");
    }

    printf("0 - Sair\n");
    printf("Opcao: ");

    int opcao;
    if (scanf("%d", &opcao) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        return -1;
    }
    return opcao;
}

void salvarProdutos(Produto *lista) {
    char *errMsg = NULL;

    if (sqlite3_exec(db, "DELETE FROM produtos;", NULL, NULL, &errMsg) != SQLITE_OK) {
        printf("Erro ao limpar produtos no banco: %s\n", errMsg);
        sqlite3_free(errMsg);
        return;
    }

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db,
            "INSERT INTO produtos (codigo, nome, quantidade, preco, fornecedor) "
            "VALUES (?, ?, ?, ?, ?);", -1, &stmt, NULL) != SQLITE_OK) {
        printf("Erro ao preparar insercao!\n");
        return;
    }

    Produto *aux = lista;

    while (aux != NULL) {
        sqlite3_bind_int(stmt, 1, aux->codigo);
        sqlite3_bind_text(stmt, 2, aux->nome, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 3, aux->quantidade);
        sqlite3_bind_double(stmt, 4, aux->preco);
        sqlite3_bind_text(stmt, 5, aux->fornecedor, -1, SQLITE_TRANSIENT);

        if (sqlite3_step(stmt) != SQLITE_DONE) {
            printf("Erro ao salvar produto: %s\n", sqlite3_errmsg(db));
        }

        sqlite3_reset(stmt);
        sqlite3_clear_bindings(stmt);
        aux = aux->next;
    }

    sqlite3_finalize(stmt);
    printf("Produtos salvos com sucesso!\n");
}

Produto* carregarProdutos() {
    Produto *lista = NULL;
    Produto *ultimo = NULL;

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db,
            "SELECT codigo, nome, quantidade, preco, fornecedor FROM produtos ORDER BY codigo;",
            -1, &stmt, NULL) != SQLITE_OK) {
        printf("Erro ao consultar produtos: %s\n", sqlite3_errmsg(db));
        return NULL;
    }

    while (quantDeProduto < 50 && sqlite3_step(stmt) == SQLITE_ROW) {
        Produto *novoProduto = malloc(sizeof(Produto));

        if (novoProduto == NULL) {
            printf("Erro de alocacao de memoria!\n");
            break;
        }

        novoProduto->codigo = sqlite3_column_int(stmt, 0);

        const unsigned char *nome = sqlite3_column_text(stmt, 1);

        if (nome != NULL) {
            strncpy(novoProduto->nome, (const char*)nome, 50);
            novoProduto->nome[50] = '\0';
        } else {
            novoProduto->nome[0] = '\0';
        }

        novoProduto->quantidade = sqlite3_column_int(stmt, 2);
        novoProduto->preco = sqlite3_column_double(stmt, 3);
        
        //Recupera o fornecedor quando for aberto novamente
        const unsigned char *fornecedor = sqlite3_column_text(stmt, 4);
        if (fornecedor != NULL) {
            strncpy(novoProduto->fornecedor, (const char*)fornecedor, 20);
            novoProduto->fornecedor[20] = '\0';
        } else {
            novoProduto->fornecedor[0] = '\0';
        }

        novoProduto->next = NULL;

        if (lista == NULL) {
            lista = novoProduto;
            ultimo = novoProduto;
        } else {
            ultimo->next = novoProduto;
            ultimo = novoProduto;
        }

        quantDeProduto++;
    }

    sqlite3_finalize(stmt);

    printf("\nProdutos carregados com sucesso! %d\n", quantDeProduto);

    return lista;
}

//Permite digitar nomes de fornecedores com espaços e limita digitar mais de 20 caracteres
void lerFornecedor(char fornecedor[]) {
    char entrada[256];
    int c;

    // Limpa o ENTER deixado pelo scanf anterior.
    while ((c = getchar()) != '\n' && c != EOF) {
    }

    while (1) {
        printf("Fornecedor: ");

        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            fornecedor[0] = '\0';
            return;
        }

        size_t tamanho = strcspn(entrada, "\n");
        int encontrouQuebra = (entrada[tamanho] == '\n');
        entrada[tamanho] = '\0';

        if (!encontrouQuebra) {
            while ((c = getchar()) != '\n' && c != EOF) {
            }
        }

        if (strlen(entrada) > 20) {
            printf("Fornecedor muito grande! Digite ate 20 caracteres.\n");
            continue;
        }

        strcpy(fornecedor, entrada);
        return;
    }
}

Produto* cadastrarProduto(Produto *lista) {
    if (quantDeProduto >= 50) {
        printf("Ops, limite de 50 produtos atingido, nao e possivel cadastrar mais produtos\n\n");
        return lista;
    }

    Produto *novoProduto = malloc(sizeof(Produto));

    if (novoProduto == NULL) {
        printf("Erro de alocacao de memoria!\n");
        return lista;
    }

    printf("\nCodigo: ");

    while (1) {
        while (scanf("%d", &novoProduto->codigo) != 1 ||
               novoProduto->codigo < 1 || novoProduto->codigo > 50) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            printf("Codigo invalido. Digite um codigo de 1 a 50: ");
        }

        Produto *aux = lista;

        while (aux != NULL && aux->codigo != novoProduto->codigo) {
            aux = aux->next;
        }

        if (aux == NULL) {
            break;
        } else {
            printf("Codigo ja existe. Digite um codigo diferente: ");
        }
    }

    printf("Nome: ");
    scanf(" %50[^\n]", novoProduto->nome);
    printf("Quantidade: ");

    while (scanf("%d", &novoProduto->quantidade) != 1 ||
           novoProduto->quantidade < 0 || novoProduto->quantidade > 65535) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        printf("Quantidade invalida. Digite um valor entre 0 e 65535: ");
    }

    printf("Preco: ");

    while (scanf("%lf", &novoProduto->preco) != 1 ||
           novoProduto->preco < 0 || novoProduto->preco > 999999.99) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        printf("Preco invalido. Digite um valor de 0 a 999999.99: ");
    }

    lerFornecedor(novoProduto->fornecedor);
    novoProduto->next = NULL;

    // Insere os produtos em ordem crescente de codigo.
    if (lista == NULL || novoProduto->codigo < lista->codigo) {
        novoProduto->next = lista;
        lista = novoProduto;
    } else {
        Produto *aux = lista;

        while (aux->next != NULL && aux->next->codigo < novoProduto->codigo) {
            aux = aux->next;
        }

        novoProduto->next = aux->next;
        aux->next = novoProduto;
    }

    quantDeProduto++;

    printf("\nProduto cadastrado com sucesso!\n");

    return lista;
}

void listarProdutos(Produto *lista) {
    if (lista == NULL) {
        printf("Nenhum produto cadastrado!\n");
        return;
    }

    Produto *aux = lista;

    printf("\n----------------------------------------------------------------------------------------");
    printf("\n%-10s %-30s %-20s %10s %12s\n", "Codigo", "Nome", "Fornecedor", "Qtd", "Preco");
    printf("----------------------------------------------------------------------------------------");

    while (aux != NULL) {
        printf("\n%-10d %-30.30s %-20.20s %10d %12.2f\n",
            aux->codigo,
            aux->nome,
            aux->fornecedor,
            aux->quantidade,
            aux->preco);

        aux = aux->next;
    }

    printf("----------------------------------------------------------------------------------------\n");

}

void registrarExclusao(Produto *p) {
    sqlite3_stmt *stmt;

    const char *sql =
    "INSERT INTO produtos_excluidos (codigo, nome, quantidade, preco, fornecedor) "
    "VALUES (?, ?, ?, ?, ?);";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("Erro ao preparar registro de exclusao: %s\n", sqlite3_errmsg(db));
        return;
    }

    sqlite3_bind_int(stmt, 1, p->codigo);
    sqlite3_bind_text(stmt, 2, p->nome, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, p->quantidade);
    sqlite3_bind_double(stmt, 4, p->preco);
    sqlite3_bind_text(stmt, 5, p->fornecedor, -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        printf("Erro ao registrar exclusao: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
}

Produto* removerProduto(Produto *lista) {
    int codigo;
    Produto *atual = lista;
    Produto *anterior = NULL;

    if (lista == NULL) {
        printf("\nNenhum produto cadastrado no estoque para excluir!\n");
        return lista;
    }

    listarProdutos(lista);

    printf("\nDigite o codigo do produto que deseja excluir: ");
    scanf("%d", &codigo);

    while (atual != NULL && atual->codigo != codigo) {
        anterior = atual;
        atual = atual->next;
    }

    char confirmacao;

    if (atual == NULL) {
        printf("Produto nao encontrado\n");

        printf("\nGostaria de tentar excluir novamente (S/N): ");
        scanf(" %c", &confirmacao);

        if (confirmacao == 'S' || confirmacao == 's') {
            return removerProduto(lista);
        }

        return lista;
    }

    printf("Produto encontrado:");
    printf("\nCodigo: %d\n", atual->codigo);
    printf("Nome: %s\n", atual->nome);
    printf("Fornecedor: %s\n", atual->fornecedor);
    printf("Deseja realmente excluir esse produto? (S/N): ");
    scanf(" %c", &confirmacao);

    if (confirmacao == 'S' || confirmacao == 's') {
        registrarExclusao(atual);   /* grava no histórico antes de apagar */

        if (anterior == NULL) {
            lista = atual->next;
        } else {
            anterior->next = atual->next;
        }

        free(atual);
        quantDeProduto--;

        printf("Produto excluido com sucesso!\n\n");
    } else {
        printf("Exclusao cancelada!\n\n");
    }

    return lista;
}

void atualizarProduto(Produto **lista) {
    int codigo;
    Produto *atual = *lista;

    if (*lista == NULL) {
        printf("\nNenhum produto cadastrado no estoque para atualizar!\n");
        return;
    }

    listarProdutos(*lista);

    printf("\nDigite o codigo do produto que deseja atualizar: ");
    scanf("%d", &codigo);

    while (atual != NULL && atual->codigo != codigo) {
        atual = atual->next;
    }

    if (atual == NULL) {
        printf("Produto com codigo %d nao encontrado.\n", codigo);

        char confirmacao;
        printf("\nGostaria de tentar atualizar novamente (S/N): ");
        scanf(" %c", &confirmacao);

        if (confirmacao == 'S' || confirmacao == 's') {
            atualizarProduto(lista);
        }

        return;
    }

    int opcao = -1;

    while (opcao != 0) {
        printf("\n=== ATUALIZAR PRODUTO ===\n");
        printf("1 - Codigo: %d\n", atual->codigo);
        printf("2 - Nome: %s\n", atual->nome);
        printf("3 - Quantidade: %d\n", atual->quantidade);
        printf("4 - Preco: R$ %.2f\n", atual->preco);
        printf("5 - Fornecedor: %s\n", atual->fornecedor);
        printf("0 - Voltar\n");
        printf("O que deseja alterar: ");

        if (scanf("%d", &opcao) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            opcao = -1;
        }

        switch (opcao) {
        case 1: {
            int novoCodigo;

            printf("Novo codigo: ");

            while (1) {
                while (scanf("%d", &novoCodigo) != 1 ||
                       novoCodigo < 1 || novoCodigo > 50) {
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF) {
                    }
                    printf("Codigo invalido. Digite um codigo de 1 a 50: ");
                }

                Produto *aux = *lista;

                while (aux != NULL &&
                       (aux == atual || aux->codigo != novoCodigo)) {
                    aux = aux->next;
                }

                if (aux == NULL) {
                    break;
                }

                printf("Codigo ja existe. Digite um codigo diferente: ");
            }

            atual->codigo = novoCodigo;

            // Retira o produto da lista para inseri-lo na posicao correta.
            Produto *anterior = NULL;
            Produto *aux = *lista;

            while (aux != atual) {
                anterior = aux;
                aux = aux->next;
            }

            if (anterior == NULL) {
                *lista = atual->next;
            } else {
                anterior->next = atual->next;
            }

            Produto *posicao = *lista;
            Produto *anteriorPosicao = NULL;

            while (posicao != NULL && posicao->codigo < atual->codigo) {
                anteriorPosicao = posicao;
                posicao = posicao->next;
            }

            if (anteriorPosicao == NULL) {
                atual->next = *lista;
                *lista = atual;
            } else {
                atual->next = posicao;
                anteriorPosicao->next = atual;
            }

            printf("Codigo atualizado com sucesso!\n");
            break;
        }

        case 2:
            printf("Novo nome: ");
            scanf(" %50[^\n]", atual->nome);
            printf("Nome atualizado com sucesso!\n");
            break;

        case 3:
            printf("Nova quantidade: ");

            while (scanf("%d", &atual->quantidade) != 1 ||
                   atual->quantidade < 0 || atual->quantidade > 65535) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF) {
                }
                printf("Quantidade invalida. Digite um valor entre 0 e 65535: ");
            }

            printf("Quantidade atualizada com sucesso!\n");
            break;

        case 4:
            printf("Novo preco: ");

            while (scanf("%lf", &atual->preco) != 1 ||
                   atual->preco < 0 || atual->preco > 999999.99) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF) {
                }
                printf("Preco invalido. Digite um valor de 0 a 999999.99: ");
            }

            printf("Preco atualizado com sucesso!\n");
            break;
        
        case 5:
            lerFornecedor(atual->fornecedor);
            printf("Fornecedor atualizado com sucesso!\n");
            break;

        case 0:
            break;

        default:
            printf("Opcao invalida! Tente novamente.\n");
        }
    }
}

void buscarProduto(Produto *lista) {
    int codigo;
    Produto *atual = lista;

    if (lista == NULL) {
        printf("\nNenhum produto cadastrado no estoque para buscar!\n");
        return;
    }

    printf("\nDigite o codigo do produto que deseja buscar: ");
    scanf("%d", &codigo);

    while (atual != NULL && atual->codigo != codigo) {
        atual = atual->next;
    }

    if (atual == NULL) {
        printf("Produto com codigo %d nao encontrado.\n", codigo);

        char confirmacao;
        printf("Gostaria de tentar buscar novamente (S/N): ");
        scanf(" %c", &confirmacao);

        if (confirmacao == 'S' || confirmacao == 's') {
            buscarProduto(lista);
        }

        return;
    }

    printf("\n=== PRODUTO ENCONTRADO ===\n");
    printf("Codigo: %d\n", atual->codigo);
    printf("Nome: %s\n", atual->nome);
    printf("Quantidade: %d\n", atual->quantidade);
    printf("Preco: R$ %.2f\n", atual->preco);
    printf("Fornecedor: %s\n", atual->fornecedor);
    printf("==========================\n");
}

void relatorioCadastrados() {
    sqlite3_stmt *stmt;

    const char *sql =
        "SELECT codigo, nome, fornecedor, quantidade, preco FROM produtos "
        "UNION ALL "
        "SELECT e.codigo, e.nome, e.fornecedor, e.quantidade, e.preco "
        "FROM produtos_excluidos e "
        "WHERE NOT EXISTS (SELECT 1 FROM produtos p WHERE p.codigo = e.codigo) "
        "  AND e.id = (SELECT MAX(e2.id) "
        "              FROM produtos_excluidos e2 "
        "              WHERE e2.codigo = e.codigo) "
        "ORDER BY codigo;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("Erro ao gerar relatorio: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\n====== RELATORIO DE PRODUTOS CADASTRADOS (HISTORICO) ======\n");
    printf("%-8s %-25s %-20s %10s %12s\n",
           "Codigo", "Descricao", "Fornecedor", "Qtd", "Preco");
    printf("--------------------------------------------------------------------------------\n");

    int encontrou = 0;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        encontrou = 1;

        const unsigned char *nome = sqlite3_column_text(stmt, 1);
        const unsigned char *fornecedor = sqlite3_column_text(stmt, 2);

        printf("%-8d %-25.25s %-20.20s %10d %12.2f\n",
               sqlite3_column_int(stmt, 0),
               nome ? (const char*)nome : "",
               fornecedor ? (const char*)fornecedor : "",
               sqlite3_column_int(stmt, 3),
               sqlite3_column_double(stmt, 4));
    }

    if (!encontrou) {
        printf("(Nenhum produto cadastrado no sistema)\n");
    }

    printf("--------------------------------------------------------------------------------\n");

    sqlite3_finalize(stmt);
}

void relatorioExcluidos() {
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db,
            "SELECT codigo, nome, fornecedor, quantidade, preco "
            "FROM produtos_excluidos ORDER BY id;",
            -1, &stmt, NULL) != SQLITE_OK) {

        printf("Erro ao gerar relatorio: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\n=========== RELATORIO DE PRODUTOS EXCLUIDOS ===========\n");
    printf("%-8s %-25s %-20s %10s %12s\n",
           "Codigo", "Descricao", "Fornecedor", "Qtd", "Preco");
    printf("--------------------------------------------------------------------------------\n");

    int encontrou = 0;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        encontrou = 1;

        const unsigned char *nome = sqlite3_column_text(stmt, 1);
        const unsigned char *fornecedor = sqlite3_column_text(stmt, 2);

        printf("%-8d %-25.25s %-20.20s %10d %12.2f\n",
               sqlite3_column_int(stmt, 0),
               nome ? (const char*)nome : "",
               fornecedor ? (const char*)fornecedor : "",
               sqlite3_column_int(stmt, 3),
               sqlite3_column_double(stmt, 4));
    }

    if (!encontrou) {
        printf("(Nenhum produto excluido do sistema)\n");
    }

    printf("--------------------------------------------------------------------------------\n");

    sqlite3_finalize(stmt);
}

void liberarLista(Produto *lista) {
    while (lista != NULL) {
        Produto *aux = lista;
        lista = lista->next;
        free(aux);
    }
}

int main() {
    if (!abrirBanco()) {
        return 1;
    }

    Produto *lista = carregarProdutos();

    int opcao = -1;
    int perfil = realizarLogin();

    while (opcao != 0) {
        opcao = menu(perfil);

        switch (opcao) {
        case 1:
            lista = cadastrarProduto(lista);
            salvarProdutos(lista);
            break;

        case 2:
            listarProdutos(lista);
            break;

        case 3:
            buscarProduto(lista);
            break;

        case 4:
            if (perfil == 1) {
                atualizarProduto(&lista);
                salvarProdutos(lista);
            }
            break;

        case 5:
            if (perfil == 1) {
                lista = removerProduto(lista);
                salvarProdutos(lista);
            }
            break;

        case 6:
            if (perfil == 1) {
                relatorioCadastrados();
            } else {
                printf("Opcao invalida! Tente novamente.\n");
            }
            break;

        case 7:
            if (perfil == 1) {
                relatorioExcluidos();
            } else {
                printf("Opcao invalida! Tente novamente.\n");
            }
            break;

        case 0:
            salvarProdutos(lista);
            printf("Encerrando estoque...\n");
            break;

        default:
            printf("Opcao invalida! Tente novamente.\n");
        }
    }

    liberarLista(lista);
    sqlite3_close(db);

    return 0;
}