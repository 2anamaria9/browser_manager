//PARASCHIV Ana-Maria - 314CA
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>
#define NMAX 100
#define DIE(assertion, call_description)				\
	do {								\
		if (assertion) {					\
			fprintf(stderr, "(%s, %d): ",			\
					__FILE__, __LINE__);		\
			perror(call_description);			\
			exit(errno);				        \
		}							\
	} while (0)

//struct pt a retine datele despre o pagina
typedef struct page
{
	int id;
	char url[50];
	char *description;
} page;

//struct pt a retine datele despre paginile din stive
typedef struct ll_node
{
	struct page *data;
	struct ll_node *next;
} ll_node;

//struct pt a retine datele despre lista simplu inlantuita de pagini din stiva
typedef struct linked_list
{
	struct ll_node *head;
	unsigned int size;
} linked_list;

//struct pt a retine datele despre stiva
typedef struct stack
{
	struct linked_list *list;
} stack;

//struct pt a retine datele despre tab
typedef struct tab
{
	int id;
	struct page *currentPage;
	struct stack *backwardStack;
	struct stack *forwardStack;
} tab;

//struct pt a retine datele despre tab-urile din lista
typedef struct dll_node
{
	struct tab *data;
	struct dll_node *next, *prev;
} dll_node;

//struct pt a retine datele despre lista dublu inlantuita de tab-uri
typedef struct tablist
{
	struct dll_node *head;
	unsigned int size;
} tablist;

//struct pt a retine datele despre browser
typedef struct browser
{
	struct tab *current;
	struct tablist list;
} browser;

//functie care creeaza pagina implicita
page *def_page(void) {
	page *p = malloc(sizeof(page));
	DIE(!p, "Malloc failed");
	p->id = 0;
	strcpy(p->url, "https://acs.pub.ro/");
	p->description = malloc(17 * sizeof(char));
	DIE(!p->description, "Malloc failed");
	strcpy(p->description, "Computer Science");
	return p;
}

//functie care creeaza o lista dublu inlantuita de tab-uri cu santinela
tablist *create_tablist(void) {
	tablist *list = malloc(sizeof(tablist));
	DIE(!list, "Malloc failed");
	//crearea santinelei
	list->head = malloc(sizeof(dll_node));
	DIE(!list->head, "Malloc failed");
	list->head->data = NULL;
	list->head->prev = list->head;
	list->head->next = list->head;
	//crearea tab-ului implicit
	tab *new_tab = malloc(sizeof(tab));
	DIE(!new_tab, "Malloc failed");
	new_tab->id = 0;
	new_tab->currentPage = def_page();
	new_tab->backwardStack = malloc(sizeof(stack));
	DIE(!new_tab->backwardStack, "Malloc failed");
	new_tab->backwardStack->list = malloc(sizeof(linked_list));
	DIE(!new_tab->backwardStack->list, "Malloc failed");
	new_tab->backwardStack->list->head = NULL;
	new_tab->backwardStack->list->size = 0;
	new_tab->forwardStack = malloc(sizeof(stack));
	DIE(!new_tab->forwardStack, "Malloc failed");
	new_tab->forwardStack->list = malloc(sizeof(linked_list));
	DIE(!new_tab->forwardStack->list, "Malloc failed");
	new_tab->forwardStack->list->head = NULL;
	new_tab->forwardStack->list->size = 0;
	dll_node *new_node = malloc(sizeof(dll_node));
	DIE(!new_node, "Malloc failed");
	new_node->data = new_tab;
	new_node->next = list->head;
	new_node->prev = list->head;
	list->head->next = new_node;
	list->head->prev = new_node;
	list->size = 1;
	return list;
}

//functie care creeaza browser-ul
browser *create_browser(void) {
	browser *br = malloc(sizeof(browser));
	DIE(!br, "Malloc failed");
	tablist *tmp = create_tablist();
	br->list = *tmp;
	free(tmp);
	br->current = br->list.head->next->data;
	return br;
}

//functie care creeaza un tab nou si il adauga in lista
void new_tab(browser *br, int nr) {
	if (!br)
		return;
	tab *new_tab = malloc(sizeof(tab));
	DIE(!new_tab, "Malloc failed");
	//setarea paginii curente la pagina implicita
	new_tab->currentPage = def_page();
	//crearea stivelor
	new_tab->backwardStack = malloc(sizeof(stack));
	DIE(!new_tab->backwardStack, "Malloc failed");
	new_tab->backwardStack->list = malloc(sizeof(linked_list));
	DIE(!new_tab->backwardStack->list, "Malloc failed");
	new_tab->backwardStack->list->head = NULL;
	new_tab->backwardStack->list->size = 0;
	new_tab->forwardStack = malloc(sizeof(stack));
	DIE(!new_tab->forwardStack, "Malloc failed");
	new_tab->forwardStack->list = malloc(sizeof(linked_list));
	DIE(!new_tab->forwardStack->list, "Malloc failed");
	new_tab->forwardStack->list->head = NULL;
	new_tab->forwardStack->list->size = 0;
	//atribuirea unui id unic
	new_tab->id = nr;
	//noul tab devine tab-ul curent
	br->current = new_tab;
	dll_node *new_node = malloc(sizeof(dll_node));
	DIE(!new_node, "Malloc failed");
	new_node->data = new_tab;
	//adaugarea tab-ului in lista
	br->list.head->prev->next = new_node;
	new_node->prev = br->list.head->prev;
	new_node->next = br->list.head;
	br->list.head->prev = new_node;
	br->list.size++;
}

//functie care afiseaza id-urile tab-urilor si descrierea paginii curente
void print_list(browser *br, FILE *output) {
	if (!br)
		return;
	//se gaseste tab-ul curent in lista si se afiseaza id-urile de la el incolo
	dll_node *aux = br->list.head->next;
	while (aux->data != br->current)
		aux = aux->next;
	for (unsigned int i = 0; i <= br->list.size; i++) {
		if (aux->data)
			fprintf(output, "%d ", aux->data->id);
		aux = aux->next;
	}
	//se afiseaza descrierea paginii curente
	fprintf(output, "\n%s\n", br->current->currentPage->description);
}

//functie ajutatoare de afisare a paginilor din stiva forward
void print_forwardstack(ll_node *curr, FILE *output) {
	if (!curr)
		return;
	print_forwardstack(curr->next, output);
	fprintf(output, "%s\n", curr->data->url);
}

//functie de afisare a istoricului tab-ului cu id-ul dat
void print_history(browser *br, int id, FILE *output) {
	if (!br)
		return;
	//se verifica daca exista tab-ul cu id-ul specificat
	dll_node *aux = br->list.head->next;
	while (aux != br->list.head && aux->data->id != id)
		aux = aux->next;
	if (aux == br->list.head) {
		fprintf(output, "403 Forbidden\n");
		return;
	}
	//se afiseaza url-urile paginilor stivei forward
	ll_node *curr = aux->data->forwardStack->list->head;
	print_forwardstack(curr, output);
	//se afiseaza url-ul paginii curente
	fprintf(output, "%s\n", aux->data->currentPage->url);
	//se afiseaza url-urile paginilor stivei backward
	curr = aux->data->backwardStack->list->head;
	while (curr) {
		fprintf(output, "%s\n", curr->data->url);
		curr = curr->next;
	}
}

//functie de eliberare a memoriei pentru o pagina
void free_page(page *p) {
	if (!p)
		return;
	free(p->description);
	free(p);
}

//functie de eliberare a memoriei pentru o stiva
void free_stack(stack *st) {
	if (!st)
		return;
	if (st->list) {
		ll_node *curr = st->list->head;
		while (curr) {
			ll_node *temp = curr;
			curr = curr->next;
			free_page(temp->data);
			free(temp);
		}
		free(st->list);
	}
	free(st);
}

//functie de eliberare a memoriei pentru un tab
void free_tab(tab *t) {
	if (!t)
		return;
	free_page(t->currentPage);
	free_stack(t->backwardStack);
	free_stack(t->forwardStack);
	free(t);
}

//functie de eliberare a memoriei pentru browser
void free_browser(browser *br) {
	if (!br)
		return;
	dll_node *curr = br->list.head->next;
	while (curr != br->list.head) {
		dll_node *temp = curr;
		curr = curr->next;
		free_tab(temp->data);
		free(temp);
	}
	free(br->list.head);
	free(br);
}

//functie de inchidere a tab-ului curent
void close_tab(browser *br, FILE *output) {
	if (br->current->id == 0) {
		fprintf(output, "403 Forbidden\n");
		return;
	}
	dll_node *aux = br->list.head->next;
	while (aux->data != br->current)
		aux = aux->next;
	//se sterge tab-ul curent din lista
	dll_node *removed = aux;
	removed->prev->next = aux->next;
	aux->next->prev = removed->prev;
	br->list.size--;
	//tab-ul curent devine tab-ul anterior
	br->current = aux->prev->data;
	//se elibereaza memoria tab-ului inchis
	free_tab(removed->data);
	free(removed);
}

//functie de deschidere a unui tab cu id-ul dat
void open_tab(browser *br, int id, FILE *output) {
	dll_node *aux = br->list.head->next;
	//se verifica daca exista tab-ul cu id-ul specificat
	while (aux != br->list.head && aux->data->id != id)
		aux = aux->next;
	if (aux == br->list.head) {
		fprintf(output, "403 Forbidden\n");
		return;
	}
	//tab-ul curent devine tab-ul cu id-ul dat
	br->current = aux->data;
}

//functie de navigare la tab-ul urmator sau anterior
void next_prev_tab(browser *br, int k) {
	if (!br)
		return;
	dll_node *aux = br->list.head->next;
	while (aux->data != br->current)
		aux = aux->next;
	//in functie de contorul k se decide directia de navigare
	if (k) {
		if (!aux->next->data)
			aux = aux->next;
		br->current = aux->next->data;
	} else {
		if (!aux->prev->data)
			aux = aux->prev;
		br->current = aux->prev->data;
		}
}

//functie de deschidere in tab-ul curent a unei pagini cu id-ul dat
void new_page(page *v, int p, browser *br, int id, FILE *output) {
	if (!br || !v)
		return;
	int i;
	for (i = 0; i <= p; i++)
		if (v[i].id == id)
			break;
	//se verifica daca exista pagina cu id-ul specificat in vectorul de pagini
	if (i > p) {
		fprintf(output, "403 Forbidden\n");
		return;
	}
	page *aux = br->current->currentPage;
	ll_node *new_node = malloc(sizeof(ll_node));
	DIE(!new_node, "Malloc failed");
	new_node->data = malloc(sizeof(page));
	DIE(!new_node->data, "Malloc failed");
	//se copiaza datele paginii curente in nodul nou
	new_node->data->id = aux->id;
	strcpy(new_node->data->url, aux->url);
	int n = strlen(aux->description) + 1;
	new_node->data->description = malloc(n);
	DIE(!new_node->data->description, "Malloc failed");
	memcpy(new_node->data->description, aux->description, n);
	//se adauga nodul in stiva backward
	new_node->next = br->current->backwardStack->list->head;
	br->current->backwardStack->list->head = new_node;
	br->current->backwardStack->list->size++;
	//se copiaza datele paginii cu id-ul dat in pagina curenta
	aux->id = v[i].id;
	memcpy(aux->url, v[i].url, strlen(v[i].url) + 1);
	free(aux->description);
	n = strlen(v[i].description) + 1;
	aux->description = malloc(n);
	DIE(!aux->description, "Malloc failed");
	memcpy(aux->description, v[i].description, n);
	//se elibereaza memoria pentru stiva forward
	linked_list *list = br->current->forwardStack->list;
	ll_node *curr = list->head;
	while (curr) {
		ll_node *temp = curr;
		curr = curr->next;
		free(temp->data->description);
		free(temp->data);
		free(temp);
	}
	list->head = NULL;
	list->size = 0;
}

//functie de navigare la pagina anterioara
void backward(browser *br, FILE *output) {
	if (!br)
		return;
	if (!br->current->backwardStack->list->size) {
		fprintf(output, "403 Forbidden\n");
		return;
	}
	page *aux = br->current->currentPage;
	ll_node *new_node = malloc(sizeof(ll_node));
	DIE(!new_node, "Malloc failed");
	new_node->data = malloc(sizeof(page));
	DIE(!new_node->data, "Malloc failed");
	//se copiaza datele paginii curente in nodul nou
	new_node->data->id = aux->id;
	strcpy(new_node->data->url, aux->url);
	int n = strlen(aux->description) + 1;
	new_node->data->description = malloc(n);
	DIE(!new_node->data->description, "Malloc failed");
	memcpy(new_node->data->description, aux->description, n);
	//se adauga nodul in stiva forward
	new_node->next = br->current->forwardStack->list->head;
	br->current->forwardStack->list->head = new_node;
	br->current->forwardStack->list->size++;
	ll_node *curr = br->current->backwardStack->list->head;
	//se copiaza datele paginii anterioare in pagina curenta
	aux->id = curr->data->id;
	memcpy(aux->url, curr->data->url, strlen(curr->data->url) + 1);
	n = strlen(curr->data->description) + 1;
	free(aux->description);
	aux->description = malloc(n);
	DIE(!aux->description, "Malloc failed");
	memcpy(aux->description, curr->data->description, n);
	//se elibereaza memoria pentru pagina anterioara, nou devenita curenta
	br->current->backwardStack->list->head = curr->next;
	if (curr) {
		free_page(curr->data);
		free(curr);
	}
	br->current->backwardStack->list->size--;
}

//functie de navigare la pagina urmatoare
void forward(browser *br, FILE *output) {
	if (!br)
		return;
	if (!br->current->forwardStack->list->size) {
		fprintf(output, "403 Forbidden\n");
		return;
	}
	page *aux = br->current->currentPage;
	ll_node *new_node = malloc(sizeof(ll_node));
	DIE(!new_node, "Malloc failed");
	new_node->data = malloc(sizeof(page));
	DIE(!new_node->data, "Malloc failed");
	//se copiaza datele paginii curente in nodul nou
	new_node->data->id = aux->id;
	strcpy(new_node->data->url, aux->url);
	int n = strlen(aux->description) + 1;
	new_node->data->description = malloc(n);
	DIE(!new_node->data->description, "Malloc failed");
	memcpy(new_node->data->description, aux->description, n);
	//se adauga nodul in stiva backward
	new_node->next = br->current->backwardStack->list->head;
	br->current->backwardStack->list->head = new_node;
	br->current->backwardStack->list->size++;
	ll_node *curr = br->current->forwardStack->list->head;
	//se copiaza datele paginii urmatoare in pagina curenta
	aux->id = curr->data->id;
	memcpy(aux->url, curr->data->url, strlen(curr->data->url) + 1);
	n = strlen(curr->data->description) + 1;
	free(aux->description);
	aux->description = malloc(n);
	DIE(!aux->description, "Malloc failed");
	memcpy(aux->description, curr->data->description, n);
	//se elibereaza memoria pentru pagina urmatoare, nou devenita curenta
	br->current->forwardStack->list->head = curr->next;
	if (curr) {
		free_page(curr->data);
		free(curr);
	}
	br->current->forwardStack->list->size--;
}

int main(void)
{
	browser *br;
	br = create_browser();
	int p, n, nr = 0;
	page *v = malloc(51 * sizeof(page));
	DIE(!v, "Malloc failed");
	v[0].id = 0;
	strcpy(v[0].url, "https://acs.pub.ro/");
	v[0].description = malloc(17 * sizeof(char));
	DIE(!v[0].description, "Malloc failed");
	strcpy(v[0].description, "Computer Science");
	char s[NMAX];
	FILE *input = fopen("tema1.in", "rt");
	fscanf(input, "%d", &p);
	for (int i = 1; i <= p; i++) {
		fscanf(input, "%d\n", &v[i].id);
		fgets(s, NMAX, input);
		s[strlen(s) - 1] = '\0';
		strcpy(v[i].url, s);
		fgets(s, NMAX, input);
		s[strlen(s) - 1] = '\0';
		v[i].description = malloc(strlen(s) + 1);
		DIE(!v[i].description, "Malloc failed");
		memcpy(v[i].description, s, strlen(s) + 1);
	}
	fscanf(input, "%d", &n);
	char command[13];
	FILE *output = fopen("tema1.out", "wt");
	for (int i = 0; i < n; i++) {
		fscanf(input, "%s", command);
		if (strcmp(command, "NEW_TAB") == 0) {
			nr++;
			new_tab(br, nr);
		}
		if (strcmp(command, "PRINT") == 0)
			print_list(br, output);
		if (strcmp(command, "PRINT_HISTORY") == 0) {
			int id;
			fscanf(input, "%d", &id);
			print_history(br, id, output);
		}
		if (strcmp(command, "CLOSE") == 0)
			close_tab(br, output);
		if (strcmp(command, "OPEN") == 0) {
			int id;
			fscanf(input, "%d", &id);
			open_tab(br, id, output);
		}
		if (strcmp(command, "NEXT") == 0)
			next_prev_tab(br, 1);
		if (strcmp(command, "PREV") == 0)
			next_prev_tab(br, 0);
		if (strcmp(command, "PAGE") == 0) {
			int id;
			fscanf(input, "%d", &id);
			new_page(v, p, br, id, output);
		}
		if (strcmp(command, "BACKWARD") == 0)
			backward(br, output);
		if (strcmp(command, "FORWARD") == 0)
			forward(br, output);
	}
	fclose(input);
	fclose(output);
	for (int i = 0; i <= p; i++)
		free(v[i].description);
	free(v);
	free_browser(br);
	return 0;
}
