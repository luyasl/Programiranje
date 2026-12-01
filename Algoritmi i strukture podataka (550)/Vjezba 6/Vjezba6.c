#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// VJEZBA 6
//	Napisati program koji pomoću vezanih listi simulira rad :
//		a) stoga,
//		b) reda.
//	Napomena: Funkcija "push" sprema cijeli broj, slučajno generirani u opsegu od 10 - 100.

typedef struct Node {
	int element;
	struct Node* next;
} Node;

// A) Stog
Node* push(Node* top);
Node* pop(Node* top);
// B) Red
void StaviURed(Node** front, Node** rear);
void SkiniSaReda(Node** front, Node** rear);

int main() {
	srand((unsigned)time(NULL));
	Node* head = NULL;

	head = push(head);
	head= pop(head);

	head = push(head);
	head = push(head);
	head = pop(head);

	while (head != NULL) {
		head = pop(head);
	}

	printf("\n");

	Node* front = NULL;
	Node* rear = NULL;
	
	StaviURed(&front, &rear);
	SkiniSaReda(&front, &rear);

	StaviURed(&front, &rear);
	StaviURed(&front, &rear);
	SkiniSaReda(&front, &rear);
	
	while (front != NULL) {
		SkiniSaReda(&front, &rear);
	}

	return 0;
}

Node* push(Node* top) {
	Node* novi = (Node*)malloc(sizeof(Node));
	if (novi == NULL) {
		printf("Greska pri alokaciji!\n");
		return;
	}
	novi->element = rand() % (100 - 10 + 1) + 10;
	novi->next = top;
	printf("Dodano na stog: %d.\n", novi->element);
	return novi;
}

Node* pop(Node* top) {
	if (top == NULL) {
		printf("Stog je prazan.\n");
		return;
	}
	Node* temp = top;
	printf("Skinut element sa stoga: %d\n", temp->element);
	
	Node* novi = top->next;
	free(temp);

	return novi;
}

void StaviURed(Node** front, Node** rear) {
	Node* novi = (Node*)malloc(sizeof(Node));
	if (novi == NULL) {
		printf("Greska pri alokaciji!\n");
		return;
	}

	novi->element = rand() % (100 - 10 + 1) + 10;
	novi->next = NULL;

	if (*rear == NULL) {
		*front = novi;
		*rear = novi;
	} else {
		(*rear)->next = novi;
		*rear = novi;
	}
	printf("Dodano u red: %d.\n", novi->element);
}

void SkiniSaReda(Node** front, Node** rear) {
	if (*front == NULL) {
		printf("Red je prazan.\n");
		return;
	}
	
	Node* temp = *front;
	printf("Skinut element iz reda: %d\n", temp->element);

	*front = (*front)->next;

	if (*front == NULL) {
		*rear = NULL;
	}

	free(temp);
}