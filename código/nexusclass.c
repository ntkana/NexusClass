#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <windows.h> 

//texto corrido 
void digitar(char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        printf("%c", texto[i]);
        fflush(stdout);
        Sleep(15);
    }
}

typedef struct {
    char tipo[20];     //o tipo pode ser professor ou aluno
    char nome[50];
    char usuario[30];
    char senha[20];
} Usuario;

typedef struct {
    char turma[20];
    char titulo[50];
    char descricao[100];
    char professor[50];
} Atividade;

typedef struct {
    char aluno[50];
    char turma[20];
    float nota;
    char professor[50];
} Nota;

//funções 
void cadastrarUsuario();
int login(Usuario *usuarioLogado);
void menuProfessor(Usuario usuarioLogado);
void menuAluno(Usuario usuarioLogado);
void publicarAtividade(Usuario usuarioLogado);
void verAtividades();
void registrarNota(Usuario usuarioLogado);
void verNotasProfessor(Usuario usuarioLogado);
void verNotasAluno(Usuario usuarioLogado);

int main() {
    setlocale(LC_ALL, "Portuguese");

    int opcao;
    Usuario usuarioLogado;

    system("cls");
    digitar("=====================================\n");
    digitar("       BOAS-VINDAS AO NEXUSCLASS       \n");
    digitar("=====================================\n\n");

    do {
        printf("1 - Fazer login\n");
        printf("2 - Cadastrar novo usuario\n");
        printf("3 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                if (login(&usuarioLogado)) {
                    if (strcmp(usuarioLogado.tipo, "professor") == 0)
                        menuProfessor(usuarioLogado);
                    else
                        menuAluno(usuarioLogado);
                } else {
                    printf("Login invalido.\n\n");
                }
                break;
            case 2:
                cadastrarUsuario();
                break;
            case 3:
                digitar("Saindo do sistema...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 3);

    return 0;
}


//cadastro e login

void cadastrarUsuario() {
    FILE *file = fopen("usuarios.txt", "a");
    if (!file) {
        printf("Erro ao abrir arquivo de usuarios.\n");
        return;
    }

    Usuario novo;
    int tipo;
    printf("\n--- CADASTRO DE USUARIO ---\n");
    printf("1 - Professor\n2 - Aluno\nEscolha: ");
    scanf("%d", &tipo);
    getchar();

    if (tipo == 1)
        strcpy(novo.tipo, "professor");
    else
        strcpy(novo.tipo, "aluno");

    printf("Nome: ");
    fgets(novo.nome, 50, stdin);
    novo.nome[strcspn(novo.nome, "\n")] = 0;

    printf("Usuario: ");
    fgets(novo.usuario, 30, stdin);
    novo.usuario[strcspn(novo.usuario, "\n")] = 0;

    printf("Senha: ");
    fgets(novo.senha, 20, stdin);
    novo.senha[strcspn(novo.senha, "\n")] = 0;

    fprintf(file, "%s;%s;%s;%s\n", novo.tipo, novo.nome, novo.usuario, novo.senha);
    fclose(file);

    printf("Cadastro realizado com sucesso!\n\n");
}

int login(Usuario *usuarioLogado) {
    FILE *file = fopen("usuarios.txt", "r");
    if (!file) {
        printf("Nenhum usuario cadastrado.\n");
        return 0;
    }

    char usuario[30], senha[20];
    printf("\nUsuario: ");
    fgets(usuario, 30, stdin);
    usuario[strcspn(usuario, "\n")] = 0;

    printf("Senha: ");
    fgets(senha, 20, stdin);
    senha[strcspn(senha, "\n")] = 0;

    Usuario temp;
    while (fscanf(file, "%[^;];%[^;];%[^;];%[^\n]\n", temp.tipo, temp.nome, temp.usuario, temp.senha) != EOF) {
        if (strcmp(usuario, temp.usuario) == 0 && strcmp(senha, temp.senha) == 0) {
            *usuarioLogado = temp;
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

//menu professor

void menuProfessor(Usuario usuarioLogado) {
    int opcao;
    do {
        printf("\n--- MENU PROFESSOR ---\n");
        printf("1 - Publicar atividade\n");
        printf("2 - Ver atividades publicadas\n");
        printf("3 - Registrar nota de aluno\n");
        printf("4 - Ver notas\n");
        printf("5 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                publicarAtividade(usuarioLogado);
                break;
            case 2:
                verAtividades();
                break;
            case 3:
                registrarNota(usuarioLogado);
                break;
            case 4:
                verNotasProfessor(usuarioLogado);
                break;
            case 5:
                printf("Saindo do menu do professor...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 5);
}

//menu aluno

void menuAluno(Usuario usuarioLogado) {
    int opcao;
    do {
        printf("\n--- MENU ALUNO ---\n");
        printf("1 - Ver atividades\n");
        printf("2 - Simular download de atividade\n");
        printf("3 - Consultar nota\n");
        printf("4 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                verAtividades();
                break;
            case 2:
                printf("Baixando atividade...\n");
                Sleep(1000);
                printf("Download concluido!\n");
                break;
            case 3:
                verNotasAluno(usuarioLogado);
                break;
            case 4:
                printf("Saindo do menu do aluno...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 4);
}


//funcoes de atividades e notas


void publicarAtividade(Usuario usuarioLogado) {
    FILE *file = fopen("atividades.txt", "a");
    if (!file) {
        printf("Erro ao abrir arquivo de atividades.\n");
        return;
    }

    Atividade nova;
    printf("\n--- PUBLICAR ATIVIDADE ---\n");
    printf("Turma: ");
    fgets(nova.turma, 20, stdin);
    nova.turma[strcspn(nova.turma, "\n")] = 0;

    printf("Titulo: ");
    fgets(nova.titulo, 50, stdin);
    nova.titulo[strcspn(nova.titulo, "\n")] = 0;

    printf("Descricao: ");
    fgets(nova.descricao, 100, stdin);
    nova.descricao[strcspn(nova.descricao, "\n")] = 0;

    strcpy(nova.professor, usuarioLogado.nome);

    fprintf(file, "Turma:%s|Titulo:%s|Descricao:%s|Professor:%s\n", nova.turma, nova.titulo, nova.descricao, nova.professor);
    fclose(file);

    printf("Atividade publicada com sucesso!\n");
}

void verAtividades() {
    FILE *file = fopen("atividades.txt", "r");
    if (!file) {
        printf("Nenhuma atividade publicada.\n");
        return;
    }

    char linha[300];
    printf("\n--- ATIVIDADES DISPONIVEIS ---\n");
    while (fgets(linha, sizeof(linha), file)) {
        printf("%s", linha);
    }
    fclose(file);
    printf("\n");
}

void registrarNota(Usuario usuarioLogado) {
    FILE *file = fopen("notas.txt", "a");
    if (!file) {
        printf("Erro ao abrir arquivo de notas.\n");
        return;
    }

    Nota nova;
    printf("\n--- REGISTRAR NOTA ---\n");
    printf("Nome do aluno: ");
    fgets(nova.aluno, 50, stdin);
    nova.aluno[strcspn(nova.aluno, "\n")] = 0;

    printf("Turma: ");
    fgets(nova.turma, 20, stdin);
    nova.turma[strcspn(nova.turma, "\n")] = 0;

    printf("Nota: ");
    scanf("%f", &nova.nota);
    getchar();

    strcpy(nova.professor, usuarioLogado.nome);

    fprintf(file, "Aluno:%s|Turma:%s|Nota:%.2f|Professor:%s\n", nova.aluno, nova.turma, nova.nota, nova.professor);
    fclose(file);

    printf("Nota registrada com sucesso!\n");
}

void verNotasProfessor(Usuario usuarioLogado) {
    FILE *file = fopen("notas.txt", "r");
    if (!file) {
        printf("Nenhuma nota registrada.\n");
        return;
    }

    char linha[300];
    printf("\n--- NOTAS REGISTRADAS ---\n");
    while (fgets(linha, sizeof(linha), file)) {
        if (strstr(linha, usuarioLogado.nome))
            printf("%s", linha);
    }
    fclose(file);
    printf("\n");
}

void verNotasAluno(Usuario usuarioLogado) {
    FILE *file = fopen("notas.txt", "r");
    if (!file) {
        printf("Nenhuma nota registrada.\n");
        return;
    }

    char linha[300];
    printf("\n--- SUAS NOTAS ---\n");
    while (fgets(linha, sizeof(linha), file)) {
        if (strstr(linha, usuarioLogado.nome))
            printf("%s", linha);
    }
    fclose(file);
    printf("\n");
}
