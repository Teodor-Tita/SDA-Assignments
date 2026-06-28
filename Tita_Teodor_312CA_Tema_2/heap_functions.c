/* Tita Teodor 312CA */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

MaxHeap *heap_create() { // crearea maxheap
	MaxHeap *heap = malloc(sizeof(*heap));

	if (!heap) {
		return NULL;
	}

	heap -> arr = malloc(5 * sizeof(file_node_t *)); // 5 capacitate initiala

	if (!heap -> arr) {
		free(heap);
		return NULL;
	}

	heap -> capacity = 5;
	heap -> size = 0;

	return heap;
}

int file_cmp(file_node_t *file1, file_node_t *file2) {
	if (!file1) {
		return 0;
	}
	
	if (!file2) {
		return 0;
	}

	int score1 = file1 -> score;
	int score2 = file2 -> score;

	if (score1 != score2) { // diferenta de scor
		return score1 - score2;
	}

	int res = strcmp(file2 -> id, file1 -> id); // lexicografic
	return res;
}

void __heap_insert_fix(MaxHeap *heap, int pos) {
	if (!heap) {
		return;
	}

	while (pos > 0) { // reparatie heap
		int parent = (pos - 1) / 2;

		if (file_cmp((heap -> arr[parent]), (heap -> arr[pos])) < 0) { // se face interschimbare
			file_node_t *temp = heap -> arr[parent];
			heap -> arr[parent] = heap -> arr[pos];
			heap -> arr[pos] = temp;

			pos = parent;
		} else {
			break;
		}
	}
}

void heap_insert(MaxHeap *heap, void *data) { // inserare de pointer la fisier in heap
	if (!heap) {
		return;
	}

	file_node_t *file = (file_node_t *)data;

	heap -> arr[heap -> size] = file;

	__heap_insert_fix(heap, heap -> size);
	heap -> size++;

	if (heap -> size == heap -> capacity) { // verificare daca s-a umplut vectorul
		heap -> capacity *= 2;

		file_node_t **temp = realloc(heap -> arr, heap -> capacity * sizeof(file_node_t *));
		heap -> arr = temp;
	}
}

void heap_free(MaxHeap *heap) { // eliberare memorie
	if (!heap) {
		return;
	}

	free(heap -> arr);
	free(heap);
}

void __heap_pop_fix(MaxHeap *heap, int pos) { // reparatie heap
	if (!heap) {
		return;
	}

	int p = pos;

	while (1) {
		int index = p;
		int l = (p * 2) + 1; // copil stang
		int r = (p * 2) + 2; // copil drept

		if (l < heap -> size) { // copilul stang mai mare decat nodul acesta??
			if (file_cmp((heap -> arr[index]), (heap -> arr[l])) < 0) {
				index = l;
			}
		}

		if (r < heap -> size) { // copilul drept mai mare decat nodul acesta??
			if (file_cmp((heap -> arr[index]), (heap -> arr[r])) < 0) {
				index = r;
			}
		}

		if (index == p) { // nodul curent e cel mai mare deja
			break;
		}

		file_node_t *temp = heap -> arr[p]; // interschimbare cu cel mai mare copil gasit
		heap -> arr[p] = heap -> arr[index];
		heap -> arr[index] = temp;

		p = index;
	}
}

void *heap_pop(MaxHeap *heap) { // returneaza pointer la cel mai prioritar fisier
	file_node_t *aux = heap -> arr[0];

	heap -> arr[0] = heap -> arr[heap -> size - 1];
	heap -> size--;

	__heap_pop_fix(heap, 0);

	return aux;
}
