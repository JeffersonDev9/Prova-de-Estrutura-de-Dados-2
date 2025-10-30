#include <iostream>
#include <vector>

using namespace std;

// Estrutura do no com contador de ocorrencias
struct Node {
    int data;
    int count; // Contador de ocorrencias (A.4)
    Node* left;
    Node* right;
    
    Node(int value) {
        data = value;
        count = 1; // Inicia com 1 ocorrencia
        left = NULL;
        right = NULL;
    }
};

class BSTWithDuplicates {
private:
    Node* root;
    
    // A.4: Insercao com tratamento de duplicatas
    Node* insertRec(Node* node, int value) {
        if (node == NULL) {
            return new Node(value);
        }
        
        if (value < node->data) {
            node->left = insertRec(node->left, value);
        } else if (value > node->data) {
            node->right = insertRec(node->right, value);
        } else {
            // Valor duplicado: incrementa contador
            node->count++;
            cout << "Valor " << value << " duplicado! Contador: " << node->count << endl;
        }
        
        return node;
    }
    
    // A.4: Remocao com tratamento de duplicatas
    Node* removeRec(Node* node, int value) {
        if (node == NULL) {
            return NULL;
        }
        
        if (value < node->data) {
            node->left = removeRec(node->left, value);
        } else if (value > node->data) {
            node->right = removeRec(node->right, value);
        } else {
            // Encontrou o valor
            if (node->count > 1) {
                // Tem duplicatas: apenas decrementa o contador
                node->count--;
                cout << "Decrementando contador do valor " << value << ". Contador atual: " << node->count << endl;
                return node;
            } else {
                // Última ocorrencia: remove o no fisicamente
                cout << "Removendo última ocorrencia do valor " << value << endl;
                
                // Caso 1: No folha
                if (node->left == NULL && node->right == NULL) {
                    delete node;
                    return NULL;
                }
                // Caso 2: No com apenas um filho
                else if (node->left == NULL) {
                    Node* temp = node->right;
                    delete node;
                    return temp;
                } else if (node->right == NULL) {
                    Node* temp = node->left;
                    delete node;
                    return temp;
                }
                // Caso 3: No com dois filhos
                else {
                    Node* temp = findMin(node->right);
                    node->data = temp->data;
                    node->count = temp->count; // Copia tambem o contador
                    node->right = removeRec(node->right, temp->data);
                }
            }
        }
        
        return node;
    }
    
    // Funcao auxiliar para encontrar o no mínimo
    Node* findMin(Node* node) {
        while (node->left != NULL) {
            node = node->left;
        }
        return node;
    }
    
    // Funcao auxiliar para destruir a Arvore
    void destroyTree(Node* node) {
        if (node != NULL) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }
    
    // Buscar valor e retornar contador
    int searchCountRec(Node* node, int value) {
        if (node == NULL) {
            return 0;
        }
        
        if (value == node->data) {
            return node->count;
        } else if (value < node->data) {
            return searchCountRec(node->left, value);
        } else {
            return searchCountRec(node->right, value);
        }
    }
    
    // Mostrar todas as ocorrencias (travessia em ordem)
    void showOccurrencesRec(Node* node) {
        if (node != NULL) {
            showOccurrencesRec(node->left);
            cout << "Valor: " << node->data << " - Ocorrencias: " << node->count << endl;
            showOccurrencesRec(node->right);
        }
    }

public:
    BSTWithDuplicates() {
        root = NULL;
    }
    
    ~BSTWithDuplicates() {
        destroyTree(root);
    }
    
    // A.4: Insercao adaptada para duplicatas
    void insert(int value) {
        root = insertRec(root, value);
    }
    
    // A.4: Remocao adaptada para duplicatas
    void remove(int value) {
        if (root == NULL) {
            cout << "Arvore vazia! Nao ha elementos para remover." << endl;
            return;
        }
        
        int countBefore = searchCountRec(root, value);
        if (countBefore == 0) {
            cout << "Valor " << value << " nao encontrado na arvore!" << endl;
            return;
        }
        
        root = removeRec(root, value);
        
        int countAfter = searchCountRec(root, value);
        if (countAfter == 0) {
            cout << "Valor " << value << " completamente removido da arvore." << endl;
        }
    }
    
    // Verificar se a arvore esta vazia
    bool isEmpty() {
        return root == NULL;
    }
    
    // Buscar valor e mostrar contador
    void search(int value) {
        int count = searchCountRec(root, value);
        if (count > 0) {
            cout << "Valor " << value << " encontrado " << count << " vez(es) na arvore." << endl;
        } else {
            cout << "Valor " << value << " nao encontrado na arvore." << endl;
        }
    }
    
    // Inserir sequencia de números
    void insertSequence(const vector<int>& sequence) {
        for (size_t i = 0; i < sequence.size(); i++) {
            insert(sequence[i]);
        }
    }
    
    // Mostrar todas as ocorrencias
    void showAllOccurrences() {
        if (root == NULL) {
            cout << "Arvore vazia! Nao ha ocorrencias para mostrar." << endl;
        } else {
            cout << "\n=== TODAS AS OCORRENCIAS NA ARVORE ===" << endl;
            showOccurrencesRec(root);
        }
    }
    
    // Remover todas as ocorrencias de um valor
    void removeAllOccurrences(int value) {
        int count = searchCountRec(root, value);
        if (count == 0) {
            cout << "Valor " << value << " nao encontrado na arvore!" << endl;
            return;
        }
        
        cout << "Removendo todas as " << count << " ocorrencias do valor " << value << "..." << endl;
        while (searchCountRec(root, value) > 0) {
            remove(value);
        }
        cout << "Todas as ocorrencias do valor " << value << " foram removidas." << endl;
    }
};

// Funcao para exibir o menu
void displayMenu() {
    cout << "\n=== ARVORE BINARIA COM DUPLICATAS ===" << endl;
    cout << "1. Inserir elemento" << endl;
    cout << "2. Remover uma ocorrencia" << endl;
    cout << "3. Remover todas as ocorrencias de um valor" << endl;
    cout << "4. Buscar elemento e mostrar ocorrencias" << endl;
    cout << "5. Mostrar todas as ocorrencias" << endl;
    cout << "6. Inserir sequencia de teste" << endl;
    cout << "7. Sair" << endl;
    cout << "Escolha uma opcao: ";
}

// Funcao para demonstrar o funcionamento com exemplo
void demonstrateExample() {
    cout << "\n=== DEMONSTRACAO A.4 ===" << endl;
    BSTWithDuplicates bst;
    
    cout << "Inserindo valores: 10, 5, 15, 5, 10, 10, 20" << endl;
    bst.insert(10);
    bst.insert(5);
    bst.insert(15);
    bst.insert(5);  // Duplicata
    bst.insert(10); // Duplicata
    bst.insert(10); // Duplicata
    bst.insert(20);
    
    cout << "\nMostrando todas as ocorrencias:" << endl;
    bst.showAllOccurrences();
    
    cout << "\nBuscando valor 10:" << endl;
    bst.search(10);
    
    cout << "\nRemovendo uma ocorrencia de 10:" << endl;
    bst.remove(10);
    
    cout << "\nBuscando valor 10 apos remocao:" << endl;
    bst.search(10);
    
    cout << "\nMostrando todas as ocorrencias apos remocao:" << endl;
    bst.showAllOccurrences();
    
    cout << "\nRemovendo todas as ocorrencias de 5:" << endl;
    bst.removeAllOccurrences(5);
    
    cout << "\nMostrando todas as ocorrencias finais:" << endl;
    bst.showAllOccurrences();
}

int main() {
    BSTWithDuplicates bst;
    int choice, value;
    
    cout << "=== ARVORE BINARIA COM DUPLICATAS ===" << endl;
    cout << "Adaptacao dos algoritmos para tratar conteúdos-chave repetidos" << endl;
    cout << "Cada no mantem um contador de ocorrencias" << endl;
    
    do {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                cout << "Digite o valor a ser inserido: ";
                cin >> value;
                bst.insert(value);
                break;
                
            case 2:
                if (bst.isEmpty()) {
                    cout << "Arvore vazia! Nao ha elementos para remover." << endl;
                } else {
                    cout << "Digite o valor a ser removido (uma ocorrencia): ";
                    cin >> value;
                    bst.remove(value);
                }
                break;
                
            case 3:
                if (bst.isEmpty()) {
                    cout << "Arvore vazia! Nao ha elementos para remover." << endl;
                } else {
                    cout << "Digite o valor para remover TODAS as ocorrencias: ";
                    cin >> value;
                    bst.removeAllOccurrences(value);
                }
                break;
                
            case 4:
                if (bst.isEmpty()) {
                    cout << "Arvore vazia!" << endl;
                } else {
                    cout << "Digite o valor a ser buscado: ";
                    cin >> value;
                    bst.search(value);
                }
                break;
                
            case 5:
                bst.showAllOccurrences();
                break;
                
            case 6:
                {
                    vector<int> testSeq;
                    testSeq.push_back(10);
                    testSeq.push_back(5);
                    testSeq.push_back(15);
                    testSeq.push_back(5);
                    testSeq.push_back(10);
                    testSeq.push_back(20);
                    testSeq.push_back(15);
                    testSeq.push_back(10);
                    
                    bst.insertSequence(testSeq);
                    cout << "Sequencia de teste inserida: 10, 5, 15, 5, 10, 20, 15, 10" << endl;
                    cout << "Mostrando ocorrencias:" << endl;
                    bst.showAllOccurrences();
                }
                break;
                
            case 7:
                cout << "Saindo do programa..." << endl;
                break;
                
            default:
                cout << "Opcao invalida! Tente novamente." << endl;
        }
        
    } while (choice != 7);
    
    return 0;
}