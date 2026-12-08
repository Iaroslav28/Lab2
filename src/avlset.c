#include "avlset.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct node{
    int key;
    int height;
    struct node *left;
    struct node *right;
} Node;
struct AvlSet{
    Node *root;
};

Node *create_node(int key){
    Node *node = malloc(sizeof(Node));
    if(node == NULL){
        fprintf(stderr, "Unable to allocate memory\n");
        return NULL;
    }
    node -> key = key;
    node -> height = 0;
    node -> left = NULL;
    node -> right = NULL;
    return node;
}

void update_node(Node *node){
    int right_height = -1;
    int left_height = -1;
    if(node -> right != NULL){
        right_height = node -> right -> height;
    }
    if(node -> left != NULL){
        left_height = node -> left -> height;
    }
    if(right_height > left_height){
        node -> height = right_height + 1;
    }else{
        node -> height = left_height + 1;
    }
}

int balance_factor(Node *root){
    int left_height = -1;
    int right_height = -1;
    if(root -> left != NULL){
        left_height = root -> left -> height;
    }
    if(root -> right != NULL){
        right_height = root -> right -> height;
    }
    return right_height - left_height;
}

Node *rotate_left(Node *root){
    Node *temp = root -> right;
    root -> right = root -> right -> left;
    temp -> left = root;
    update_node(root);
    update_node(temp);
    return temp;
}

Node *rotate_right(Node *root){
    Node *temp = root -> left;
    root -> left = root -> left -> right;
    temp -> right = root;
    update_node(root);
    update_node(temp);
    return temp;
}

Node *balance(Node *root){
    update_node(root);
    int factor = balance_factor(root);
    if(factor > 1){
        if(balance_factor(root -> right) < 0){
            root -> right = rotate_right(root -> right);
        }
        return rotate_left(root);
    }
    if(factor < -1){
        if(balance_factor(root -> left) > 0){
            root -> left = rotate_left(root -> left);
        }
        return rotate_right(root);
    }
    return root;
}

int bst_exists(Node *root, int key){
    while(root != NULL){
        if(root -> key == key){
            return 1;
        }
        if(key < root -> key){
            root = root -> left;
        }else{
            root = root -> right;
        }
    }
    return 0;
}

Node *bst_next(Node *root, int key){
    Node *result = NULL;
    while(root != NULL){
        if(root -> key > key){
            result = root;
            root = root -> left;
        }else{
            root = root -> right;
        }
    }
    return result;
}

Node *bst_prev(Node *root, int key){
    Node *goal = NULL;
    while(root != NULL){
        if(root -> key < key){
            goal = root;
            root = root -> right;
        }else{
            root = root -> left;
        }
    }
    return goal;
}

Node *bst_insert(Node *root, int key){
    if(root == NULL){
        return create_node(key);
    }
    if(key < root -> key){
        root -> left = bst_insert(root -> left, key);
    }else if(key > root -> key){
        root -> right = bst_insert(root -> right, key);
    }else{
        return root;
    }
    return balance(root);
}

Node *bst_delete(Node *root, int key){
    if(root == NULL){
        return NULL;
    }
    if(key < root -> key){
        root -> left = bst_delete(root -> left, key);
    }else if(key > root -> key){
        root -> right = bst_delete(root -> right, key);
    }else{
        if(root -> left == NULL){
            Node *temp = root -> right;
            free(root);
            return temp;
        }
        if(root -> right == NULL){
            Node *temp = root -> left;
            free(root);
            return temp;
        }
        Node *temp = root -> right;
        while(temp -> left != NULL){
            temp = temp -> left;
        }
        root -> key = temp -> key;
        root -> right = bst_delete(root -> right, temp -> key);
    }
    return balance(root);
}

void tree_clear(Node *root){
    if(root == NULL){
        return;
    }
    tree_clear(root -> left);
    tree_clear(root -> right);
    free(root);
}


AvlSet *avlset_create(void){
    AvlSet *set = malloc(sizeof(AvlSet));
    if(set == NULL){
        fprintf(stderr, "Unable to allocate memory\n");
        return NULL;
    }
    set -> root = NULL;
    return set;
}

void avlset_clear(AvlSet *set){
    if(set == NULL){
        return;
    }
    tree_clear(set -> root);
    set -> root = NULL;
}

void avlset_destroy(AvlSet *set){
    avlset_clear(set);
    free(set);
}
void avlset_insert(AvlSet *set, int32_t key){
    set -> root = bst_insert(set -> root, key);
}
void avlset_delete(AvlSet *set, int32_t key){
    set -> root = bst_delete(set -> root, key);
}
bool avlset_exists(const AvlSet *set, int32_t key){
    return bst_exists(set -> root, key);
}
bool avlset_next(const AvlSet *set, int32_t key, int32_t *result){
    Node *node = bst_next(set -> root, key);
    if(node == NULL){
        return false;
    }
    *result = node -> key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result){
    Node *node = bst_prev(set -> root, key);
    if(node == NULL){
        return false;
    }
    *result = node -> key;
    return true;
}
