#include <iostream>
#include <cstdlib> // Para system()
using namespace std;

struct No {
    int dado;
    No* esquerda;
    No* direita;
    
    No(int valor) : dado(valor), esquerda(nullptr), direita(nullptr) {}
};

class ArvoreBinaria {
private:
    No* raiz;

    // Funções auxiliares privadas
    No* inserir(No* no, int valor) {
        if (no == nullptr) {
            return new No(valor);
        }
        if (valor < no->dado) {
            no->esquerda = inserir(no->esquerda, valor);
        } else if (valor > no->dado) {
            no->direita = inserir(no->direita, valor);
        }
        return no;
    }

    void emOrdem(No* no) const {
        if (no != nullptr) {
            emOrdem(no->esquerda);
            cout << no->dado << " ";
            emOrdem(no->direita);
        }
    }

    void preOrdem(No* no) const {
        if (no != nullptr) {
            cout << no->dado << " ";
            preOrdem(no->esquerda);
            preOrdem(no->direita);
        }
    }

    void posOrdem(No* no) const {
        if (no != nullptr) {
            posOrdem(no->esquerda);
            posOrdem(no->direita);
            cout << no->dado << " ";
        }
    }

    No* noMenorValor(No* no) const {
        No* atual = no;
        while (atual && atual->esquerda != nullptr) {
            atual = atual->esquerda;
        }
        return atual;
    }

    No* remover(No* no, int valor) {
        if (no == nullptr) return no;
        
        if (valor < no->dado) {
            no->esquerda = remover(no->esquerda, valor);
        } else if (valor > no->dado) {
            no->direita = remover(no->direita, valor);
        } else {
            if (no->esquerda == nullptr) {
                No* temp = no->direita;
                delete no;
                return temp;
            } else if (no->direita == nullptr) {
                No* temp = no->esquerda;
                delete no;
                return temp;
            }
            No* temp = noMenorValor(no->direita);
            no->dado = temp->dado;
            no->direita = remover(no->direita, temp->dado);
        }
        return no;
    }

    int encontrarMaximo(No* no) const {
        if (no == nullptr) {
            return -1;
        }
        if (no->direita == nullptr) {
            return no->dado;
        }
        return encontrarMaximo(no->direita);
    }

    void destruirArvore(No* no) {
        if (no != nullptr) {
            destruirArvore(no->esquerda);
            destruirArvore(no->direita);
            delete no;
        }
    }

    No* copiarArvore(No* no) {
        if (no == nullptr) {
            return nullptr;
        }
        No* novoNo = new No(no->dado);
        novoNo->esquerda = copiarArvore(no->esquerda);
        novoNo->direita = copiarArvore(no->direita);
        return novoNo;
    }

public:
    // Construtor
    ArvoreBinaria() : raiz(nullptr) {}
    
    // Construtor de cópia
    ArvoreBinaria(const ArvoreBinaria& outra) {
        raiz = copiarArvore(outra.raiz);
    }
    
    // Operador de atribuição
    ArvoreBinaria& operator=(const ArvoreBinaria& outra) {
        if (this != &outra) {
            destruirArvore(raiz);
            raiz = copiarArvore(outra.raiz);
        }
        return *this;
    }
    
    // Destrutor
    ~ArvoreBinaria() {
        destruirArvore(raiz);
    }

    // Métodos públicos
    void inserir(int valor) {
        raiz = inserir(raiz, valor);
    }

    void remover(int valor) {
        raiz = remover(raiz, valor);
    }

    void emOrdem() const {
        cout << "Arvore em ordem: ";
        if (raiz == nullptr) {
            cout << "Arvore vazia!";
        } else {
            emOrdem(raiz);
        }
        cout << endl;
    }

    void preOrdem() const {
        cout << "Arvore em pre-ordem: ";
        if (raiz == nullptr) {
            cout << "Arvore vazia!";
        } else {
            preOrdem(raiz);
        }
        cout << endl;
    }

    void posOrdem() const {
        cout << "Arvore em pos-ordem: ";
        if (raiz == nullptr) {
            cout << "Arvore vazia!";
        } else {
            posOrdem(raiz);
        }
        cout << endl;
    }

    int encontrarMaximo() const {
        return encontrarMaximo(raiz);
    }

    bool estaVazia() const {
        return raiz == nullptr;
    }

    void limpar() {
        destruirArvore(raiz);
        raiz = nullptr;
    }

    void inserirSequenciaAutomatica() {
        limpar();
        int valores[] = {20, 5, 12, 36, 27, 45, 9, 2, 6, 17, 40};
        int n = sizeof(valores)/sizeof(valores[0]);
        
        for (int i = 0; i < n; i++) {
            inserir(valores[i]);
        }
        cout << "Sequencia automatica inserida: ";
        for (int i = 0; i < n; i++) {
            cout << valores[i] << " ";
        }
        cout << endl;
        emOrdem();
    }

    void removerSequenciaAutomatica() {
        if (estaVazia()) {
            cout << "Arvore vazia! Use a opcao 7 primeiro." << endl;
            return;
        }

        cout << "Removendo sequencia: 9, 5, 20" << endl;
        
        cout << "Arvore antes das remocoes: ";
        emOrdem(raiz);
        cout << endl;
        
        remover(9);
        cout << "Apos remover 9: ";
        emOrdem(raiz);
        cout << endl;
        
        remover(5);
        cout << "Apos remover 5: ";
        emOrdem(raiz);
        cout << endl;
        
        remover(20);
        cout << "Apos remover 20: ";
        emOrdem(raiz);
        cout << endl;
    }
};

void limparTela() {
    system("cls");
}

void exibirMenu() {
    cout << "\n=== MENU ARVORE BINARIA ===" << endl;
    cout << "1. Inserir valor" << endl;
    cout << "2. Remover valor" << endl;
    cout << "3. Listar em ordem" << endl;
    cout << "4. Listar pre-ordem" << endl;
    cout << "5. Listar pos-ordem" << endl;
    cout << "6. Encontrar maior valor(questao A2)" << endl;
    cout << "7. Inserir sequencia automatica (questao A1)" << endl;
    cout << "8. Remover sequencia automatica (9, 5, 20)" << endl;
    cout << "0. Sair" << endl;
    cout << "Escolha uma opcao: ";
}

int main() {
    ArvoreBinaria arvore;
    int opcao, valor;
    
    do {
        limparTela();
        exibirMenu();
        cin >> opcao;
        
        switch (opcao) {
            case 1:
                cout << "Digite o valor a ser inserido: ";
                cin >> valor;
                arvore.inserir(valor);
                cout << "Valor " << valor << " inserido com sucesso!" << endl;
                break;
                
            case 2:
                cout << "Digite o valor a ser removido: ";
                cin >> valor;
                arvore.remover(valor);
                cout << "Valor " << valor << " removido!" << endl;
                break;
                
            case 3:
                arvore.emOrdem();
                break;
                
            case 4:
                arvore.preOrdem();
                break;
                
            case 5:
                arvore.posOrdem();
                break;
                
            case 6:
                if (arvore.estaVazia()) {
                    cout << "Arvore vazia!" << endl;
                } else {
                    cout << "Maior valor na arvore: " << arvore.encontrarMaximo() << endl;
                }
                break;
                
            case 7:
                arvore.inserirSequenciaAutomatica();
                break;
                
            case 8:
                arvore.removerSequenciaAutomatica();
                break;
                
            case 0:
                cout << "Saindo..." << endl;
                break;
                
            default:
                cout << "Opcao invalida!" << endl;
                break;
        }
        
        if (opcao != 0) {
            cout << "\nPressione Enter para continuar...";
            cin.ignore();
            cin.get();
        }
        
    } while (opcao != 0);
    
    return 0;
}