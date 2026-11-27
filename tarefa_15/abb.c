#include <stdio.h>
#include <stdlib.h>
#include "abb.h"


enum { L, R };

#define DEBUG 1

Node *_criar_node(int key, float val) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        perror("Erro ao criar node");
        return NULL;
    }

    node->key = key;
    node->val = val;
    node->left = NULL; 
    node->right = NULL; 
    
    return node;
}

void _balanceia(ABB **A);

void inicializar(ABB *A) {
    A->root = NULL;
    A->temp = NULL;
}

int inserir_iterativo(ABB *A, int key, float val) {
    Node *new_node = _criar_node(key, val);
    Node *temp, *pai;
    int esquerda, direita;

    if (new_node == NULL || A == NULL) {
        free(new_node);
        perror("inserir_iterativo");
        return 0;
    }

    if (A->root == NULL) {
        A->root = new_node;
        return 1;
    }

    temp = A->root;
    while (temp != NULL) {
        esquerda = 0;
        direita = 0;
        pai = temp;
        if (key < temp->key) {
            temp = temp->left;
            esquerda = 1;
        } else if (key > temp->key) {
            temp = temp->right;
            direita = 1;
        } else {
            printf("ERRO: chave %d ja existente na A\n", key);
            free(new_node);
            return 0;
        }
    }
    if (esquerda)
        pai->left = new_node;
    else if (direita)
        pai->right = new_node;

    return 1;
}

int inserir_recursivo(ABB *A, int key, float val) {
    Node *new_node = _criar_node(key, val);
    Node *temp;

    if (new_node == NULL || A == NULL) {
        free(new_node);
        perror("inserir_recursivo");
        return 0;
    }

    if (A->root == NULL) {
        A->root = new_node;
        return 1;
    }

    temp = A->temp;
    if (temp == NULL) {
        temp = A->root;
    }
    if (key < temp->key) {
        A->temp = temp->left;
        if (temp->left == NULL) {
            temp->left = new_node;
            /* _balanceia(A); */
            return 1;
        }
    } else if (key > temp->key) {
        A->temp = temp->right;
        if (temp->right == NULL) {
            temp->right = new_node;
            /* _balanceia(A); */
            return 1;
        }
    } else {
        printf("ERRO: chave %d ja existente na A\n", key);
        A->temp = NULL;
        free(new_node);
        return 0;
    }
    
    free(new_node);
    return inserir_recursivo(A, key, val);
}

float buscar_iterativo(ABB *A, int key) {
    Node *temp;

    if (A == NULL || A->root == NULL) {
        return -99999.99;
    }

    temp = A->root;
    while (temp != NULL && temp->key != key) {
        if (key < temp->key) {
            temp = temp->left;
        } else if (key > temp->key) {
            temp = temp->right;
        }
    }
    if (temp == NULL) {
        return -99999.99;
    }
    return temp->val;
}
float buscar_recursivo(ABB *A, int key) {
    Node *temp;
    float rval;

    if (A == NULL || A->root == NULL) {
        return -99999.99;
    }
    temp = A->temp;
    if (temp == NULL) {
        temp = A->root;
    }
    if (key < temp->key) {
        A->temp = temp->left;
        if (temp->left == NULL) {
            return -99999.99;
        }
        rval = buscar_recursivo(A, key);
    } else if (key > temp->key) {
        A->temp = temp->right;
        if (temp->right == NULL) {
            return -99999.99;
        }
        rval = buscar_recursivo(A, key);
    } else {
        A->temp = NULL;
        return temp->val;
    }

    return rval;
}
void listar_elementos(ABB *A, FILE *f) {
    Node *temp;
    if (A == NULL || A->root == NULL) {
        fputs(" ==== A vazia ====\n", f);
        return;
    }

    temp = A->temp;
    if (temp == NULL) {
        temp = A->root;
    }

    if (temp->left != NULL) {
        A->temp = temp->left;
        listar_elementos(A, f);
    }
    fprintf(f, "(Chave %d: %f)\n", temp->key, temp->val);

    A->temp = temp;
    if (temp->right != NULL) {
        A->temp = temp->right;
        listar_elementos(A, f);
    }

    A->temp = temp;
    return;
}

Node *_desce_node(Node* node, Node* pai, int dir) {
    /* 
    troca o node com o filho dele
    se dir = 0, troca com o filho esquerdo
    se dir = 1, troca com o filho direito
    retorna o node trocado
    */
    Node *temp, *filho;

    filho = (dir == L) ? node->left : node->right;
    if (filho == NULL) return NULL;
    
    if (pai != NULL) {
        if (pai->left == node) {
            pai->left = filho;
        } else {
            pai->right = filho;
        }
    }

    if (dir == L) {

        temp = node->right;
        node->left = filho->left;
        node->right = filho->right;
        filho->left = node;
        filho->right = temp;

    } else if (dir == R) {

        temp = node->left;
        node->left = filho->left;
        node->right = filho->right;
        filho->left = temp;
        filho->right = node;

    }

    return filho;
}

void _descer_node(ABB *A, Node *node, Node *pai) {
    /* 
    desce o node na direcao da subarvore maior
    ao chegar no final da arvore, o node eh apagado
    */
    int fb;

    if (pai == NULL) { /* muda a raiz da arvore */
        fb = balanceamento(node);
        if (fb > 0) {
            pai = _desce_node(node, pai, L);
        } else {
            pai = _desce_node(node, pai, R);
        }
        A->root = pai;
    }
        
    while (pai != NULL) {
        fb = balanceamento(node);
        if (fb > 0) {
            /* subarvore esquerda maior */
            pai = _desce_node(node, pai, L);

        } else {
            /* subarvore direita maior (ou as duas sao iguais) */
            pai = _desce_node(node, pai, R);
        }
    }
    /* desceu ate o final da arvore */
}

int remover(ABB *A, int key) {
    Node *node, *pai;

    if (A == NULL || A->root == NULL) {
        if (DEBUG) {
            printf("arvore nula/vazia\n");
        }
        return 1;
    }

    node = A->root;
    pai = NULL;

    while (node != NULL && node->key != key) {
        pai = node;

        if (key < node->key) {
            node = node->left;
        } else {
            node = node->right;
        }
    }

    if (node != NULL) {
        _descer_node(A, node, pai);
        /* liberamos node apos desce-lo */
        free(node);
        return 0;
    }

    return 1;

}

int altura(Node* node) {
    int lh, rh;

    if (node == NULL) return -1;

    lh = altura(node->left);
    rh = altura(node->right);

    if (lh > rh) {
        return lh + 1;
    } else {
        return rh + 1;
    }
}

int balanceamento(Node* node) {
    return altura(node->left) - altura(node->right);
}
