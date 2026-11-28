/* libspl spl_list.c: the intrusive two-word list. mwccarm emits reverse source order. */
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_cp.h"
#include "nitro/fx/fx_vec.h"
#include "private/spl_particle_views.h"
#include "types.h"

extern u32 gSPLRandomState;

/* The particle engine's intrusive list; see SPLList_Erase. */
typedef struct Node {
    struct Node *next; /* 0x0 */
    struct Node *prev; /* 0x4 */
} Node;

typedef struct List {
    Node *head; /* 0x0 */
    int count;  /* 0x4 */
} List;

/* Push node onto the front of list. */
void SPLList_PushFront(List *list, Node *node) {
    Node *old = list->head;
    if (old == 0) {
        list->head = node;
        node->prev = node->next = 0;
    } else {
        node->next = old;
        node->prev = 0;
        list->head->prev = node;
        list->head = node;
    }
    list->count++;
}

/* The particle engine's intrusive list; see SPLList_Erase. */

/* Pop the head of list, or 0 when it is empty. */
Node *SPLList_PopFront(List *list) {
    Node *popped = 0;
    Node *head = list->head;
    if (head != 0) {
        popped = head;
        list->head = head->next;
        if (list->head != 0) {
            head->next->prev = 0;
        }
        list->count--;
    }
    return popped;
}

/* The particle engine's two-word intrusive list (SPLList_PopFront pops,
   SPLList_PushFront pushes): each element starts with next/prev links, whatever
   its type (Particle::System, ParticleNode, a free-pool node). */

/* Unlink n from l and return it. */
Node *SPLList_Erase(List *l, Node *n) {
    if (n->next == 0) {
        if (l->head == n)
            l->head = 0;
        else
            n->prev->next = 0;
    } else {
        if (l->head == n) {
            l->head = n->next;
            l->head->prev = 0;
        } else {
            n->next->prev = n->prev;
            n->prev->next = n->next;
        }
    }
    l->count--;
    return n;
}
