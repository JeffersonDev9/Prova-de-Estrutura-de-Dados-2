#include <iostream>
#include <queue>
#include <algorithm>
#include <cstdlib> // Para system()

using namespace std;

class ArvoreBinaria {
private:
    struct No {
        int dado;
        No* esquerda;
        No* direita;
        
        No(int valor) : dado(valor), esquerda(nullptr), direita(nullptr) {}
    };

    No* raiz;

    // Funcoes auxiliares privadas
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

    No* encontrarMinimo(No* no) const {
        while (no->esquerda != nullptr) {
            no = no->esquerda;
        }
        return no;
    }

    No* remover(No* no, int valor) {
        if (no == nullptr) {
            return nullptr;
        }
        
        if (valor < no->dado) {
            no->esquerda = remover(no->esquerda, valor);
        } else if (valor > no->dado) {
            no->direita = remover(no->direita, valor);
        } else {
            // No encontrado
            if (no->esquerda == nullptr && no->direita == nullptr) {
                // Caso 1: No folha
                delete no;
                return nullptr;
            } else if (no->esquerda == nullptr) {
                // Caso 2: Apenas filho direito
                No* temp = no->direita;
                delete no;
                return temp;
            } else if (no->direita == nullptr) {
                // Caso 2: Apenas filho esquerdo
                No* temp = no->esquerda;
                delete no;
                return temp;
            } else {
                // Caso 3: Dois filhos
                No* temp = encontrarMinimo(no->direita);
                no->dado = temp->dado;
                no->direita = remover(no->direita, temp->dado);
            }
        }
        return no;
    }

    bool buscar(No* no, int valor) const {
        if (no == nullptr) {
            return false;
        }
        
        if (valor == no->dado) {
            return true;
        } else if (valor < no->dado) {
            return buscar(no->esquerda, valor);
        } else {
            return buscar(no->direita, valor);
        }
    }

    int ehArvoreCheia(No* no) const {
        // arvore vazia e considerada cheia - retorna 1
        if (no == nullptr) {
            return 1;
        }
        
        // Se e um no folha (ambos os filhos sao nulos) - retorna 1
        if (no->esquerda == nullptr && no->direita == nullptr) {
            return 1;
        }
        
        // Se tem ambos os filhos, verifica recursivamente as subarvores
        if (no->esquerda != nullptr && no->direita != nullptr) {
            return ehArvoreCheia(no->esquerda) && ehArvoreCheia(no->direita);
        }
        
        // Se chegou aqui, e um no com apenas um filho - retorna 0
        return 0;
    }

    void mostrarArvorePorNivel(No* no) const {
        if (no == nullptr) {
            cout << "Arvore VAZIA! (ehArvoreCheia retorna: 1)" << endl;
            return;
        }
        
        queue<No*> fila;
        fila.push(no);
        int nivel = 0;
        
        cout << "\nEstrutura da arvore:" << endl;
        cout << "====================" << endl;
        
        while (!fila.empty()) {
            int tamanhoNivel = fila.size();
            cout << "Nivel " << nivel << ": ";
            
            for (int i = 0; i < tamanhoNivel; i++) {
                No* atual = fila.front();
                fila.pop();
                
                cout << atual->dado;
                
                // Mostrar informacoes dos filhos
                if (atual->esquerda != nullptr || atual->direita != nullptr) {
                    cout << " [";
                    if (atual->esquerda != nullptr) {
                        cout << "E:" << atual->esquerda->dado;
                        fila.push(atual->esquerda);
                    } else {
                        cout << "E:NULL";
                    }
                    cout << " | ";
                    if (atual->direita != nullptr) {
                        cout << "D:" << atual->direita->dado;
                        fila.push(atual->direita);
                    } else {
                        cout << "D:NULL";
                    }
                    cout << "]";
                } else {
                    cout << " [FOLHA]";
                }
                
                if (i < tamanhoNivel - 1) {
                    cout << " | ";
                }
            }
            cout << endl;
            nivel++;
        }
    }

    void mostrarNosComUmFilho(No* no) const {
        if (no == nullptr) {
            cout << "Arvore vazia!" << endl;
            return;
        }
        
        bool temProblema = false;
        queue<No*> fila;
        fila.push(no);
        
        cout << "\nNos com apenas um filho:" << endl;
        cout << "=======================" << endl;
        
        while (!fila.empty()) {
            No* atual = fila.front();
            fila.pop();
            
            // Verificar se e um no com apenas um filho
            if ((atual->esquerda == nullptr && atual->direita != nullptr) || 
                (atual->esquerda != nullptr && atual->direita == nullptr)) {
                temProblema = true;
                cout << "No " << atual->dado << " tem apenas um filho: ";
                if (atual->esquerda != nullptr) {
                    cout << "filho esquerdo = " << atual->esquerda->dado;
                } else {
                    cout << "filho direito = " << atual->direita->dado;
                }
                cout << " (Isso faz retornar 0)" << endl;
            }
            
            if (atual->esquerda != nullptr) fila.push(atual->esquerda);
            if (atual->direita != nullptr) fila.push(atual->direita);
        }
        
        if (!temProblema) {
            if (ehArvoreCheia(no) == 1) {
                cout << "Nenhum no com apenas um filho encontrado." << endl;
                cout << "A arvore e cheia (retorna 1)" << endl;
            } else {
                cout << "Nenhum no com apenas um filho encontrado." << endl;
                cout << "Mas retorna 0 - verifique outros aspectos estruturais." << endl;
            }
        }
    }

    int obterAltura(No* no) const {
        if (no == nullptr) {
            return 0;
        }
        return 1 + max(obterAltura(no->esquerda), obterAltura(no->direita));
    }

    int contarNos(No* no) const {
        if (no == nullptr) {
            return 0;
        }
        return 1 + contarNos(no->esquerda) + contarNos(no->direita);
    }

    int contarNosFolha(No* no) const {
        if (no == nullptr) {
            return 0;
        }
        if (no->esquerda == nullptr && no->direita == nullptr) {
            return 1;
        }
        return contarNosFolha(no->esquerda) + contarNosFolha(no->direita);
    }

    void deletarArvore(No* no) {
        if (no == nullptr) {
            return;
        }
        
        deletarArvore(no->esquerda);
        deletarArvore(no->direita);
        delete no;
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
    
    // Construtor de copia
    ArvoreBinaria(const ArvoreBinaria& outra) {
        raiz = copiarArvore(outra.raiz);
    }
    
    // Operador de atribuicao
    ArvoreBinaria& operator=(const ArvoreBinaria& outra) {
        if (this != &outra) {
            deletarArvore(raiz);
            raiz = copiarArvore(outra.raiz);
        }
        return *this;
    }
    
    // Destrutor
    ~ArvoreBinaria() {
        deletarArvore(raiz);
    }

    // Metodos publicos
    void inserir(int valor) {
        raiz = inserir(raiz, valor);
    }

    void remover(int valor) {
        raiz = remover(raiz, valor);
    }

    bool buscar(int valor) const {
        return buscar(raiz, valor);
    }

    int ehArvoreCheia() const {
        return ehArvoreCheia(raiz);
    }

    void verificarArvoreCheia() const {
        int resultado = ehArvoreCheia();
        if (resultado == 1) {
            if (raiz == nullptr) {
                cout << "Arvore VAZIA! (Retorno: 1)" << endl;
                cout << "  - Por definicao, arvore vazia e considerada cheia" << endl;
            } else {
                cout << "A Arvore ESTA CHEIA! (Retorno: 1)" << endl;
                cout << "  - Todos os nos no-folhas tem dois filhos" << endl;
                cout << "  - Nao existem nos com apenas um filho" << endl;
            }
        } else {
            cout << "A arvore NAO ESTA CHEIA! (Retorno: 0)" << endl;
            cout << "  - Existe pelo menos um no com apenas um filho" << endl;
        }
    }

    void mostrarArvorePorNivel() const {
        mostrarArvorePorNivel(raiz);
    }

    void mostrarNosComUmFilho() const {
        mostrarNosComUmFilho(raiz);
    }

    int obterAltura() const {
        return obterAltura(raiz);
    }

    int contarNos() const {
        return contarNos(raiz);
    }

    int contarNosFolha() const {
        return contarNosFolha(raiz);
    }

    bool estaVazia() const {
        return raiz == nullptr;
    }

    void limpar() {
        deletarArvore(raiz);
        raiz = nullptr;
    }

    void mostrarInformacoesDetalhadas() const {
        cout << "\n=== INFORMACOES DETALHADAS ===" << endl;
        cout << "Estatisticas:" << endl;
        cout << "- Total de nos: " << contarNos() << endl;
        cout << "- Nos folha: " << contarNosFolha() << endl;
        cout << "- Nos internos: " << (contarNos() - contarNosFolha()) << endl;
        cout << "- Altura: " << obterAltura() << endl;
        cout << "\nStatus de arvore cheia: ";
        cout << "Retorna: " << ehArvoreCheia() << endl;
        verificarArvoreCheia();
    }
};

// Funcoes auxiliares do menu (nao membros da classe)
void limparTela() {
    system("cls");
}

void mostrarMenu() {
    cout << "\n=== MENU ARVORE BINARIA ===" << endl;
    cout << "1. Inserir elemento" << endl;
    cout << "2. Remover elemento" << endl;
    cout << "3. Buscar elemento" << endl;
    cout << "4. Verificar se a arvore esta cheia" << endl;
    cout << "5. Mostrar estrutura da arvore" << endl;
    cout << "6. Mostrar nos problematicos" << endl;
    cout << "7. Informacoes detalhadas da arvore" << endl;
    cout << "0. Sair" << endl;
    cout << "Escolha uma opcao: ";
}

int main() {
    ArvoreBinaria arvore;
    int opcao, valor;
    bool executando = true;
    
    do {
        limparTela();
        cout << "=== SISTEMA DE VERIFICACAO DE ARVORE CHEIA ===" << endl;
        cout << "Funcao retorna: 1 (cheia) ou 0 (nao cheia)" << endl;
        cout << "Arvore vazia retorna: 1" << endl;
        
        mostrarMenu();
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
                if (arvore.buscar(valor)) {
                    arvore.remover(valor);
                    cout << "Valor " << valor << " removido com sucesso!" << endl;
                } else {
                    cout << "Valor " << valor << " nao encontrado na arvore!" << endl;
                }
                break;
                
            case 3:
                cout << "Digite o valor a ser buscado: ";
                cin >> valor;
                if (arvore.buscar(valor)) {
                    cout << "Valor " << valor << " encontrado na arvore!" << endl;
                } else {
                    cout << "Valor " << valor << " nao encontrado na arvore!" << endl;
                }
                break;
                
            case 4:
                cout << "\n=== VERIFICACAO DE ARVORE CHEIA ===" << endl;
                if (arvore.estaVazia()) {
                    cout << "Arvore VAZIA - por definicao retorna: 1" << endl;
                } else {
                    cout << "Resultado de ehArvoreCheia: " << arvore.ehArvoreCheia() << endl;
                }
                arvore.verificarArvoreCheia();
                cout << "\nDetalhes:" << endl;
                cout << "- Total de nos: " << arvore.contarNos() << endl;
                cout << "- Nos folha: " << arvore.contarNosFolha() << endl;
                cout << "- Altura: " << arvore.obterAltura() << endl;
                break;
                
            case 5:
                arvore.mostrarArvorePorNivel();
                break;
                
            case 6:
                if (arvore.ehArvoreCheia() == 0) {
                    arvore.mostrarNosComUmFilho();
                } else {
                    cout << "A arvore esta cheia - retorna 1" << endl;
                    cout << "Nao ha nos com apenas um filho!" << endl;
                }
                break;
                
            case 7:
                arvore.mostrarInformacoesDetalhadas();
                break;
                
            case 0:
                executando = false;
                cout << "Saindo do programa..." << endl;
                break;
                
            default:
                cout << "Opcao invalida! Tente novamente." << endl;
        }
        
        if (opcao != 0) {
            cout << "\nPressione Enter para continuar...";
            cin.ignore();
            cin.get();
        }
        
    } while (executando);
    
    cout << "\nPrograma encerrado. Memoria liberada automaticamente." << endl;
    
    return 0;
}