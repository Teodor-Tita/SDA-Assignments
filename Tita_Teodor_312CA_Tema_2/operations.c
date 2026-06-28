/* Tita Teodor 312CA */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "header.h"

void operation_add(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie) {
	if (!trie) {
		return;
	}

	if (!list_with_files) {
		return;
	}

	file_node_t *file_new = malloc(sizeof(file_node_t));

	if (!file_new) {
		return;
	}

	char *read_id = malloc(256); // buffer pentru id
	
	if (!read_id) {
		free(file_new);
		return;
	}

	fscanf(file_index_in, "%s%d%d", read_id, &file_new -> score, &file_new -> number_keywords);
	
	file_node_t *curr = dll_get_node(list_with_files, read_id);

	if (curr) { // exista deja?? daca da
		fprintf(out, "EXISTS\n");
		char c;
		fscanf(file_index_in, "%c", &c);

		while (c != '\n') {
			c = fgetc(file_index_in);
		}

		free(file_new);
		free(read_id);
		return;
	}

	char *copy = malloc(strlen(read_id) + 1); // alocat pentru id sa fie copiat aici

	if (!copy) {
		return;
	}

	strcpy(copy, read_id);
	file_new -> id = copy;
	
	// vector cuvinte-cheie
	file_new -> keywords = malloc((file_new -> number_keywords) * sizeof(char *));

	if (!file_new -> keywords) {
		free(read_id);
		free(file_new);
		return;
	}

	char *temp = malloc(256);

	if (!temp) {
		free(read_id);
		free(file_new);
		return;
	}

	int o = 0; // urmeaza sa fie numarul adevarat de cuvinte dupa duplicate 
	int *after_duplicates = &o;

	for (int i = 0; i < file_new -> number_keywords; i++) {
		fscanf(file_index_in, "%s", temp);

		int verify_duplicate = 0;

		for (int j = 0; j < o; j++) { // verificare duplicate
			if (!strcmp(file_new -> keywords[j], temp)) {
				verify_duplicate = 1;
				break;
			}
		}

		if (verify_duplicate) {
			continue;
		}

		char *copy1 = malloc(strlen(temp) + 1);

		if (!copy1) {
			free(temp);
			free(read_id);
			return;
		}

		strcpy(copy1, temp);
		file_new -> keywords[o] = copy1;

		trie_insert(trie, copy1, file_new); // inserare in trie a cuvantului
		o++;
	}

	file_new -> number_keywords = *after_duplicates; // numar cuvinte cheie noi

	// adaugare fisier in lista, la final
	dll_add_nth_node(list_with_files, list_with_files -> size, file_new);

	fprintf(out, "OK\n");
	free(temp);
	free(read_id);
}

void operation_del(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie) {
	if (!trie) {
		return;
	}

	if (!list_with_files) {
		return;
	}

	char *read_id = malloc(256);

	if (!read_id) {
		return;
	}

	fscanf(file_index_in, "%s", read_id);
	
	file_node_t *curr = dll_get_node(list_with_files, read_id); // cautare fisier

	if (!curr) {
		fprintf(out, "NOT FOUND\n");
		free(read_id);
		return;
	}

	for (int i = 0; i < curr -> number_keywords; i++) { // stergerea pointerilor fisierului
		trie_remove(trie, curr -> keywords[i], curr -> id);
		free(curr -> keywords[i]);
	}

	free(curr -> keywords);
	free(curr -> id);

	int idx = 0; // urmeaza sa fie indexul fisierului, sa stiu unde sa elimin nodul
	file_node_t *temp = list_with_files -> head;

	while (temp != curr) {
		idx++;
		temp = temp -> next;
	}

	dll_remove_nth_node(list_with_files, idx);
	
	free(read_id);
	free(curr);
	fprintf(out, "OK\n");
}

void operation_addkw(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie) {
	if (!trie) {
		return;
	}

	if (!list_with_files) {
		return;
	}

	char *read_id = malloc(256);

	if (!read_id) {
		return;
	}
	
	char *keyword_buffer = malloc(256);

	if (!keyword_buffer) {
		free(read_id);
		return;
	}

	fscanf(file_index_in, "%s%s", read_id, keyword_buffer);
	
	file_node_t *curr = dll_get_node(list_with_files, read_id);

	if (!curr) {
		fprintf(out, "NOT FOUND\n");
		free(read_id);
		free(keyword_buffer);
		return;
	}

	char *copy1 = malloc(strlen(keyword_buffer) + 1); // copie pentru buffer

	if (!copy1) {
		free(read_id);
		free(keyword_buffer);
		return;
	}

	strcpy(copy1, keyword_buffer);

	for (int i = 0; i < curr -> number_keywords; i++) { // are acest cuvant cheie??
		if (strcmp(curr -> keywords[i], copy1) == 0) {
			fprintf(out, "OK\n");
			free(read_id);
			free(keyword_buffer);
			free(copy1);
			return;
		}
	}

	void *temp = realloc(curr -> keywords, (curr -> number_keywords + 1) * sizeof(char *));
	// fac loc cu realloc pentru cuvantul-cheie nou

	if (!temp) {
		free(read_id);
		free(keyword_buffer);
		free(copy1);
		return;
	} else {
		curr -> number_keywords++;
		curr -> keywords = temp;
		curr -> keywords[curr -> number_keywords - 1] = copy1;
		trie_insert(trie, copy1, (file_node_t *)curr);
	}

	free(read_id);
	free(keyword_buffer);
	fprintf(out, "OK\n");
}

void operation_delkw(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie) {
	if (!trie) {
		return;
	}

	if (!list_with_files) {
		return;
	}

	char *read_id = malloc(256);

	if (!read_id) {
		return;
	}
	
	char *keyword_buffer = malloc(256);

	if (!keyword_buffer) {
		free(read_id);
		return;
	}

	fscanf(file_index_in, "%s%s", read_id, keyword_buffer);
	
	file_node_t *curr = dll_get_node(list_with_files, read_id);

	if (!curr) {
		fprintf(out, "NOT FOUND\n");
		free(read_id);
		free(keyword_buffer);
		return;
	}

	char *copy1 = malloc(strlen(keyword_buffer) + 1);

	if (!copy1) {
		free(read_id);
		free(keyword_buffer);
		return;
	}

	strcpy(copy1, keyword_buffer);

	int ok = 0;
	for (int i = 0; i < curr -> number_keywords; i++) { // contine cuvantul cheie??
		if (strcmp(curr -> keywords[i], copy1) == 0) {
			ok = 1;
		}
	}

	if (!ok) { // daca nu l contine, se termina cu "OK"
		fprintf(out, "OK\n");
		free(read_id);
		free(keyword_buffer);
		free(copy1);
		return;
	}
	
	int idx; // index pentru a elimina cuvantul cheie

	for (int i = 0; i < curr -> number_keywords; i++) {
		if (strcmp(curr -> keywords[i], copy1) == 0) {
			idx = i;
			break;
		}
	}
		
	free(curr -> keywords[idx]);
	curr -> keywords[idx] = NULL;

	for (int i = idx; i < curr -> number_keywords - 1; i++) { // refacerea vectorului
		curr -> keywords[i] = curr -> keywords[i + 1];
	}
	
	if (curr -> number_keywords == 1) {
		free(curr -> keywords);
		curr -> keywords = NULL;
	} else {
		void *temp = realloc(curr -> keywords, (curr -> number_keywords - 1) * sizeof(char *));
		// micsorez vectorul cu realloc, ca daca tot l-am eliminat

		if (!temp) {
			free(read_id);
			free(keyword_buffer);
			return;
		}

		curr -> keywords = temp;
	}

	curr -> number_keywords--;
	trie_remove(trie, copy1, curr -> id); // sterg din trie cuvantul

	free(read_id);
	free(keyword_buffer);
	free(copy1);
	fprintf(out, "OK\n");
}

void operation_find(FILE *out, FILE *file_index_in, doubly_linked_list_t *list_with_files, trie_t *trie) {
	if (!trie) {
		return;
	}

	unsigned int index = 0; // eliminare fisiere fara cuvinte-cheie
	while (index < list_with_files -> size) {
		file_node_t *curr_verify = list_with_files -> head;
		for (unsigned int j = 0; j < index; j++) {
			curr_verify = curr_verify -> next;
		}

		if (curr_verify -> number_keywords == 0) {
			dll_remove_nth_node(list_with_files, index);
			free(curr_verify -> id);
			free(curr_verify);
		} else {
			index++;
		}
	}

	char *temp = malloc(256);
	
	if (!temp) {
		return;
	}

	fscanf(file_index_in, "%s", temp);

	trie_node_t *terminal_node = trie_search(trie, temp); // caut cuvantul in trie

	if (!terminal_node) {
		fprintf(out, "EMPTY\n");
		free(temp);
		return;
	}

	ref_node_for_list_t *curr = terminal_node -> head;

	if (!curr) {
		free(temp);
		fprintf(out, "EMPTY\n");
		return;
	}

	// vector cu stringuri ca sa fac bubble sort
	char **save_index = malloc(terminal_node -> n_files * sizeof(char *));

	if (!save_index) {
		free(temp);
		return;
	}

	for (int i = 0; i < terminal_node -> n_files; i++) {
		save_index[i] = curr -> file -> id;
		curr = curr -> next;
	}

	if (terminal_node -> end_of_word) {
		for (int i = 0; i < terminal_node -> n_files - 1; i++) { // bubble sort cu id uri
			for (int j = i + 1; j < terminal_node -> n_files; j++) {
				if (strcmp(save_index[i], save_index[j]) > 0) {
					char *aux = save_index[i];
					save_index[i] = save_index[j];
					save_index[j] = aux;
				}
			}
		}
	}

	fprintf(out, "%d", terminal_node -> n_files);

	for (int i = 0; i < terminal_node -> n_files; i++) {
		fprintf(out, " %s", save_index[i]);
	}

	fprintf(out, "\n");
	free(temp);
	free(save_index);
}

void operation_topk(FILE *out, FILE *file_index_in, trie_t *trie) {
	if (!trie) {
		return;
	}

	int k = 0;
	char *temp = malloc(256); 

	if (!temp) {
		return;
	}

	fscanf(file_index_in, "%s", temp);
	fgetc(file_index_in);
	fscanf(file_index_in, "%d", &k);

	trie_node_t *terminal_node = trie_search(trie, temp);

	if (!terminal_node) {
		fprintf(out, "EMPTY\n");
		free(temp);
		return;
	}

	ref_node_for_list_t *curr = terminal_node -> head;

	if (!curr) {
		fprintf(out, "EMPTY\n");
		free(temp);
		return;
	}

	file_node_t **save_files = malloc(terminal_node -> n_files * sizeof(file_node_t *));

	if (!save_files) {
		free(temp);
		return;
	}

	for (int i = 0; i < terminal_node -> n_files; i++) { // salvez pointerii catre fisiere
		save_files[i] = curr -> file;
		curr = curr -> next;
	}

	MaxHeap *heap = heap_create(); // creare maxheap

	if (!heap) {
		free(temp);
		return;
	} // mentiune -> sunt sortate dupa scor prin heap_insert si heap_pop prin file_cmp

	for (int i = 0; i < terminal_node -> n_files; i++) {
		heap_insert(heap, save_files[i]);
	}

	int how_many_files = 0; // stabilire k, daca e mai mare, sau mai mic

	if (k < terminal_node -> n_files) {
		how_many_files = k;	
	} else {
		how_many_files = terminal_node -> n_files;
	}

	file_node_t **file_from_heap = malloc(how_many_files * sizeof(file_node_t *));

	if (!file_from_heap) {
		free(temp);
		return;
	}

	fprintf(out, "%d ", how_many_files);

	// extragere cu scorul maxim
	for (int i = 0; i < how_many_files; i++) {
		file_node_t *result_from_pop = (file_node_t *)heap_pop(heap);
		file_from_heap[i] = result_from_pop;

		fprintf(out, "%s", file_from_heap[i] -> id);

		if (i < how_many_files - 1) {
			fprintf(out, " ");
		}
		
		if (i == how_many_files - 1) {
			fprintf(out, "\n");
		}
	}

	free(temp);
	free(save_files);
	free(file_from_heap);
	heap_free(heap);
}

void operation_print(FILE *out, doubly_linked_list_t *list_with_files, trie_t *trie) {
	if (!list_with_files) {
		return;
	}

	if (!trie) {
		return;
	}

	if (trie -> size == 0) {
		fprintf(out, "EMPTY\n");
		return;
	}

	char *buffer = malloc(101); // atat a cerut cerinta, 101, maximul posibil

	if (!buffer) {
		return;
	}

	trie_print_helper(out, trie, trie -> root, buffer, 0);

	free(buffer);
}

void operation_prefix(FILE *out, FILE *file_index_in, trie_t *trie) {
	if (!trie) {
		return;
	}

	char *temp = malloc(101);
	
	if (!temp) {
		return;
	}

	fscanf(file_index_in, "%s", temp);

	trie_node_t *curr = trie -> root;

	if (!curr) {
		fprintf(out, "EMPTY\n");
		free(temp);
		return;
	}

	int i = 0;
	int idx = 0;

	while (temp[i] != '\0') {
		char *pos = strchr(trie -> alphabet, temp[i]); // caut pozitia cu caracterele prefixului

		if (!pos) {
			fprintf(out, "EMPTY\n");
			free(temp);
			return;
		}

		idx = pos - trie -> alphabet;

		if (curr -> children[idx] == NULL) {
			fprintf(out, "EMPTY\n");
			free(temp);
			return;
		}

		curr = curr -> children[idx];
		i++;
	}

	int size = 0;
	file_node_t **arr = malloc(100 * sizeof(file_node_t *));

	if (!arr) {
		free(temp);
		return;
	}

	trie_prefix_helper(curr, trie, arr, &size); // preluarea fisierelor

	if (!size) {
		fprintf(out, "EMPTY\n");
		free(arr);
		free(temp);
		return;
	}

	for (int i = 0; i < size - 1; i++) { // bubble sort, ordine lexicografica
		for (int j = i + 1; j < size; j++) {
			if (strcmp(arr[i] -> id, arr[j] -> id) > 0) {
				file_node_t *aux = arr[i];
				arr[i] = arr[j];
				arr[j] = aux;
			}
		}
	}

	fprintf(out, "%d", size);

	for (int i = 0; i < size; i++) {
		fprintf(out, " %s", arr[i] -> id);
	}

	fprintf(out, "\n");

	free(arr);
	free(temp);
}
