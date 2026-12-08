#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//	VJEZBA 7. 
//		Napisati program koji pomoću vezanih listi simulira rad :
//			a) cirkularnog stoga (maksimalni broj elemenata na stogu definira korisnik kad se program pokrene),
//			b) reda s prioritetom (prioritet može biti od 1 - 5 i generira se slučajno, a veći broj znači i veći prioritet).
//		Napomena: Funkcija "push" sprema cijeli broj, slučajno generirani u opsegu od 10 - 100.

typedef struct Node {
	int element;
	int prioritet;
	struct Node* next;
} Node;

// A) Stog
Node* push(Node* top, int* trenutni_br, int kapacitet);
Node* pop(Node* top, int* trenutni_br);
// B) Red
void StaviURed(Node** front, Node** rear);
void SkiniSaReda(Node** front, Node** rear);

int main() {
	srand((unsigned)time(NULL));
	Node* head = NULL;
	int trenutni_br = 0;

	printf("Odredi max kapacitet stoga: ");
	int kapacitet = 0;
	scanf("%d", &kapacitet);

	if (kapacitet <= 0) {
		printf("Kapacitet mora biti veci od 0\n");
		return 1;
	}

	printf("\n");

	for (int i = 0; i < kapacitet; i++) {
		head = push(head, &trenutni_br, kapacitet);
	}

	head = push(head, &trenutni_br, kapacitet);
	head = pop(head, &trenutni_br);
	head = push(head, &trenutni_br, kapacitet);

	while (head != NULL) {
		head = pop(head, &trenutni_br);
	}

	printf("\n");

	Node* front = NULL;
	Node* rear = NULL;

	StaviURed(&front, &rear);
	StaviURed(&front, &rear);
	StaviURed(&front, &rear);
	SkiniSaReda(&front, &rear);

	while (front != NULL) {
		SkiniSaReda(&front, &rear);
	}

	return 0;
}

Node* push(Node* top, int *trenutni_br, int kapacitet) {
	Node* novi = (Node*)malloc(sizeof(Node));
	if (novi == NULL) {
		printf("Greska pri alokaciji\n");
		return top;
	}
	novi->element = rand() % (100 - 10 + 1) + 10;

	if (*trenutni_br == kapacitet) {
		if (kapacitet == 1) {
			printf("Stog je pun. Prebrisujem element: %d\n", top->element);
			free(top);
			top = NULL;
		}
		else {
			Node* temp = top;
			while (temp->next->next != NULL) {
				temp = temp->next;
			}
			printf("Stog je pun. Izbacujem najstariji element sa dna: %d\n", temp->next->element);
			free(temp->next); 
			temp->next = NULL; 
		}
		(*trenutni_br)--;
	}

	novi->next = top;
	(*trenutni_br)++;
	printf("Dodano na stog: %d (Trenutno elemenata: %d/%d)\n", novi->element, *trenutni_br, kapacitet);

	return novi;
}

Node* pop(Node* top, int* trenutni_br) {
	if (top == NULL) {
		printf("Stog je prazan.\n");
		return NULL;
	}
	Node* temp = top;
	printf("Skinut element sa stoga: %d\n", temp->element);

	Node* novi = top->next;
	free(temp);
	(*trenutni_br)--;

	return novi;
}

void StaviURed(Node** front, Node** rear) {
	Node* novi = (Node*)malloc(sizeof(Node));
	if (novi == NULL) {
		printf("Greska pri alokaciji.\n");
		return;
	}

	novi->element = rand() % (100 - 10 + 1) + 10;
	novi->prioritet = rand() % 5 + 1;
	novi->next = NULL;

	if (*rear == NULL) {
		*front = novi;
		*rear = novi;
	}
	else if (novi->prioritet > (*front)->prioritet) {
		novi->next = *front;
		*front = novi;
	}
	else {
		Node* temp = *front;
		while (temp->next != NULL && temp->next->prioritet >= novi->prioritet) {
			temp = temp->next;
		}
		novi->next = temp->next;
		temp->next = novi;

		if (novi->next == NULL) {
			*rear = novi;
		}
	}
	printf("Dodano u red: %d (Prioritet: %d).\n", novi->element, novi->prioritet);
}

void SkiniSaReda(Node** front, Node** rear) {
	if (*front == NULL) {
		printf("Red je prazan.\n");
		return;
	}

	Node* temp = *front;
	printf("Skinut element iz reda: %d (Prioritet: %d)\n", temp->element, temp->prioritet);

	*front = (*front)->next;

	if (*front == NULL) {
		*rear = NULL;
	}

	free(temp);
}