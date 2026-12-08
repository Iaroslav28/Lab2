#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
int main(void){
    AvlSet *set = avlset_create();
    if(set == NULL){
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];
    int key;
    int32_t result;
    int status = EXIT_SUCCESS;
    while(scanf("%31s", cmd) == 1){
        if(scanf("%d", &key) != 1){
            break;
        }
        if(strcmp(cmd, "INSERT") == 0){
            avlset_insert(set, key);

        }else if(strcmp(cmd, "DELETE") == 0){
            avlset_delete(set, key);

        }else if(strcmp(cmd, "EXISTS") == 0){
            if(avlset_exists(set, key)){
                printf("TRUE\n");
            }else{
                printf("FALSE\n");
            }

        }else if(strcmp(cmd, "NEXT") == 0){
            if(avlset_next(set, key, &result)){
                printf("%d\n", result);
            }else{
                printf("NONE\n");
            }

        }else if(strcmp(cmd, "PREV") == 0){
            if(avlset_prev(set, key, &result)){
                printf("%d\n", result);
            }else{
                printf("NONE\n");
            }
        }
    }
    avlset_destroy(set);
    return status;
}
