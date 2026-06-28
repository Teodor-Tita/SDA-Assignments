/*Tita Teodor - 312CA*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct dll_node_t {
	void *data;
	struct dll_node_t *next;
	struct dll_node_t *prev;
} dll_node_t;

typedef struct doubly_linked_list_t {
	dll_node_t *santinel_dll_t;
	unsigned int size_dll_t;
	unsigned int data_size;
} doubly_linked_list_t;

struct unit {
	int id;
	char type;
	int availability;
};

struct incident {
	int id;
	char priority[7];
	char *description;
	char status[11];
};

struct intervention {
	struct incident *incident;
	struct unit *unit;
};

struct system {
	struct unit *units;
	doubly_linked_list_t *incidents;
	doubly_linked_list_t *interventions;
	doubly_linked_list_t *queue_high;
	doubly_linked_list_t *queue_medium;
	doubly_linked_list_t *queue_low;
	doubly_linked_list_t *queue_available_units;
};

struct stack {
	doubly_linked_list_t *st;
};

doubly_linked_list_t *create_dll(unsigned int data_size) {
	doubly_linked_list_t *list = malloc(sizeof(doubly_linked_list_t));

	if (!list)
		return NULL;

	list->santinel_dll_t = malloc(sizeof(dll_node_t));
	list->size_dll_t = 0;
	list->data_size = data_size;

	if (!list->santinel_dll_t) {
		free(list);
		list = NULL;
		return NULL;
	}

	list->santinel_dll_t->data = NULL;
	list->santinel_dll_t->next = list->santinel_dll_t;
	list->santinel_dll_t->prev = list->santinel_dll_t;

	return list;
}

//adaug un nod oriunde specific intr-o lista
void dll_add_nth_node(doubly_linked_list_t *list, unsigned int n, const void *new_data)
{
	if (!list)
		return;

	dll_node_t *new = malloc(sizeof(dll_node_t));
	new->data = malloc(list->data_size);
	memcpy(new->data, new_data, list->data_size);
	dll_node_t *curr = list->santinel_dll_t;

	if (list->size_dll_t == 0) {
		new->next = list->santinel_dll_t;
		new->prev = list->santinel_dll_t;
		list->santinel_dll_t->next = new;
		list->santinel_dll_t->prev = new;
		list->size_dll_t++;

		return;
	}

	if (n == 0) {
		new->next = list->santinel_dll_t->next;
		new->prev = list->santinel_dll_t;
		list->santinel_dll_t->next->prev = new;
		list->santinel_dll_t->next = new;
		list->size_dll_t++;

		return;
	}

	if (n >= list->size_dll_t) {
		curr = list->santinel_dll_t->prev;
		new->prev = curr;
		curr->next = new;
		new->next = list->santinel_dll_t;
		list->santinel_dll_t->prev = new;
		list->size_dll_t++;
		
		return;
	}

	if (n < list->size_dll_t) {
		for (unsigned int i = 0; i < n; i++)
			curr = curr->next;

		new->prev = curr->prev;
		curr->prev->next = new;
		new->next = curr;
		curr->prev = new;
		list->size_dll_t++;

		return;
	}
}

//elimin un nod oriunde specific intr-o lista
dll_node_t *dll_remove_nth_node(doubly_linked_list_t *list, unsigned int n)
{
	if (!list || !list->size_dll_t)
		return NULL;

	dll_node_t *curr = list->santinel_dll_t;
	dll_node_t *current;

	if (list->size_dll_t == 1) {
		current = curr->next;
		curr->next = curr;
		curr->prev = curr;
		list->size_dll_t--;
		current->prev = NULL;
		current->next = current->prev;
		return current;
	}

	if (n == 0) {
		current = curr->next;
		curr->next = current->next;
		current->next->prev = curr;
		list->size_dll_t--;
		current->prev = NULL;
		current->next = current->prev;
		return current;
	}

	if (n >= (list->size_dll_t - 1)) {
		curr = list->santinel_dll_t->prev;
		curr->prev->next = list->santinel_dll_t;
		list->santinel_dll_t->prev = curr->prev;
		curr->prev = NULL;
		curr->next = NULL;
		list->size_dll_t--;
		return curr;
	}

	if (n < (list->size_dll_t - 1)) {
		for (unsigned int i = 0; i <= n; i++)
			curr = curr->next;
		
		curr->prev->next = curr->next;
		curr->next->prev = curr->prev;
		curr->prev = NULL;
		curr->next = NULL;
		list->size_dll_t--;
		return curr;
	}

	return NULL;
}

//creez acel vector de units
struct unit *create_list_teams(int *value) {
	int n;
	FILE *file = fopen("tema1.in", "rt");

	if (!file) {
		fprintf(stderr, "error\n");
		return NULL;
	}

	int verif = fscanf(file, "%d", &n);

	if (verif != 1)
		return NULL;
	
	*value = n;

	if (n > 50) {
		fclose(file);
		return NULL;
	}

	struct unit *number_teams = malloc(n * sizeof(struct unit));

	if (!number_teams) {
		fclose(file);
		return NULL;
	}

	for (int i = 0; i < n; i++) {
		int verif2 = fscanf(file, "%d %c", &number_teams[i].id, &number_teams[i].type);

		if (verif2 != 2)
			return NULL;

		if (number_teams[i].id)
			number_teams[i].availability = 1;
		else
			number_teams[i].availability = 0;
	}

	fclose(file);

	return number_teams;
}

//aici imi creez liste pentru ce am nevoie
struct system *entire_system() {
	struct system *syst = malloc(sizeof(struct system));

	if (!syst)
		return NULL;

	syst->queue_high = create_dll(sizeof(struct incident *));
	syst->queue_medium = create_dll(sizeof(struct incident *));
	syst->queue_low = create_dll(sizeof(struct incident *));
	syst->queue_available_units = create_dll(sizeof(struct unit *));

	if (!syst->queue_high || !syst->queue_medium || !syst->queue_low || !syst->queue_available_units)
		return NULL;

	syst->incidents = create_dll(sizeof(struct incident *));

	if (!syst->incidents) {
		free(syst->queue_high);
		syst->queue_high = NULL;
		free(syst->queue_medium);
		syst->queue_medium = NULL;
		free(syst->queue_low);
		syst->queue_low = NULL;
		free(syst->queue_available_units);
		syst->queue_available_units = NULL;
		free(syst);
		syst = NULL;

		return NULL;
	}

	syst->interventions = create_dll(sizeof(struct intervention));

	if (!syst->interventions) {
		free(syst->queue_high);
		syst->queue_high = NULL;
		free(syst->queue_medium);
		syst->queue_medium = NULL;
		free(syst->queue_low);
		syst->queue_low = NULL;
		free(syst->queue_available_units);
		syst->queue_available_units = NULL;
		free(syst);
		syst = NULL;

		return NULL;
	}

	struct incident *santinel = malloc(sizeof(struct incident));
	santinel->id = 0;
	strcpy(santinel->priority, "low");
	santinel->description = malloc(strlen("test incident") + 1);
	
	if (!santinel->description)
		return NULL;

	strcpy(santinel->description, "test incident");
	strcpy(santinel->status, "solved");

	dll_add_nth_node(syst->incidents, 0, &santinel);
	return syst;
}

//comanda ADD_INCIDENT
void add_one_incident(struct system *syst, FILE *file) {
	struct incident *incid = malloc(sizeof(struct incident));

	if (!incid)
		return;

	int verif = fscanf(file, "%d %s", &incid->id, incid->priority);

	if (verif != 2)
		return;

	char read_from_file[256];

	char *str = fgets(read_from_file, 256, file);

	if (!str)
		return;

	read_from_file[strcspn(read_from_file, "\n")] = '\0';

	if (read_from_file[0] == ' ')
		memmove(read_from_file, read_from_file + 1, strlen(read_from_file)); //scap de spatiul de dinainte pe care il citeste fgets

	incid->description = malloc(strlen(read_from_file) + 1);

	if (!incid->description) {
		free(incid);
		return;
	}

	strcpy(incid->description, read_from_file);

	dll_add_nth_node(syst->incidents, syst->incidents->size_dll_t, &incid);
	strcpy(incid->status, "queued");

	if (strncmp(incid->priority, "high", 4) == 0)
		dll_add_nth_node(syst->queue_high, syst->queue_high->size_dll_t, &incid);
	else if (strncmp(incid->priority, "medium", 6) == 0)
		dll_add_nth_node(syst->queue_medium, syst->queue_medium->size_dll_t, &incid);
	else if (strncmp(incid->priority, "low", 3) == 0)
		dll_add_nth_node(syst->queue_low, syst->queue_low->size_dll_t, &incid);
}

//cu ajutorul acestei functii imi populez lista de disponibilitate
void create_queue_for_available_units(struct system *syst, int *m) {
	if (!syst)
		return;

	for (int i = 0; i < *m; i++) {
		struct unit *temp = &syst->units[i];
		dll_add_nth_node(syst->queue_available_units, i, &temp);
	}
}

//functia pentru DISPATCH
void dispatch_f(FILE *file_out, struct system *syst, struct stack *st_pnt) {
	if (!syst || !st_pnt)
		return;

	if (!syst->queue_available_units->size_dll_t) {
		fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
		return;
	}

	if (syst->queue_high->size_dll_t) {
		struct intervention *new_intervention = malloc(sizeof(struct intervention));

		if (!new_intervention)
			return;

		dll_node_t *init_incid = dll_remove_nth_node(syst->queue_high, 0); //elimin primul incident (functia dll_remove_nth_node imi scade deja size_dll_t)
		dll_node_t *init_unit = dll_remove_nth_node(syst->queue_available_units, 0); //elimin primul echipaj

		new_intervention->incident = *(struct incident **)init_incid->data;// struct cu ** pentru ca e pointer catre incident, asa ca dereferentiez ca sa iau in sine incidentul
		new_intervention->unit = *(struct unit **)init_unit->data;

		strcpy(new_intervention->incident->status, "intervened");
		new_intervention->unit->availability = 0;

		dll_add_nth_node(syst->interventions, syst->interventions->size_dll_t, new_intervention); //interventia noua bagata la finalul listei
		dll_add_nth_node(st_pnt->st, st_pnt->st->size_dll_t, new_intervention);//aici e bagata in stack (functia dll_add_nth_node deja imi mareste size_dll_t)

		free(init_incid->data);
		free(init_unit->data);
		free(init_incid);
		free(init_unit);
		free(new_intervention);
	} else if (syst->queue_medium->size_dll_t) {
		struct intervention *new_intervention = malloc(sizeof(struct intervention));

		if (!new_intervention)
			return;

		dll_node_t *init_incid = dll_remove_nth_node(syst->queue_medium, 0);
		dll_node_t *init_unit = dll_remove_nth_node(syst->queue_available_units, 0);

		new_intervention->incident = *(struct incident **)init_incid->data;
		new_intervention->unit = *(struct unit **)init_unit->data;

		strcpy(new_intervention->incident->status, "intervened");
		new_intervention->unit->availability = 0;

		dll_add_nth_node(syst->interventions, syst->interventions->size_dll_t, new_intervention);
		dll_add_nth_node(st_pnt->st, st_pnt->st->size_dll_t, new_intervention);

		free(init_incid->data);
		free(init_unit->data);
		free(init_incid);
		free(init_unit);
		free(new_intervention);
	} else if (syst->queue_low->size_dll_t) {
		struct intervention *new_intervention = malloc(sizeof(struct intervention));

		if (!new_intervention)
			return;

		dll_node_t *init_incid = dll_remove_nth_node(syst->queue_low, 0);
		dll_node_t *init_unit = dll_remove_nth_node(syst->queue_available_units, 0);

		new_intervention->incident = *(struct incident **)init_incid->data;
		new_intervention->unit = *(struct unit **)init_unit->data;

		strcpy(new_intervention->incident->status, "intervened");
		new_intervention->unit->availability = 0;

		dll_add_nth_node(syst->interventions, syst->interventions->size_dll_t, new_intervention);
		dll_add_nth_node(st_pnt->st, st_pnt->st->size_dll_t, new_intervention);

		free(init_incid->data);
		free(init_unit->data);
		free(init_incid);
		free(init_unit);
		free(new_intervention);
	} else {
		fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
	}
}

//Functia de UNDO_LAST_DISPATCH
void undo_last_dispatch_f(FILE *file_out, struct stack *st_pnt, struct system *syst) {
	if (!st_pnt || !syst)
		return;

	if (!st_pnt->st->size_dll_t) {
		fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
		return;
	}

	unsigned int k = 0;
	dll_node_t *curr = syst->interventions->santinel_dll_t->next;
	dll_node_t *removed_one = NULL;

	while (st_pnt->st->size_dll_t) {
		removed_one = dll_remove_nth_node(st_pnt->st, st_pnt->st->size_dll_t - 1);

		//verific daca nu e solved
		if (!strcmp(((struct intervention *)removed_one->data)->incident->status, "solved")) {
			free(removed_one->data);
			free(removed_one);
			removed_one = NULL;
		} else
			break;
	}

	if (!removed_one) {
		fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
		return;
	}

	strcpy(((struct intervention *)removed_one->data)->incident->status, "queued");
	((struct intervention *)removed_one->data)->unit->availability = 1;

	// verific in functie de prioritate
	if (!strncmp(((struct intervention *)removed_one->data)->incident->priority, "high", 4))
		dll_add_nth_node(syst->queue_high, 0, &(((struct intervention *)removed_one->data)->incident));
	else if (!strncmp(((struct intervention *)removed_one->data)->incident->priority, "medium", 6))
		dll_add_nth_node(syst->queue_medium, 0, &(((struct intervention *)removed_one->data)->incident));
	else if (!strncmp(((struct intervention *)removed_one->data)->incident->priority, "low", 3))
		dll_add_nth_node(syst->queue_low, 0, &(((struct intervention *)removed_one->data)->incident));
	

	dll_add_nth_node(syst->queue_available_units, syst->queue_available_units->size_dll_t, &(((struct intervention *)removed_one->data)->unit));
	dll_node_t *list_removal = NULL;

	while (syst->interventions->size_dll_t > k) { //elimin interventia si din lista de interventii
		if (((struct intervention *)curr->data)->incident->id == ((struct intervention *)removed_one->data)->incident->id) {
			list_removal = dll_remove_nth_node(syst->interventions, k);

			if (!list_removal)
				return;

			break;
		}
		k++;
		curr = curr->next;
	}

	if (list_removal) {
		free(list_removal->data);
		list_removal->data = NULL;
		free(list_removal);
		list_removal = NULL;
	}

	free(removed_one->data);
	removed_one->data = NULL;
	free(removed_one);
	removed_one = NULL;
}

//SOLVED_INCIDENT
void solved_incident_f(FILE *file_out, struct system *syst, int id_inc) {
	int ok = 0;

	if (!syst)
		return;

	if (!syst->incidents)
		return;

	dll_node_t *curr = syst->interventions->santinel_dll_t->next;

	unsigned int i = 0;
	while (syst->interventions->size_dll_t > i) {
		if (((struct intervention *)curr->data)->incident->id == id_inc && !(strcmp(((struct intervention *)curr->data)->incident->status, "intervened"))) {
			strcpy(((struct intervention *)curr->data)->incident->status, "solved");
			((struct intervention *)curr->data)->unit->availability = 1;
			dll_add_nth_node(syst->queue_available_units, syst->queue_available_units->size_dll_t, &(((struct intervention *)curr->data)->unit));
			ok = 1;
		}
		curr = curr->next;
		i++;
	}

	//daca e "intervened", sau nu s-a gasit
	if (!ok)
		fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
}

//Functia de SHOW_UNIT
void show_unit_f(FILE *file_out, int id_unit, struct system *syst, int m) {
	if (!syst)
		return;

	int ok = 0;

	if (!syst->units)
		return;

	for (int i = 0; i < m; i++) { // aici verific prin id si prin cate echipaje am (m), astfel printez in fisier
		if (syst->units[i].id == id_unit) {
			if (syst->units[i].availability == 0)
				fprintf(file_out, "Unit %d is type %c and is unavailable\n", syst->units[i].id, syst->units[i].type);
			else if (syst->units[i].availability == 1)
				fprintf(file_out, "Unit %d is type %c and is available\n", syst->units[i].id, syst->units[i].type);
			
			ok = 1;
		} else if (syst->units[i].id == 0)
			break;
	}

	if (!ok)
		fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
}

//SHOW_INCIDENT
void show_incident_f(FILE *file_out, struct system *syst, int id_inc) {
	int ok = 0;

	if (!syst)
		return;

	dll_node_t *curr = syst->incidents->santinel_dll_t->next;

	if (!syst->incidents) {
		free(syst);
		syst = NULL;
		return;
	}

	for (unsigned int i = 0; i < syst->incidents->size_dll_t; i++) { // verific in functie de id si de marimea listei de incidente, dupa printez in fisier
		if ((*(struct incident **)curr->data)->id == id_inc) {
			fprintf(file_out, "Incident %d has %s priority, the following description: %s and is %s\n", (*(struct incident **)curr->data)->id, (*(struct incident **)curr->data)->priority, (*(struct incident **)curr->data)->description, (*(struct incident **)curr->data)->status);
			ok = 1;
		}
		curr = curr->next;
	}

	if (!ok)
		fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
}

//SHOW_INTERVENTIONS
void show_interventions_f(FILE *file_out, struct system *syst) {
	if (!syst)
		return;

	if (!syst->interventions)
		return;

	dll_node_t *curr = syst->interventions->santinel_dll_t->next;

	for (unsigned int i = 0; i < syst->interventions->size_dll_t; i++) { //pun in for pana la marimea listei de interventii unde printez in fisier ce se cere 
		fprintf(file_out, "Incident %d was assigned to unit %d, and has the following status: \"%s\"\n", ((struct intervention *)curr->data)->incident->id, ((struct intervention *)curr->data)->unit->id, ((struct intervention *)curr->data)->incident->status);
		curr = curr->next;
	}

	//in caz ca e goala lista de interventii
	if (!syst->interventions->size_dll_t)
		fprintf(file_out, "No intervention has been initiated\n");
}

//functie conceputa pentru eliberarea memoriei la toate listele prezente in tema
void dll_free(doubly_linked_list_t **pp_list)
{
	if (!(*pp_list))
		return;
	
	if ((*pp_list)->santinel_dll_t != NULL) {
		dll_node_t *curr = (*pp_list)->santinel_dll_t;
	
		for (unsigned int i = 0; i < (*pp_list)->size_dll_t + 1; i++) { // +1 si pentru santinela
			dll_node_t *aux = curr->next;
			if (curr->data)
				free(curr->data);

			free(curr);
			curr = aux;
		}
	}

	free(*pp_list);
	*pp_list = NULL;
}

int main(void) {
	int m, nr_commands, nr_teams, unit_id; //m = nr total de echipaje
	char unit_type;
	struct unit *list = create_list_teams(&m); //il preiau pe m de aici
	struct system *syst = entire_system();
	syst->units = list;
	struct stack *st_pnt = malloc(sizeof(struct stack));

	if (!syst || !st_pnt)
		return 0;

	if (!list)
		return 0;

	char filename[] = "tema1.in"; //deschid fisierele de input si output
	FILE *file = fopen(filename, "rt");

	if (!file) {
		fprintf(stderr, "error\n");
		return -1;
	}

	char filename_out[] = "tema1.out";
	FILE *file_out = fopen(filename_out, "wt");

	st_pnt->st = create_dll(sizeof(struct intervention));
	
	int verif1 = fscanf(file, "%d", &nr_teams);

	if (verif1 != 1)
		return 0;

	for (int i = 0; i < nr_teams; i++) {
		int verif4 = fscanf(file, "%d", &unit_id);

		if (verif4 != 1)
			return 0;

		fgetc(file); // trec peste acele spatii din file
		int verif5 = fscanf(file, "%c", &unit_type);

		if (verif5 != 1)
			return 0;

		fgetc(file);
	}

	int verif2 = fscanf(file, "%d", &nr_commands);

	if (verif2 != 1)
		return 0;

	create_queue_for_available_units(syst, &m); //lista de disponibilitate

	while (nr_commands) { //aici ruleaza while in functie de cate comenzi se gasesc in file
		int selected_id;
		char command[32];
		int verif3 = fscanf(file, "%s", command);

		if (verif3 != 1)
			return 0; 

		//verificarea fiecarei comenzi din fisier
		if (strncmp(command, "ADD_INCIDENT", 12) == 0)
			add_one_incident(syst, file);

		if (strncmp(command, "CHECK_UNITS_AVAILABILITY", 24) == 0)
			fprintf(file_out, "Number of available units: %d\n", syst->queue_available_units->size_dll_t);

		if (strncmp(command, "DISPATCH", 8) == 0)
			dispatch_f(file_out, syst, st_pnt);

		if (strncmp(command, "UNDO_LAST_DISPATCH", 18) == 0)
			undo_last_dispatch_f(file_out, st_pnt, syst);

		if (strncmp(command, "SOLVED_INCIDENT", 15) == 0) {
			int verif8 = fscanf(file, "%d", &selected_id);
			
			if (verif8 != 1)
				return 0;

			solved_incident_f(file_out, syst, selected_id);
		}

		if (strncmp(command, "SHOW_UNIT", 9) == 0) {
			int verif7 = fscanf(file, "%d", &selected_id);

			if (verif7 != 1)
				return 0;

			show_unit_f(file_out, selected_id, syst, m);
		}

		if (strncmp(command, "SHOW_INCIDENT", 13) == 0) {
			int verif6 = fscanf(file, "%d", &selected_id);

			if (verif6 != 1)
				return 0;

			show_incident_f(file_out, syst, selected_id);
		}

		if (strncmp(command, "SHOW_INTERVENTIONS", 18) == 0)
			show_interventions_f(file_out, syst);

		nr_commands--;
	}

	if (syst->incidents) { //free la ce alocasem la incidente, descrierea care era un pointer, iar apoi la data
		dll_node_t *curr = syst->incidents->santinel_dll_t;
		
		for (unsigned int i = 0; i < syst->incidents->size_dll_t + 1; i++) {
			if (curr && curr->data) {
				if (*(struct incident **)curr->data) {
					if ((*(struct incident **)curr->data)->description)
						free((*(struct incident **)curr->data)->description);
					
					free(*(struct incident **)curr->data);
				}
				*(struct incident **)curr->data = NULL;
			}
			curr = curr->next;
		}
	}

	//free la liste, fiind **pp_list la functia dll_free, iau adresa la fiecare pointer
	dll_free(&syst->queue_high);
	dll_free(&syst->queue_medium);
	dll_free(&syst->queue_low);
	dll_free(&syst->queue_available_units);
	dll_free(&syst->incidents);
	dll_free(&syst->interventions);
	dll_free(&st_pnt->st);
	free(syst->units);
	free(syst);
	free(st_pnt);

	fclose(file); //inchiderea fisierelor
	fclose(file_out);
	return 0;
}
