/* Tita Teodor 312CA */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

int main(void) {
	doubly_linked_list_t *file_list = dll_create(); // initializare lista + trie
	trie_t *trie = trie_create(26, "abcdefghijklmnopqrstuvwxyz");

	if (!trie) {
		return 0;
	}

	if (!file_list) {
		return 0;
	}

	FILE *index_in = fopen("indexare.in", "rt"); // deschidere fisier

	if (!index_in) {
		fprintf(stderr, "error\n");
		dll_free(&file_list);
		trie_free(&trie);
		return -1;
	}

	FILE *index_out = fopen("indexare.out", "wt"); // deschidere fisier

	if (!index_out) {
		fclose(index_in);
		fprintf(stderr, "error\n");
		dll_free(&file_list);
		trie_free(&trie);
		return -1;
	}

	int nr_commands = 0;
	fscanf(index_in, "%d", &nr_commands); // citire numar comenzi

	while (nr_commands) { // verificare comenzi
		char command[32];
		fscanf(index_in, "%s", command);

		if (strncmp(command, "ADD", 3) == 0 && strlen(command) == 3) {
			operation_add(index_out, index_in, file_list, trie);
		}

		if (strncmp(command, "DEL", 3) == 0 && strlen(command) == 3) {
			operation_del(index_out, index_in, file_list, trie);
		}

		if (strncmp(command, "ADDKW", 5) == 0) {
			operation_addkw(index_out, index_in, file_list, trie);
		}

		if (strncmp(command, "DELKW", 5) == 0) {
			operation_delkw(index_out, index_in, file_list, trie);
		}

		if (strncmp(command, "FIND", 4) == 0) {
			operation_find(index_out, index_in, file_list, trie);
		}

		if (strncmp(command, "TOPK", 4) == 0) {
			operation_topk(index_out, index_in, trie);
		}

		if (strncmp(command, "PRINT", 5) == 0) {
			operation_print(index_out, file_list, trie);
		}

		if (strncmp(command, "PREFIX", 6) == 0) {
			operation_prefix(index_out, index_in, trie);
		}

		nr_commands--;
	}

	fclose(index_out); // inchidere fisiere + eliberarea memoriei
	fclose(index_in);
	dll_free(&file_list);
	trie_free(&trie);
	return 0;
}
