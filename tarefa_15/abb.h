#ifndef abb_h
#define abb_h

typedef struct _node {
    int key;
    float val;
    struct _node *left;
    struct _node *right;
} Node;

typedef struct {
    Node *root;
    Node *temp; /* armazena o estado usado nas funcoes recursivas */
} ABB;

void inicializar(ABB *A);
int inserir_iterativo(ABB *A, int key, float val);
int inserir_recursivo(ABB *A, int key, float val);
float buscar_iterativo(ABB *A, int key);
float buscar_recursivo(ABB *A, int key);
void listar_elementos(ABB *A, FILE *f);

int remover(ABB *A, int key);
int altura(Node* node);
int balanceamento(Node* node);

#endif