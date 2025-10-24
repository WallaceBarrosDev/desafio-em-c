#include <stdio.h>
#include <string.h>

#define MAX_USERS 10000

struct Usuario {
  char nome[50];
  char email[50];
  char senha[50];
};

struct Usuario usuarios[MAX_USERS];
int totalUsuarios = 0;

void menu();
void cadastro();
void login();

int main() {
  int opcao;

  do {
    menu();
    printf("Digite uma opção: ");
    scanf("%d", &opcao);
    getchar(); 

    switch (opcao) {
      case 1:
        login();
        break;
      case 2:
        cadastro();
        break;
      case 3:
        printf("Saindo...\n");
        break;
      default:
        printf("Opção inválida!\n");
        break;
    }

    printf("\n");
  } while (opcao != 3);

  return 0;
}

void menu() {
  printf("=== Sistema de Login ===\n");
  printf("1 - Login\n");
  printf("2 - Cadastro\n");
  printf("3 - Sair\n");
}

void cadastro() {
  if (totalUsuarios >= MAX_USERS) {
    printf("Limite de usuários atingido!\n");
    return;
  }

  struct Usuario novo;

  printf("Digite seu nome: ");
  fgets(novo.nome, sizeof(novo.nome), stdin);
  novo.nome[strcspn(novo.nome, "\n")] = 0; // remove \n

  printf("Digite seu e-mail: ");
  fgets(novo.email, sizeof(novo.email), stdin);
  novo.email[strcspn(novo.email, "\n")] = 0;

  printf("Digite sua senha: ");
  fgets(novo.senha, sizeof(novo.senha), stdin);
  novo.senha[strcspn(novo.senha, "\n")] = 0;

  usuarios[totalUsuarios++] = novo;
  printf("Usuário cadastrado com sucesso!\n");
}

void login() {
  if (totalUsuarios == 0) {
    printf("Nenhum usuário cadastrado.\n");
    return;
  }

  char email[50];
  char senha[50];

  printf("Digite seu e-mail: ");
  fgets(email, sizeof(email), stdin);
  email[strcspn(email, "\n")] = 0;

  printf("Digite sua senha: ");
  fgets(senha, sizeof(senha), stdin);
  senha[strcspn(senha, "\n")] = 0;

  for (int i = 0; i < totalUsuarios; i++) {
    if (strcmp(email, usuarios[i].email) == 0 &&
        strcmp(senha, usuarios[i].senha) == 0) {
      printf("Bem-vindo, %s!\n", usuarios[i].nome);
      return;
    }
  }

  printf("E-mail ou senha incorretos!\n");
}
