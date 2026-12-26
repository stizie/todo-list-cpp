#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;

struct dado { //dados da tarefa
	int id;
	char descricao[100];
	int prioridade; // 1=alta, 2=media, 3=baixa
	bool concluida;
};
struct no {	//tarefa
	dado tarefa;
	no* prox;
};
struct lista { //header
	no* inicio;
	int tam;
};


void iniciarLista(lista* L) { //inicia a lista dando valores iniciais nulos
	L->inicio = NULL;
	L->tam = 0;
}

dado Ctarefa(lista* L) { //imput dos dados da tarefa
	dado tarefa;
	cout << "Digite a descrição/nome da tarefa: ";
	cin.ignore();
	cin.getline(tarefa.descricao, 100);

	system("cls");
	do {
		cout << "Digite a prioridade da tarefa (1-Alta, 2-Média, 3-Baixa): ";
		cin >> tarefa.prioridade;
	} while (tarefa.prioridade < 1 || tarefa.prioridade > 3);
	tarefa.concluida = 0;
	tarefa.id = L->tam + 1;
	return tarefa;
}

void adicionarTarefa(lista* L, dado tarefa) { //adiciona tarefa no final da lista
	no* novo = (no*)malloc(sizeof(no));
	novo->tarefa = tarefa;
	novo->prox = NULL;
	if (L->inicio == NULL) {
		L->inicio = novo;
	}
	else {
		no* aux = L->inicio;
		while (aux->prox != NULL) {
			aux = aux->prox;
		}
		aux->prox = novo;
	}
	++L->tam;
}

void listarTarefas(no* atual, int completo, bool unitario) { //imprime todas as tarefas e seus dados
	if (atual != NULL) {
		cout << "Código da tarefa: " << atual->tarefa.id << endl;
		cout << "Nome/descrição: " << atual->tarefa.descricao << endl;

		if (completo == 1) {
			cout << "Prioridade: ";
			if (atual->tarefa.prioridade == 1) {
				cout << "Alta";
			}
			else if (atual->tarefa.prioridade == 2) {
				cout << "Média";
			}
			else {
				cout << "Baixa";
			}
			cout << endl;

			cout << "Concluída: ";
			if (atual->tarefa.concluida) {
				cout << "Sim";
			}
			else {
				cout << "Não";
			}

		}
		cout << "\n \n";
		if (!unitario) {
			listarTarefas(atual->prox, completo, 0);
		}
	}
}

void concluir(lista* L, int num) { //marca como concluido a tarefa
	if (L->inicio != NULL && num > 0) {
		no* aux = L->inicio;
		while (aux != NULL && num != aux->tarefa.id) {
			aux = aux->prox;
		}
		if (aux != NULL) {
			aux->tarefa.concluida = 1;
			cout << "Tarefa concluída com sucesso!" << endl;
		}
		else {
			cout << "Código incorreto!" << endl;
		}
	}
}

int escolherID() { //imput de escolhas de tarefa por ID
	int id;
	cout << "Digite o ID: ";
	cin >> id;
	return id;
}

void removerTarefa(lista* L, int num) {  //remove a tarefa da lista, liberando da memoria
	if (L->inicio != NULL && num > 0) {
		no* aux = L->inicio;
		bool removido = 0;
		if (L->inicio->tarefa.id == num) {
			L->inicio = L->inicio->prox;
			free(aux);
			removido = 1;
		}
		else {
			while (aux->prox != NULL && aux->prox->tarefa.id != num) {
				aux = aux->prox;
			}
			if (aux->prox != NULL && aux->prox->tarefa.id == num) {
				no* remover = aux->prox;
				aux->prox = remover->prox;
				free(remover);
				removido = 1;
			}
		}
		if (removido == 1) {
			aux = L->inicio;
			while (aux != NULL) {
				if (aux->tarefa.id > num) {
					aux->tarefa.id--;
				}
				aux = aux->prox;
			}
			--L->tam;
		}
	}
}

void liberarLista(no* atual) { // libera memoria de todas tarefas da lista
	if (atual != NULL) {
		if (atual->prox != NULL) {
			liberarLista(atual->prox);
		}
		free(atual);
	}
}

void filtrarListagem(lista* L, int num) { // exibe a lista de tarefas conforme a escolha do usuario
	no* aux = L->inicio;
	if (num == 1) { //tarefas pendentes
		while (aux != NULL) {
			if (!aux->tarefa.concluida) {
				listarTarefas(aux, 1, 1);
			}
			aux = aux->prox;
		}
	}
	else if (num == 2) { //tarefas concluidas
		while (aux != NULL) {
			if (aux->tarefa.concluida) {
				listarTarefas(aux, 1, 1);
			}
			aux = aux->prox;
		}
	}
	else { //prioridade
		//devera ser substituido por logica de ordenacao por prioridade
		while (aux != NULL) {
			if (aux->tarefa.prioridade == 1) {
				listarTarefas(aux, 1, 1);
			}
			aux = aux->prox;
		}
		aux = L->inicio;
		while (aux != NULL) {
			if (aux->tarefa.prioridade == 2) {
				listarTarefas(aux, 1, 1);
			}
			aux = aux->prox;
		}
		aux = L->inicio;
		while (aux != NULL) {
			if (aux->tarefa.prioridade == 3) {
				listarTarefas(aux, 1, 1);
			}
			aux = aux->prox;
		}
	}

}

void editarTarefa(no* atual, int num, char nome[], int prioridade) { // substitui informacoes de uma tarefa ja cadastrada
	if (atual != NULL) {
		while (atual->prox != NULL && atual->tarefa.id != num) {
			atual = atual->prox;
		}
		if (atual->tarefa.id == num) {
			atual->tarefa.prioridade = prioridade;
			strcpy(atual->tarefa.descricao, nome);
		}
		else {
			cout << "Tarefa inválida!" << endl;
		}
	}
}

void menu(lista* L) { //menu de navegacao
	int num;
	int escolha;
	do {
		system("cls");
		cout << "[1] - Adicionar tarefa" << endl << "[2] - Listar tarefas" << endl << "[3] - Marcar como concluída" << endl << "[4] - Remover tarefa" << endl << "[5] - Listagem filtrada" << endl << "[6] - Editar tarefa" << endl;
		cout << "[0] - Sair" << endl;
		cout << "escolha: ";
		cin >> escolha;
		system("cls");
		switch (escolha) {
		case 1:
			adicionarTarefa(L, Ctarefa(L));
			break;
		case 2:
			listarTarefas(L->inicio, 1, 0);
			break;
		case 3:
			listarTarefas(L->inicio, 0, 0);
			if (L->inicio != NULL) {
				concluir(L, escolherID());
			}
			else {
				cout << "Lista vazia!" << endl;
			}
			break;
		case 4:
			listarTarefas(L->inicio, 0, 0);
			if (L->inicio != NULL) {
				removerTarefa(L, escolherID());
			}
			else {
				cout << "Lista vazia!" << endl;
			}
			break;
		case 5:
			system("cls");
			cout << "[1] - Tarefas pendentes" << endl << "[2] - Tarefas concluídas" << endl << "[3] - Prioridade" << endl;
			cin >> num;
			filtrarListagem(L, num);
			break;
		case 6: {
			char nome[100];
			int prioridade;
			listarTarefas(L->inicio, 0, 0);
			cout << "Qual tarefa editar (ID): ";
			cin >> num;
			cout << "Qual o novo nome que deseja adicionar: ";
			cin.ignore();
			cin.getline(nome, 100);
			do {
				cout << "Qual a nova prioridade que deseja adicionar: ";
				cin >> prioridade;
			} while (prioridade < 1 || prioridade > 3);
			editarTarefa(L->inicio, num, nome, prioridade);
			break;
		}
		case 0:
			break;
		default:
			cout << "escolha incorreta!" << endl;
		}
		system("pause");
	} while (escolha != 0);
}


int main() {
	setlocale(LC_ALL, "portuguese");
	lista* L;
	L = (lista*)malloc(sizeof(lista));
	iniciarLista(L);
	menu(L);
	liberarLista(L->inicio);
	free(L); // libera a memoria da lista
}
