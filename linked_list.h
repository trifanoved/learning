#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#define N 8

typedef struct Node1 {
    long int data;
    struct Node1 *next;
    char s[N];
} t_list1;

t_list1 *add_head1(t_list1 *head, int key);
void     printlist1(t_list1 *tmp);
t_list1 *del_head1(t_list1 *head);
t_list1 *del_tail1(t_list1 *head);
t_list1 *del_ptr1(t_list1 *head, t_list1 *ptr);
t_list1 *del_key1(t_list1 *head, int key);
t_list1 *add_akey1(t_list1 *head, int key, int data);
t_list1 *add_bkey1(t_list1 *head, int key, int data);

#endif