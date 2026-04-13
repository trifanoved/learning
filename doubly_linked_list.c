#include "doubly_linked_list.h"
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

t_list2 *add_head2(t_list2 *head, int key){
    t_list2 *tmp = xmalloc(sizeof(t_list2));
    int i = 0;
    tmp -> data = key;
    for (i; i < N; i++){
        tmp -> s[i] = ((char) (65 + rand()%25));
    }
    tmp->prev = NULL;
    tmp->next = head;
    if (head != NULL) head->prev = tmp;
    return tmp;
}

void printlist2(t_list2 *tmp){
    if (tmp == NULL) {printf("[%p]\n", tmp); return;}
    while (tmp){
        int i = 0;
        printf("[%14p]<-[%14p]->[%14p]  ", tmp ->prev, tmp, tmp->next);
        printf("data: [%4ld] s: [", tmp->data);
        for (i; i < N; i++) printf("%c", tmp->s[i]);
        printf("]\n");
        tmp = tmp->next;
    }
    printf("-----------\n");
}

t_list2 *del_head2(t_list2 *head){
    t_list2 *tmp;
    if (head == NULL)  return NULL;
    tmp = head->next;
    if (tmp != NULL) tmp->prev = NULL;
    free(head);
    return tmp;
}

t_list2 *del_tail2(t_list2 *head){
    if (head == NULL) return NULL;
    if (head->next == NULL){
        free(head);
        return NULL;
    }
    t_list2 *curr = head;
    while(curr->next != NULL){
        curr = curr->next;
    }
    curr->prev->next = NULL;
    free(curr);
    return head;
}

t_list2 *del_ptr2(t_list2 *head, t_list2 *ptr){
    if (head == NULL || ptr == NULL) return head;
    if (ptr == head){
        head = head ->next;
        if (head != NULL) head->prev = NULL;
        free(ptr);
        return head;
    }
    ptr->prev->next = ptr->next;
    if (ptr->next != NULL) ptr->next->prev = ptr->prev;
    free(ptr);
    return head;
}

t_list2 *del_key2(t_list2 *head, int key){
    t_list2 *curr = head;
    while (curr != NULL){
        if (curr->data == key){
            if (curr ->prev == NULL) {
                head = curr->next;
                if (head != NULL) head ->prev = NULL;
            } 
            else{
                curr->prev->next = curr->next;
                if (curr->next != NULL) curr->next->prev = curr->prev;
            }
            free(curr);
            return head;
        }
        curr = curr->next;
    }
    return head;
}

t_list2 *add_akey2(t_list2 *head, int key, int data){
    t_list2 *curr = head;
    while (curr != NULL){
        if (curr->data == key){
            t_list2 *new_node = xmalloc(sizeof(t_list2));
            int i = 0;
            new_node ->data = data;
            for (i; i < N; i++){
                new_node -> s[i] = ((char) (65 + rand()%25));}
            new_node ->next = curr ->next;
            new_node->prev = curr;
            if (curr->next != NULL) curr->next->prev = new_node;
            curr->next = new_node;
            return head;
        }
        curr = curr->next;
    }
    return head;
}

t_list2 *add_bkey2(t_list2 *head, int key, int data){
    if (head == NULL) return head;
    if (head->data == key){
        head = add_head2(head, data);
        return head;
    }
    t_list2 *curr = head->next;
    while (curr != NULL){
        if (curr->data == key){
            t_list2 *new_node = xmalloc(sizeof(t_list2));
            int i = 0;
            for (i; i < N; i++){
                new_node -> s[i] = ((char) (65 + rand()%25));}
            new_node->data = data;
            new_node->next = curr;
            new_node->prev = curr->prev;
            curr->prev->next = new_node;
            curr->prev = new_node;
            return head;
        }
        curr = curr->next;
    }
    return head;
}

