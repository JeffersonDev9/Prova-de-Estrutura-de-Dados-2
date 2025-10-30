#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Estrutura do no para arvore com dados pessoais (A.3)
struct PersonNode {
    string nome;
    char sexo; // 'M' ou 'F'
    int idade;
    double peso;
    PersonNode* left;
    PersonNode* right;
    
    PersonNode(string n, char s, int i, double p) {
        nome = n;
        sexo = s;
        idade = i;
        peso = p;
        left = NULL;
        right = NULL;
    }
};

class PersonTree {
private:
    PersonNode* root;
    
    // Insercao recursiva por nome
    PersonNode* insertRec(PersonNode* node, string nome, char sexo, int idade, double peso) {
        if (node == NULL) {
            return new PersonNode(nome, sexo, idade, peso);
        }
        
        if (nome < node->nome) {
            node->left = insertRec(node->left, nome, sexo, idade, peso);
        } else if (nome > node->nome) {
            node->right = insertRec(node->right, nome, sexo, idade, peso);
        }
        // Se o nome for igual, nao insere (nomes unicos como chave)
        
        return node;
    }

    // Retorna o nó com o menor valor (mais à esquerda)
    PersonNode* minValueNode(PersonNode* node) {
        PersonNode* current = node;
        while (current != NULL && current->left != NULL) {
            current = current->left;
        }
        return current;
    }

    // Remoção recursiva por nome (BST)
    PersonNode* removeRec(PersonNode* node, const string& nome) {
        if (node == NULL) return NULL;

        if (nome < node->nome) {
            node->left = removeRec(node->left, nome);
        } else if (nome > node->nome) {
            node->right = removeRec(node->right, nome);
        } else {
            // Encontrado o nó a remover
            // Caso 1: nó folha ou com um único filho
            if (node->left == NULL) {
                PersonNode* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == NULL) {
                PersonNode* temp = node->left;
                delete node;
                return temp;
            }

            // Caso 2: dois filhos -> substitui pelo sucessor em ordem
            PersonNode* temp = minValueNode(node->right);
            node->nome = temp->nome;
            node->sexo = temp->sexo;
            node->idade = temp->idade;
            node->peso = temp->peso;
            // Remove o sucessor duplicado
            node->right = removeRec(node->right, temp->nome);
        }
        return node;
    }
    
    // Gerar listas ordenadas por nome - usando travessia em ordem
    void generateListsRec(PersonNode* node, vector<PersonNode*>& homens, vector<PersonNode*>& mulheres) {
        if (node != NULL) {
            generateListsRec(node->left, homens, mulheres);
            
            // Adiciona à lista correspondente baseado no sexo
            if (node->sexo == 'M' || node->sexo == 'm') {
                homens.push_back(node);
            } else {
                mulheres.push_back(node);
            }
            
            generateListsRec(node->right, homens, mulheres);
        }
    }
    
    // Travessia em ordem para exibicao
    void inOrderRec(PersonNode* node) {
        if (node != NULL) {
            inOrderRec(node->left);
            cout << node->nome << " (" << node->sexo << ", " << node->idade << " anos, " 
                 << node->peso << " kg)" << endl;
            inOrderRec(node->right);
        }
    }
    
    // Destruir arvore
    void destroyTree(PersonNode* node) {
        if (node != NULL) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }
    
    // Buscar pessoa por nome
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

public:
    PersonTree() {
        root = NULL;
    }
    
    ~PersonTree() {
        destroyTree(root);
    }
    
    // Inserir pessoa
    void insert(string nome, char sexo, int idade, double peso) {
        root = insertRec(root, nome, sexo, idade, peso);
        cout << "Pessoa '" << nome << "' inserida com sucesso!" << endl;
    }

    // Remover pessoa por nome
    void remove(const string& nome) {
        // Verifica existência antes de tentar remover
        if (root == NULL) {
            cout << "Arvore vazia! Nao ha pessoas para remover." << endl;
            return;
        }
        PersonNode* existe = searchRec(root, nome);
        if (existe == NULL) {
            cout << "Pessoa '" << nome << "' nao encontrada!" << endl;
            return;
        }
        root = removeRec(root, nome);
        cout << "Pessoa '" << nome << "' removida com sucesso!" << endl;
    }
    
    // Buscar pessoa
    void search(string nome) {
        PersonNode* result = searchRec(root, nome);
        if (result != NULL) {
            cout << "Pessoa encontrada: " << result->nome << " (" << result->sexo 
                 << ", " << result->idade << " anos, " << result->peso << " kg)" << endl;
        } else {
            cout << "Pessoa '" << nome << "' nao encontrada!" << endl;
        }
    }
    
    // A.3: Gerar listas ordenadas por nome
    void generateGenderLists() {
        vector<PersonNode*> homens;
        vector<PersonNode*> mulheres;
        
        generateListsRec(root, homens, mulheres);
        
        cout << "\n=== LISTA DE HOMENS (Ordenada por Nome) ===" << endl;
        if (homens.empty()) {
            cout << "Nenhum homem na arvore." << endl;
        } else {
            for (size_t i = 0; i < homens.size(); i++) {
                cout << "Nome: " << homens[i]->nome << ", Sexo: " << homens[i]->sexo 
                     << ", Idade: " << homens[i]->idade << ", Peso: " << homens[i]->peso << " kg" << endl;
            }
            cout << "Total: " << homens.size() << " homens" << endl;
        }
        
        cout << "\n=== LISTA DE MULHERES (Ordenada por Nome) ===" << endl;
        if (mulheres.empty()) {
            cout << "Nenhuma mulher na arvore." << endl;
        } else {
            for (size_t i = 0; i < mulheres.size(); i++) {
                cout << "Nome: " << mulheres[i]->nome << ", Sexo: " << mulheres[i]->sexo 
                     << ", Idade: " << mulheres[i]->idade << ", Peso: " << mulheres[i]->peso << " kg" << endl;
            }
            cout << "Total: " << mulheres.size() << " mulheres" << endl;
        }
        
        cout << "\nTotal geral: " << (homens.size() + mulheres.size()) << " pessoas" << endl;
    }
    
    // Exibir todas as pessoas em ordem
    void displayAll() {
        cout << "\n=== TODAS AS PESSOAS (Ordenadas por Nome) ===" << endl;
        if (root == NULL) {
            cout << "arvore vazia!" << endl;
        } else {
            inOrderRec(root);
        }
    }
    
    // Verificar se a arvore esta vazia
    bool isEmpty() {
        return root == NULL;
    }
    
    // Inserir dados de exemplo
    void insertSampleData() {
        cout << "Inserindo dados de exemplo..." << endl;
        insert("Joao", 'M', 25, 70.5);
        insert("Maria", 'F', 30, 60.2);
        insert("Pedro", 'M', 35, 80.1);
        insert("Ana", 'F', 28, 55.8);
        insert("Carlos", 'M', 40, 75.3);
        insert("Julia", 'F', 22, 58.6);
        insert("Paulo", 'M', 32, 82.4);
        insert("Fernanda", 'F', 27, 62.7);
        insert("Ricardo", 'M', 45, 78.9);
        insert("Beatriz", 'F', 29, 59.3);
    }
};

// Funcao para exibir o menu
void displayMenu() {
    cout << "\n=== ARVORE COM DADOS PESSOAIS ===" << endl;
    cout << "1. Inserir pessoa" << endl;
    cout << "2. Buscar pessoa por nome" << endl;
    cout << "3. Exibir todas as pessoas (ordenadas por nome)" << endl;
    cout << "4. Gerar listas por sexo (A.3)" << endl;
    cout << "5. Inserir dados de exemplo" << endl;
    cout << "6. Remover pessoa" << endl;
    cout << "7. Estatisticas da arvore" << endl;
    cout << "8. Sair" << endl;
    cout << "Escolha uma opcao: ";
}

// Funcao para validar entrada do sexo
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
    int choice;
    string nome;
    char sexo;
    int idade;
    double peso;
    
    cout << "=== ARVORE COM DADOS PESSOAIS ===" << endl;
    cout << "Arvore binaria de busca com chave NOME" << endl;
    cout << "Geracao de listas ordenadas para homens e mulheres" << endl;
    
    do {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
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
                break;
                
            case 2:
                if (ptree.isEmpty()) {
                    cout << "Arvore vazia! Nao ha pessoas para buscar." << endl;
                } else {
                    cout << "Digite o nome a ser buscado: ";
                    cin.ignore();
                    getline(cin, nome);
                    ptree.search(nome);
                }
                break;
                
            case 3:
                ptree.displayAll();
                break;
                
            case 4:
                if (ptree.isEmpty()) {
                    cout << "Arvore vazia! Nao ha dados para gerar listas." << endl;
                } else {
                    cout << "\n--- GERANDO LISTAS POR SEXO ---" << endl;
                    ptree.generateGenderLists();
                }
                break;
                
            case 5:
                ptree.insertSampleData();
                break;
                
            case 6:
                if (ptree.isEmpty()) {
                    cout << "Arvore vazia! Nao ha pessoas para remover." << endl;
                } else {
                    cout << "Digite o nome da pessoa a ser removida: ";
                    cin.ignore();
                    getline(cin, nome);
                    ptree.remove(nome);
                }
                break;

            case 7:
                if (ptree.isEmpty()) {
                    cout << "Arvore vazia!" << endl;
                } else {
                    cout << "\n--- ESTATiSTICAS ---" << endl;
                    ptree.displayAll();
                }
                break;
                
            case 8:
                cout << "Saindo do programa..." << endl;
                break;
                
            default:
                cout << "Opcao invalida! Tente novamente." << endl;
        }
        
    } while (choice != 8);
    
    return 0;
}