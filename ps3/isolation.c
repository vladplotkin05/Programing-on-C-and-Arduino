#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct tnode {
    double field; 
    struct tnode *left;  
    struct tnode *right; 
};

struct tnode* createNode(double val) {
    struct tnode* new_node = (struct tnode*)malloc(sizeof(struct tnode));
    new_node->field = val;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

struct tnode* addnode(double x, struct tnode *tree) {
    if (tree == NULL) { 
        tree =  createNode(x); 
    } else if (x < tree->field) {
        tree->left = addnode(x, tree->left);
    } else {
        tree->right = addnode(x, tree->right);
    }
    return tree;
}

void freemem(struct tnode *tree) {
    if(tree != NULL) {
        freemem(tree->left);
        freemem(tree->right);
        free(tree);
    }
}

bool isol(struct tnode *tree1, struct tnode *tree2) {
    if (tree1 == NULL && tree2 == NULL) {
        return true;
    } else if(tree1 != NULL && tree2 != NULL) {
        return isol(tree1->left, tree2->left) && isol(tree1->right, tree2->right);
    }
    // if(tree1->left != NULL && tree2->left != NULL) {
    //     if(isol(tree1->left,tree2->left) == false) {
    //         return false;
    //     }
    // }
    // if(tree1->right != NULL && tree2->right != NULL) {
    //     if(isol(tree1->right,tree2->right) == false) {
    //         return false;
    //     }
    // }
    return false;
}

int main() {
    int n_tree;
    int n_tnode;
    scanf("%d", &n_tree);
    scanf("%d", &n_tnode);
    struct tnode* rr[n_tree];
    for(int i = 0; i < n_tree; i++) {
        rr[i] = NULL;
        for(int j = 0; j < n_tnode; j++) {
            double val;
            scanf("%lf", &val);
            rr[i] = addnode(val, rr[i]);
        }   
    }
    // isol(tree1, tree2);
    int count = 0;
    for(int i = 0; i < n_tree; i++) {
        bool exception = true;
        for(int j = 0; j < i; j++) { 
            if(isol(rr[i], rr[j])) {
                exception = false;
                break;
            }
        }
        if(exception) {
            count++;
        }
    }

    printf("%d\n", count);

    //free memory
    for (int i = 0; i < n_tree; i++) {
        freemem(rr[i]);
    }

    return 0;
}
