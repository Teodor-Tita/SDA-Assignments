/* Tita Teodor 312CA */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

trie_node_t *trie_create_node(trie_t *trie) { // un nod nou in trie creat
	if (!trie) {
		return NULL;
	}

	trie_node_t *node = (trie_node_t *)malloc(sizeof(trie_node_t));
	node -> end_of_word = 0;
	node -> n_children = 0;
	node -> head = NULL;
	node -> n_files = 0;

	node -> children = malloc(26 * sizeof(trie_node_t *)); // vector de pointeri pentru copii

	for (int i = 0; i < 26; i++) {
		node -> children[i] = NULL;
	}

	trie -> nNodes++;
	return node;
}

trie_t *trie_create(int alphabet_size, char *alphabet) { // crearea trie-ului
	trie_t *trie = (trie_t *)malloc(sizeof(trie_t));

	if (!trie) {
		return NULL;
	}

	trie -> size = 0;
	trie -> nNodes = 0;
	trie -> alphabet_size = alphabet_size;

	trie -> alphabet = (char *)malloc(strlen(alphabet) + 1);

	if (trie -> alphabet) {
		strcpy(trie -> alphabet, alphabet);
	}

	trie -> root = trie_create_node(trie); // root e gol, nu are litere

	return trie;
}

int trie_remove_helper(trie_t *trie, trie_node_t *curr, char *key, char *file_id) {
	if (!curr) { // ajuta la eliminarea cuvantului din trie, un pointer cate unul
		return 0;
	}

	if (!trie) {
		return 0;
	}

	if (*key == '\0') { // capatul cuvantului ce trebuie modificat
		if (curr -> end_of_word) {
			ref_node_for_list_t *prev1 = NULL;
			ref_node_for_list_t *curr1 = curr -> head;

			while (curr1 != NULL) {
				if (strcmp(curr1 -> file -> id, file_id) == 0) {
					if (prev1 == NULL) {
						curr -> head = curr1 -> next;
					} else {
						prev1 -> next = curr1 -> next;
					}

					free(curr1);
					curr -> n_files--;
					break;
				}
				prev1 = curr1;
				curr1 = curr1 -> next;
			}

			if (curr -> n_files == 0) {
				curr -> end_of_word = 0;
				trie -> size--;
				
				if (curr -> n_children == 0) {
					return 1;
				} else {
					return 0;
				}

			}
		}
		return 0; 
	}

	char *pos = strchr(trie -> alphabet, *key); // pe ce ramura urmeaza sa cobor

	if (pos == NULL) {
		return 0;
	}

	int idx = pos - trie -> alphabet;
	if (curr -> children[idx]) {
		if (trie_remove_helper(trie, curr -> children[idx], key + 1, file_id)) {
			trie_node_t *curr1 = curr -> children[idx];
			free(curr1 -> children); 
			free(curr1);      // stergerea nodului copil
			curr -> children[idx] = NULL;

			curr -> n_children--;
			trie -> nNodes--;

			if (curr -> end_of_word == 0 && curr -> n_children == 0) {
				return 1;
			}

			return 0;
		}
	}
	return 0;
}

void trie_remove(trie_t *trie, char *key, char *file_id) {
	if (!trie) {
		return;
	}

	trie_remove_helper(trie, trie -> root, key, file_id); // apeleaza functia recursiva
}

void trie_free_helper(trie_t *trie, trie_node_t *curr) { // eliberarea memoriei pentru trie
	if (!trie) {
		return;
	}

	if (!curr) {
		return;
	}

	for (int i = 0; i < trie -> alphabet_size; i++) { // recursivitaate
		if (curr -> children[i]) {
			trie_free_helper(trie, curr -> children[i]);
		}
	}

	ref_node_for_list_t *curr1 = curr -> head;

	while (curr1 != NULL) { // eliberarea listei de pointeri ai nodului
		ref_node_for_list_t *aux = curr1 -> next;
		free(curr1);
		curr1 = aux;
	}

	free(curr -> children);
	free(curr);
}

void trie_free(trie_t** pTrie) { // eliberarea totala impreuna cu functia recursiva ajutatoare
	if (!pTrie) {
		return;
	}

	trie_free_helper(*pTrie, (*pTrie) -> root);
	free((*pTrie) -> alphabet);
	free(*pTrie);
	*pTrie = NULL;
}

void trie_insert(trie_t *trie, char *key, file_node_t *file) {
	if (trie == NULL) { // se insereaza un nou cuvant in trie
		return;
	}

	if (!file) {
		return;
	}

	trie_node_t* curr = trie -> root;

	for (int i = 0; key[i] != '\0'; i++) {
		char* pos = strchr(trie -> alphabet, key[i]);

		if (pos == NULL) {
			continue;
		}

		int idx = pos - trie -> alphabet;

		if (curr -> children[idx] == NULL) {
			curr -> children[idx] = trie_create_node(trie);
			curr -> n_children++;
		}

		curr = curr -> children[idx];
	}

	if (curr -> end_of_word == 0) { // marcaj nod terminal
		trie -> size++;
		curr -> end_of_word = 1;
	}

	ref_node_for_list_t *new_node = malloc(sizeof(ref_node_for_list_t));

	if (!new_node) {
		return;
	}

	// adaugarea pointerului la fisier in lista nodului
	new_node -> file = file;
	new_node -> next = curr -> head;
	curr -> head = new_node;
	curr -> n_files++; 
}

void *trie_search_helper(trie_t *trie, trie_node_t *curr, char *key) {
	if (!trie) {
		return NULL; // cauta un cuvant si returneaza nodul terminal daca il gaseste
	}

	if (!curr) {
		return NULL;
	}

	if (*key == '\0') {
		if (curr -> end_of_word) {
			return curr;
		} else {
			return NULL;
		}
	}

	int idx = *key - trie -> alphabet[0];
	return trie_search_helper(trie, curr -> children[idx], key + 1);
}

void *trie_search(trie_t *trie, char *key) {
	if (!trie) {
		return NULL;
	}

	return trie_search_helper(trie, trie -> root, key); // apeleaza functia recursiva
}

void trie_print_helper(FILE *out, trie_t *trie, trie_node_t *curr, char *buffer, int pos) {
	if (!curr) { // functia ajutatoare pentru operatia print
		return;
	}

	if (curr -> end_of_word) { // daca ajungem la finalul cuvantului, incepem afisarea
		buffer[pos] = '\0';
		fprintf(out, "%s %d", buffer, curr -> n_files);

		if (curr -> n_files > 0) {

			char **save_index = malloc(curr -> n_files * sizeof(char *));

			if (!save_index) {
				return;
			}

			ref_node_for_list_t *curr1 = curr -> head;

			for (int i = 0; i < curr -> n_files; i++) {
				save_index[i] = curr1 -> file -> id;
				curr1 = curr1 -> next;
			}

			// bubble sort pentru id uri
			for (int i = 0; i < curr -> n_files - 1; i++) {
				for (int j = i + 1; j < curr -> n_files; j++) {
					if (strcmp(save_index[i], save_index[j]) > 0) {
						char *aux = save_index[i];
						save_index[i] = save_index[j];
						save_index[j] = aux;
					}
				}
			}

			for (int i = 0; i < curr -> n_files; i++) {
				fprintf(out, " %s", save_index[i]);
			}

			free(save_index);
		}
		fprintf(out, "\n");
	}

	for (int i = 0; i < trie -> alphabet_size; i++) { // partea recursiva
		if (curr -> children[i] != NULL) {
			buffer[pos] = trie -> alphabet[i]; // contructia cuvantului
			trie_print_helper(out, trie, curr -> children[i], buffer, pos + 1); 
		}
	}
}

void trie_prefix_helper(trie_node_t *curr, trie_t *trie, file_node_t **arr, int *size) {
	if (!trie) { // functie ajutatoare pentru operatia prefix
		return;
	}

	if (!curr) {
		return;
	}

	if (curr -> end_of_word) {
		ref_node_for_list_t *list = curr -> head;
		
		while (list) { // verificarea duplicatelor + plasare in array
			int verify_duplicate = 0;

			for (int i = 0; i < *size; i++) {
				if (!strcmp(arr[i] -> id, list -> file -> id)) {
					verify_duplicate = 1;
				}
			}

			if (!verify_duplicate) {
				arr[*size] = list -> file;
				(*size)++;
			}

			list = list -> next;
		}
	}

	for (int i = 0; i < trie -> alphabet_size; i++) { // recursivitatea
		if (curr -> children[i]) { // parcurgerea urmatorilor copii
			trie_prefix_helper(curr -> children[i], trie, arr ,size);
		}
	}	
}