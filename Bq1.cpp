#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib> // Para system()

using namespace std;

// Estrutura do no para arvore AVL com dados pessoais
struct PersonNode {
    string nome;
    char sexo; // 'M' ou 'F'
    int idade;
    double peso;
    PersonNode* left;
    PersonNode* right;
    int altura;
    
    PersonNode(string n, char s, int i, double p) {
        nome = n;
        sexo = s;
        idade = i;
        peso = p;
        left = NULL;
        right = NULL;
        altura = 1;
    }
};

class PersonTree {
private:
    PersonNode* root;
    
    // Funçao para obter a altura de um no
    int getAltura(PersonNode* node) {
        if (node == NULL)
            return 0;
        return node->altura;
    }
    
    // Funçao para obter o maximo entre dois numeros
    int max(int a, int b) {
        return (a > b) ? a : b;
    }
    
    // Funçao para obter o fator de balanceamento
    int getBalanceamento(PersonNode* node) {
        if (node == NULL)
            return 0;
        return getAltura(node->left) - getAltura(node->right);
    }
    
    // Rotaçao simples à direita
    PersonNode* rotacaoDireita(PersonNode* y) {
        PersonNode* x = y->left;
        PersonNode* T2 = x->right;
        
        // Realiza a rotaçao
        x->right = y;
        y->left = T2;
        
        // Atualiza alturas
        y->altura = max(getAltura(y->left), getAltura(y->right)) + 1;
        x->altura = max(getAltura(x->left), getAltura(x->right)) + 1;
        
        return x;
    }
    
    // Rotaçao simples à esquerda
    PersonNode* rotacaoEsquerda(PersonNode* x) {
        PersonNode* y = x->right;
        PersonNode* T2 = y->left;
        
        // Realiza a rotaçao
        y->left = x;
        x->right = T2;
        
        // Atualiza alturas
        x->altura = max(getAltura(x->left), getAltura(x->right)) + 1;
        y->altura = max(getAltura(y->left), getAltura(y->right)) + 1;
        
        return y;
    }
    
    // F1: Inserçao AVL - CORRIGIDA
    PersonNode* insertRec(PersonNode* node, string nome, char sexo, int idade, double peso) {
        // 1. Inserçao normal de BST
        if (node == NULL) {
            return new PersonNode(nome, sexo, idade, peso);
        }
        
        if (nome < node->nome) {
            node->left = insertRec(node->left, nome, sexo, idade, peso);
        } else if (nome > node->nome) {
            node->right = insertRec(node->right, nome, sexo, idade, peso);
        } else {
            // Nomes iguais - nao permite duplicatas
            return node;
        }
        
        // 2. Atualiza 2o atual - CORREÇaO
        node->altura = 1 + max(getAltura(node->left), getAltura(node->right));
        
        // 3. Obtem o fator de balanceamento
        int balanceamento = getBalanceamento(node);
        
        // 4. Casos de desbalanceamento
        
        // Caso Esquerda-Esquerda
        if (balanceamento > 1 && nome < node->left->nome) {
            return rotacaoDireita(node);
        }
        
        // Caso Direita-Direita
        if (balanceamento < -1 && nome > node->right->nome) {
            return rotacaoEsquerda(node);
        }
        
        // Caso Esquerda-Direita
        if (balanceamento > 1 && nome > node->left->nome) {
            node->left = rotacaoEsquerda(node->left);
            return rotacaoDireita(node);
        }
        
        // Caso Direita-Esquerda
        if (balanceamento < -1 && nome < node->right->nome) {
            node->right = rotacaoDireita(node->right);
            return rotacaoEsquerda(node);
        }
        
        return node;
    }
    
    // Encontrar o no com menor valor
    PersonNode* menorValorNo(PersonNode* node) {
        PersonNode* atual = node;
        while (atual->left != NULL) {
            atual = atual->left;
        }
        return atual;
    }
    
    // F3: Remoçao AVL - CORRIGIDA
    PersonNode* removerRec(PersonNode* node, string nome) {
        // 1. Remoçao normal de BST
        if (node == NULL) {
            return node;
        }
        
        if (nome < node->nome) {
            node->left = removerRec(node->left, nome);
        } else if (nome > node->nome) {
            node->right = removerRec(node->right, nome);
        } else {
            // No encontrado para remover
            if (node->left == NULL || node->right == NULL) {
                PersonNode* temp = node->left ? node->left : node->right;
                
                // Caso sem filhos
                if (temp == NULL) {
                    temp = node;
                    node = NULL;
                } else {
                    // Caso com um filho - CORREÇaO: copia apenas os dados, nao o no inteiro
                    node->nome = temp->nome;
                    node->sexo = temp->sexo;
                    node->idade = temp->idade;
                    node->peso = temp->peso;
                    node->left = temp->left;
                    node->right = temp->right;
                    node->altura = temp->altura;
                }
                delete temp;
            } else {
                // Caso com dois filhos
                PersonNode* temp = menorValorNo(node->right);
                
                // Copia os dados do sucessor
                node->nome = temp->nome;
                node->sexo = temp->sexo;
                node->idade = temp->idade;
                node->peso = temp->peso;
                
                // Remove o sucessor
                node->right = removerRec(node->right, temp->nome);
            }
        }
        
        // Se a arvore tinha apenas um no que foi removido
        if (node == NULL) {
            return node;
        }
        
        // 2. Atualiza altura - CORREÇaO
        node->altura = 1 + max(getAltura(node->left), getAltura(node->right));
        
        // 3. Obtem fator de balanceamento
        int balanceamento = getBalanceamento(node);
        
        // 4. Casos de desbalanceamento
        
        // Caso Esquerda-Esquerda
        if (balanceamento > 1 && getBalanceamento(node->left) >= 0) {
            return rotacaoDireita(node);
        }
        
        // Caso Esquerda-Direita
        if (balanceamento > 1 && getBalanceamento(node->left) < 0) {
            node->left = rotacaoEsquerda(node->left);
            return rotacaoDireita(node);
        }
        
        // Caso Direita-Direita
        if (balanceamento < -1 && getBalanceamento(node->right) <= 0) {
            return rotacaoEsquerda(node);
        }
        
        // Caso Direita-Esquerda
        if (balanceamento < -1 && getBalanceamento(node->right) > 0) {
            node->right = rotacaoDireita(node->right);
            return rotacaoEsquerda(node);
        }
        
        return node;
    }
    
    // F2: Listagem - travessias (mantidas corretas)
    void inOrderRec(PersonNode* node) {
        if (node != NULL) {
            inOrderRec(node->left);
            cout << node->nome << " (" << node->sexo << ", " << node->idade << " anos, " 
                 << node->peso << " kg)" << endl;
            inOrderRec(node->right);
        }
    }
    
    void preOrderRec(PersonNode* node) {
        if (node != NULL) {
            cout << node->nome << " (" << node->sexo << ", " << node->idade << " anos, " 
                 << node->peso << " kg)" << endl;
            preOrderRec(node->left);
            preOrderRec(node->right);
        }
    }
    
    void postOrderRec(PersonNode* node) {
        if (node != NULL) {
            postOrderRec(node->left);
            postOrderRec(node->right);
            cout << node->nome << " (" << node->sexo << ", " << node->idade << " anos, " 
                 << node->peso << " kg)" << endl;
        }
    }
    
    // F4: Consulta (mantida correta)
    PersonNode* searchRec(PersonNode* node, string nome) {
        if (node == NULL || node->nome == nome) {
            return node;
        }
        
        if (nome < node->nome) {
            return searchRec(node->left, nome);
        } else {
            return searchRec(node->right, nome);
        }
    }
    
    // Gerar listas ordenadas por nome
    void generateListsRec(PersonNode* node, vector<PersonNode*>& homens, vector<PersonNode*>& mulheres) {
        if (node != NULL) {
            generateListsRec(node->left, homens, mulheres);
            
            if (node->sexo == 'M' || node->sexo == 'm') {
                homens.push_back(node);
            } else {
                mulheres.push_back(node);
            }
            
            generateListsRec(node->right, homens, mulheres);
        }
    }
    
    // Exibir arvore hierarquicamente
    void exibirArvoreRec(PersonNode* node, int espaco) {
        if (node == NULL)
            return;
            
        espaco += 5;
        
        exibirArvoreRec(node->right, espaco);
        
        cout << endl;
        for (int i = 5; i < espaco; i++)
            cout << " ";
        cout << node->nome << " (h:" << node->altura << ")" << endl;
        
        exibirArvoreRec(node->left, espaco);
    }
    
    // Destruir arvore
    void destroyTree(PersonNode* node) {
        if (node != NULL) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

public:
    PersonTree() {
        root = NULL;
    }
    
    ~PersonTree() {
        destroyTree(root);
    }
    
    // F1: Inserçao
    void insert(string nome, char sexo, int idade, double peso) {
        root = insertRec(root, nome, sexo, idade, peso);
        cout << "Pessoa '" << nome << "' inserida com sucesso!" << endl;
    }
    
    // F3: Remoçao
    void remove(string nome) {
        PersonNode* resultado = searchRec(root, nome);
        if (resultado != NULL) {
            root = removerRec(root, nome);
            cout << "Pessoa '" << nome << "' removida com sucesso!" << endl;
        } else {
            cout << "Pessoa '" << nome << "' nao encontrada!" << endl;
        }
    }
    
    // F4: Consulta
    void search(string nome) {
        PersonNode* result = searchRec(root, nome);
        if (result != NULL) {
            cout << "Pessoa encontrada: " << result->nome << " (" << result->sexo 
                 << ", " << result->idade << " anos, " << result->peso << " kg)" << endl;
        } else {
            cout << "Pessoa '" << nome << "' nao encontrada!" << endl;
        }
    }
    
    // F2: Listagens
    void displayInOrder() {
        cout << "\n=== TODAS AS PESSOAS (Em-Ordem) ===" << endl;
        if (root == NULL) {
            cout << "Arvore vazia!" << endl;
        } else {
            inOrderRec(root);
        }
    }
    
    void displayPreOrder() {
        cout << "\n=== TODAS AS PESSOAS (Pre-Ordem) ===" << endl;
        if (root == NULL) {
            cout << "Arvore vazia!" << endl;
        } else {
            preOrderRec(root);
        }
    }
    
    void displayPostOrder() {
        cout << "\n=== TODAS AS PESSOAS (Pos-Ordem) ===" << endl;
        if (root == NULL) {
            cout << "Arvore vazia!" << endl;
        } else {
            postOrderRec(root);
        }
    }
    
    // Gerar listas por sexo
    void generateGenderLists() {
        vector<PersonNode*> homens;
        vector<PersonNode*> mulheres;
        
        generateListsRec(root, homens, mulheres);
        
        cout << "\n=== LISTA DE HOMENS (Ordenada por Nome) ===" << endl;
        if (homens.empty()) {
            cout << "Nenhum homem na arvore." << endl;
        } else {
            for (size_t i = 0; i < homens.size(); i++) {
                cout << homens[i]->nome << " (" << homens[i]->sexo 
                     << ", " << homens[i]->idade << " anos, " << homens[i]->peso << " kg)" << endl;
            }
            cout << "Total: " << homens.size() << " homens" << endl;
        }
        
        cout << "\n=== LISTA DE MULHERES (Ordenada por Nome) ===" << endl;
        if (mulheres.empty()) {
            cout << "Nenhuma mulher na arvore." << endl;
        } else {
            for (size_t i = 0; i < mulheres.size(); i++) {
                cout << mulheres[i]->nome << " (" << mulheres[i]->sexo 
                     << ", " << mulheres[i]->idade << " anos, " << mulheres[i]->peso << " kg)" << endl;
            }
            cout << "Total: " << mulheres.size() << " mulheres" << endl;
        }
        
        cout << "\nTotal geral: " << (homens.size() + mulheres.size()) << " pessoas" << endl;
    }
    
    // Exibir arvore hierarquicamente
    void displayTree() {
        cout << "\n=== ARVORE AVL (Visualizacao Hierarquica) ===" << endl;
        if (root == NULL) {
            cout << "Arvore vazia!" << endl;
        } else {
            exibirArvoreRec(root, 0);
            cout << "\n(Nota: h = altura do no)" << endl;
        }
    }
    
    // Verificar se esta vazia
    bool isEmpty() {
        return root == NULL;
    }
    
    // Inserir dados de exemplo
    void insertSampleData() {
        cout << "Inserindo dados de exemplo..." << endl;
        // Inserindo em ordem que pode causar desbalanceamentos para testar AVL
        insert("Maria", 'F', 30, 60.2);
        insert("Joao", 'M', 25, 70.5);
        insert("Ana", 'F', 28, 55.8);
        insert("Carlos", 'M', 40, 75.3);
        insert("Beatriz", 'F', 29, 59.3);
        insert("Pedro", 'M', 35, 80.1);
    }
};

// Funçao para limpar a tela (cross-platform)
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Funçao para pausar e esperar entrada do usuario
void pauseScreen() {
    cout << "\nPressione Enter para continuar...";
    cin.ignore();
    cin.get();
}

// Funçao para exibir o menu
void displayMenu() {
    clearScreen();
    cout << "\n=== ARVORE AVL COM DADOS PESSOAIS ===" << endl;
    cout << "1. Inserir pessoa" << endl;
    cout << "2. Listagens:" << endl;
    cout << "   2.1 - Em-Ordem" << endl;
    cout << "   2.2 - Pre-Ordem" << endl;
    cout << "   2.3 - Pos-Ordem" << endl;
    cout << "   2.4 - Listas por sexo" << endl;
    cout << "   2.5 - Visualizacao hierarquica" << endl;
    cout << "3. Remover pessoa" << endl;
    cout << "4. Consultar pessoa por nome" << endl;
    cout << "5. Inserir dados de exemplo" << endl;
    cout << "6. Sair" << endl;
    cout << "Escolha uma opcao: ";
}

// Funçao para validar entrada do sexo
char getValidSex() {
    char sexo;
    while (true) {
        cout << "Sexo (M/F): ";
        cin >> sexo;
        sexo = toupper(sexo);
        if (sexo == 'M' || sexo == 'F') {
            return sexo;
        } else {
            cout << "Sexo invalido! Digite M para masculino ou F para feminino." << endl;
        }
    }
}

int main() {
    PersonTree ptree;
    int choice, subChoice;
    string nome;
    char sexo;
    int idade;
    double peso;
    
    clearScreen();
    cout << "=== ARVORE AVL COM DADOS PESSOAIS ===" << endl;
    cout << "Arvore AVL balanceada com chave NOME" << endl;
    cout << "Operacoes garantem balanceamento automatico" << endl;
    pauseScreen();
    
    do {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1: // F1: Inserçao
                clearScreen();
                cout << "\n--- Inserir Nova Pessoa ---" << endl;
                cout << "Nome: ";
                cin.ignore();
                getline(cin, nome);
                sexo = getValidSex();
                cout << "Idade: ";
                cin >> idade;
                cout << "Peso (kg): ";
                cin >> peso;
                ptree.insert(nome, sexo, idade, peso);
                pauseScreen();
                break;
                
            case 2: // F2: Listagens
                if (ptree.isEmpty()) {
                    clearScreen();
                    cout << "Arvore vazia! Nao ha dados para exibir." << endl;
                    pauseScreen();
                } else {
                    clearScreen();
                    cout << "\n--- OPCOES DE LISTAGEM ---" << endl;
                    cout << "2.1 - Em-Ordem" << endl;
                    cout << "2.2 - Pre-Ordem" << endl;
                    cout << "2.3 - Pos-Ordem" << endl;
                    cout << "2.4 - Listas por sexo" << endl;
                    cout << "2.5 - Visualizacao hierarquica" << endl;
                    cout << "Escolha: ";
                    cin >> subChoice;
                    
                    clearScreen();
                    switch (subChoice) {
                        case 1:
                            ptree.displayInOrder();
                            break;
                        case 2:
                            ptree.displayPreOrder();
                            break;
                        case 3:
                            ptree.displayPostOrder();
                            break;
                        case 4:
                            ptree.generateGenderLists();
                            break;
                        case 5:
                            ptree.displayTree();
                            break;
                        default:
                            cout << "Opcao invalida!" << endl;
                    }
                    pauseScreen();
                }
                break;
                
            case 3: // F3: Remoçao
                if (ptree.isEmpty()) {
                    clearScreen();
                    cout << "Arvore vazia! Nao ha pessoas para remover." << endl;
                    pauseScreen();
                } else {
                    clearScreen();
                    cout << "Digite o nome da pessoa a ser removida: ";
                    cin.ignore();
                    getline(cin, nome);
                    ptree.remove(nome);
                    pauseScreen();
                }
                break;
                
            case 4: // F4: Consulta
                if (ptree.isEmpty()) {
                    clearScreen();
                    cout << "Arvore vazia! Nao ha pessoas para buscar." << endl;
                    pauseScreen();
                } else {
                    clearScreen();
                    cout << "Digite o nome a ser buscado: ";
                    cin.ignore();
                    getline(cin, nome);
                    ptree.search(nome);
                    pauseScreen();
                }
                break;
                
            case 5:
                clearScreen();
                ptree.insertSampleData();
                pauseScreen();
                break;
                
            case 6:
                clearScreen();
                cout << "Saindo do programa..." << endl;
                break;
                
            default:
                clearScreen();
                cout << "Opcao invalida! Tente novamente." << endl;
                pauseScreen();
        }
        
    } while (choice != 6);
    
    return 0;
}