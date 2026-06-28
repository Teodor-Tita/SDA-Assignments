/* Tita Teodor 312CA */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

doubly_linked_list_t *dll_create() { // imi creeaza lista dublu inlantuita
	doubly_linked_list_t *list = malloc(sizeof(doubly_linked_list_t));

	if (!list) {
		return NULL;
	}

	list -> head = NULL;
	list -> size = 0;
	return list;
}

void dll_add_nth_node(doubly_linked_list_t *list, unsigned int n, file_node_t *new) {
	if (!new) {
		return;
	}

	if (!list) {
		return;
	}

	if (list -> size == 0) { // verifica daca e lista goala
		new -> next = NULL;
		new -> prev = NULL;
		list -> head = new;
		list -> size++;

		return;
	}

	if (n == 0) { // adaugare pe pozitia 0
		new -> next = list -> head;
		new -> prev = NULL;
		list -> head -> prev = new;
		list -> head = new;
		list -> size++;

		return;
	}

	file_node_t *curr = list -> head;

	if (n >= list -> size) { // adaugare la finalul listei
		curr = list -> head;

		while (curr -> next != NULL) {
			curr = curr -> next;
		}

		new -> prev = curr;
		curr -> next = new;
		new -> next = NULL;
		list -> size++;

		return;
	}


	for (unsigned int i = 0; i < n; i++) { // intre doua noduri adauga
		curr = curr -> next;
	}

	new -> prev = curr -> prev;
	curr -> prev -> next = new;
	new -> next = curr;
	curr -> prev = new;
	list -> size++;
}

file_node_t *dll_remove_nth_node(doubly_linked_list_t *list, unsigned int n) {
	if (!list || !list -> size) {
		return NULL;
	}

	file_node_t *curr = list -> head;
	file_node_t *current;

	if (list -> size == 1) { // golirea listei, are un element
		list -> head = NULL;
		list -> size--;
		curr -> prev = NULL;
		curr -> next = NULL;
		return curr;
	}

	if (n == 0) { // elimina head ul
		current = curr;
		list -> head = curr -> next;

		if (list -> head != NULL) {
			list -> head -> prev = NULL;
		}

		list -> size--;
		current -> prev = NULL;
		current -> next = NULL;
		return current;
	}

	if (n >= (list -> size - 1)) { // elimina ultimul element
		curr = list -> head;

		while (curr -> next != NULL) {
			curr = curr -> next;
		}
		
		curr -> prev -> next = NULL;
		curr -> prev = NULL;
		list -> size--;

		return curr;
	}

	if (n < (list -> size - 1)) { // elimina un element din interiorul listei
		for (unsigned int i = 0; i < n; i++) {
			curr = curr -> next;
		}
		
		curr -> prev -> next = curr -> next;
		curr -> next -> prev = curr -> prev;
		curr -> prev = NULL;
		curr -> next = NULL;
		list -> size--;
		return curr;
	}

	return NULL;
}

file_node_t *dll_get_node(doubly_linked_list_t *list, char *search_id) {   
	if (!list) {
		return NULL;
	}

	file_node_t *curr = list -> head;

	while (curr != NULL) {
		if (strcmp(curr -> id, search_id) == 0) { // returneaza nodul pe baza id ului sau
			return curr;
		}

		curr = curr -> next;
	}

	return NULL;
}

void dll_free(doubly_linked_list_t **pp_list) { // eliberarea memoriei listei
	if (!(*pp_list)) {
		return;
	}
	
	if ((*pp_list) -> head != NULL) {
		file_node_t *curr = (*pp_list) -> head;
	
		for (unsigned int i = 0; i < (*pp_list) -> size; i++) {
			file_node_t *aux = curr -> next;

			free(curr -> id);

			for (int j = 0; j < curr -> number_keywords; j++) {
				free(curr -> keywords[j]);
			}

			free(curr -> keywords);
			free(curr);
			curr = aux;
		}
	}

	free(*pp_list);
	*pp_list = NULL;
}
