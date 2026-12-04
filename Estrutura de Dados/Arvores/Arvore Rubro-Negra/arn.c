#include <stdio.h>

// Arvore Rubro-Negra
//  Propriedades:
//    - ABB
//    - Nós pretos e vermelhos
//    - Raiz preta
//    - NULL é preto
//    - Não existem nós vermelhos consecutivos
//    - Altura Negra: o caminho da raiz até qualquer NULL
//      passa pela mesma quantidade de nós pretos
//

typedef struct node {
    int data;
    struct node *left;
    struct node *right;
    char color; // V = Vermelho, P = Preto
}node;


// 1- faca uma funcao que verifique se um elemento x existe na arvore rubro negra (tirar proveito da ordenacao)
int verify_x(node *root, int x) {
    if (root == NULL) {
        return 0;
    }
    if (root->data == x) {
        return 1;
    }
    if (x < root->data){
        return verify_x(root->left, x);
    } else {
        return verify_x(root->right, x);
    }
}



// 2- calcule a altura negra de uma arvore rubro negra

int alturanegra(node* a){
    if (a == NULL){
        return 1;
    }
    int h = alturanegra(a->left);
    if(a->color == 'p'){
        return h + 1;
    }
    return h;
}

// 3- dada uma arvore binaria de busca de nos vermelhos e pretos, verifique se ela tem a propriedade da altura negra (0 ou 1)

int altnegra(node* a){
    if (a == NULL) return 1;

    int altesq = altnegra(a->left);
    int altdir = altnegra(a->right);

    if(altesq == -1 || altdir == -1 ||  altesq != altdir){
        return -1;
    }
    return altesq + (a->color == 'p');
}

int verifyaltnegra(node* a){
    if (alturaNegra(a) == -1)
    return 0;
else
    return 1;

}

// 4- dada uma arvore binaria de busca de nos vermelhos e pretos, verifique se ela possui nos vermelhos consecutivos

int temvermelhos(node* a){
    if (a==NULL){
        return 0;
    }
    if((a->color == 'v') && (a->left != NULL && a->left->color == 'v') || (a->right != NULL && a->right->color == 'v')){
            return 1;
    }
    return temvermelhos(a->left) || temvermelhos(a->right);
}

// conta pretos menores ou iguais a x

int contapretos(node* a, int x){
    if(a==NULL) return 0;
    if(a->data > x) return contapretos(a->left, x);
    return (a->data == "p") + contapretos(a->left, x) + contapretos(a->right, x);
}



// implemente uma função que verifique se a atende a propriedade de não possuir dois nós consecutivos vermelhos.
 
int vermelhos(node* a){
    if (a == NULL)
    return 1;

    if((a->color == 'v') && (a->left != NULL && a->left->color == 'v') || (a->right != NULL && a->right->color == 'v'))
    return 0;

    return vermelhos(a->left) && vermelhos(a->right);
}
