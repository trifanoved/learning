#include "linked_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void *xmalloc(size_t size) {
    void *p = malloc(size);
    if (p == NULL) {
        perror("xmalloc");
        exit(1);
    }
    return p;
}

void printlist1(t_list1 *tmp){
    if (tmp == NULL) {printf("[%p]\n", tmp); return;}
    while (tmp){
        int i = 0;
        printf("[%14p]->[%14p]  ", tmp, tmp->next);
        printf("data: [%4ld] s: [", tmp->data);
        for (i; i < N; i++) printf("%c", tmp->s[i]);
        printf("]\n");
        tmp = tmp->next;
    }
    printf("-----------\n");
}

t_list1 *add_head1(t_list1 *head, int key){
    t_list1 *tmp = xmalloc(sizeof(t_list1));
    int i = 0;
    tmp -> data = key;
    for (i; i < N; i++){
        tmp -> s[i] = ((char) (65 + rand()%25));
    }
    tmp->next = head;
    return tmp; 
}

t_list1 *del_head1(t_list1 *head){
    t_list1 *tmp;
    if (head == NULL)  return NULL;
    tmp = head->next;
    free(head);
    return tmp;
}

t_list1 *del_tail1(t_list1 *head){
    if (head == NULL) return NULL;
    if (head->next == NULL){
        free(head);
        return NULL;
    }
    t_list1 *prev = NULL;
    t_list1 *curr = head;
    while(curr->next != NULL){
        prev = curr;
        curr = curr->next;
    }
    prev ->next = NULL;
    free(curr);
    return head;
}
t_list1 *del_ptr1(t_list1 *head, t_list1 *ptr){
    if (head == NULL || ptr == NULL) return head;
    if (ptr == head){
        head = head ->next;
        free(ptr);
        return head;
    }
    t_list1 *curr = head;
    while(curr != NULL && curr->next != ptr){
        curr = curr->next;
    }
    if (curr != NULL) {
        curr ->next = ptr->next;
        free(ptr);
    }
    return head;
}

t_list1 *del_key1(t_list1 *head, int key){
    t_list1 *curr = head;
    t_list1 *prev = NULL;
    while (curr != NULL){
        if (curr->data == key){
            if (prev == NULL) {
                head = curr->next;
            } 
            else{
                prev->next = curr->next;
            }
            free(curr);
            return head;
        }
        prev = curr;
        curr = curr->next;
    }
    return head;
}

t_list1 *add_akey1(t_list1 *head, int key, int data){
    t_list1 *curr = head;
    while (curr != NULL){
        if (curr->data == key){
            t_list1 *new_node = xmalloc(sizeof(t_list1));
            int i = 0;
            new_node ->data = data;
            for (i; i < N; i++){
                new_node -> s[i] = ((char) (65 + rand()%25));}
            new_node ->next = curr ->next;
            curr->next = new_node;
            return head;
        }
        curr = curr->next;
    }
    return head;
}

t_list1 *add_bkey1(t_list1 *head, int key, int data){
    if (head == NULL) return head;
    if (head->data == key){
        return add_head1(head, data);
    }
    t_list1 *curr = head->next;
    t_list1 *prev = head;
    while (curr != NULL){
        if (curr->data == key){
            t_list1 *new_node = xmalloc(sizeof(t_list1));
            int i = 0;
            for (i; i < N; i++){
                new_node -> s[i] = ((char) (65 + rand()%25));}
            new_node->data = data;
            new_node->next = curr;
            prev->next = new_node;
            return head;
        }
        prev = curr;
        curr = curr->next;
    }
    return head;
}


