#ifndef DOUBLY_LINKEDLIST_H
#define DOUBLY_LINKEDLIST_H

#define N 8

typedef struct Node2 {
    long int data;
    struct Node2 *prev;
    struct Node2 *next;
    char s[N];
} t_list2;

t_list2 *add_head2(t_list2 *head, int key);
void     printlist2(t_list2 *tmp);
t_list2 *del_head2(t_list2 *head);
t_list2 *del_tail2(t_list2 *head);
t_list2 *del_ptr2(t_list2 *head, t_list2 *ptr);
t_list2 *del_key2(t_list2 *head, int key);
t_list2 *add_akey2(t_list2 *head, int key, int data);
t_list2 *add_bkey2(t_list2 *head, int key, int data);

#endif