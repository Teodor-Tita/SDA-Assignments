/* Tita Teodor 312CA */

#include <stdio.h>

typedef struct file_node_t {
	char *id;
	int score;
	char **keywords; // vector de string uri (* la char *)
	int number_keywords;
	struct file_node_t *prev, *next;
} file_node_t;

typedef struct doubly_linked_list_t {
	file_node_t *head;
	file_node_t *tail;
	unsigned int size;
} doubly_linked_list_t;

typedef struct ref_node_for_list_t {
	struct file_node_t *file;
	struct ref_node_for_list_t *next;
} ref_node_for_list_t;

typedef struct trie_node_t {
	int end_of_word;
	struct trie_node_t **children;
	ref_node_for_list_t *head;
	int n_files;
	int n_children;
} trie_node_t;

typedef struct trie_t {
	trie_node_t *root;
	int size;
	int alphabet_size;
	char *alphabet;
	int nNodes;
} trie_t;

typedef struct {
	file_node_t **arr;
	int size;
	int capacity;
} MaxHeap;

doubly_linked_list_t *dll_create();

void dll_add_nth_node(doubly_linked_list_t *list, unsigned int n, file_node_t *new);

file_node_t *dll_remove_nth_node(doubly_linked_list_t *list, unsigned int n);

file_node_t *dll_get_node(doubly_linked_list_t *list, char *search_id);

void dll_free(doubly_linked_list_t **pp_list);

trie_node_t *trie_create_node(trie_t *trie);

trie_t *trie_create(int alphabet_size, char *alphabet);

int trie_remove_helper(trie_t *trie, trie_node_t *curr, char *key, char *file_id);

void trie_remove(trie_t *trie, char *key, char *file_id);

void trie_free_helper(trie_t *trie, trie_node_t *curr);

void trie_free(trie_t **pTrie);

void trie_insert(trie_t *trie, char *key, file_node_t *file);

void *trie_search_helper(trie_t *trie, trie_node_t *curr, char *key);

void *trie_search(trie_t *trie, char *key);

void trie_print_helper(FILE *out, trie_t *trie, trie_node_t *curr, char *buffer, int pos);

void trie_prefix_helper(trie_node_t *curr, trie_t *trie, file_node_t **arr, int *size);

MaxHeap *heap_create();

int file_cmp(file_node_t *file1, file_node_t *file2);

void __heap_insert_fix(MaxHeap *heap, int pos);

void heap_insert(MaxHeap *heap, void *data);

void heap_free(MaxHeap *heap);

void __heap_pop_fix(MaxHeap *heap, int pos);

void *heap_pop(MaxHeap *heap);

void operation_add(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie);

void operation_del(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie);

void operation_addkw(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie);

void operation_delkw(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie);

void operation_find(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie);

void operation_topk(FILE *out, FILE *file_index_in, trie_t *trie);

void operation_print(FILE *out, doubly_linked_list_t *list_with_files, trie_t *trie);

void operation_prefix(FILE *out, FILE *file_index_in, trie_t *trie);
