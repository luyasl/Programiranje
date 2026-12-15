#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//	VJEZBA 8.
//		Napisati program koji iz datoteke čita postfiks izraz i zatim korištenjem stoga računa rezultat. Stog
//		je potrebno realizirati preko vezane liste.
//		-->	IZRAZ: 5*(2+1)+(7+1)*(7-5)

typedef struct Node {
	int element;
	struct Node* next;
} Node;

Node* push(Node* top, int broj);
Node* pop(Node* top, int* skinuti_broj);
int izracunajPostfix(const char* ime_datoteke);

int main() {
	int rezultat = izracunajPostfix("postfix.txt");
	printf("Rezultat postfiksnog izraza je: %d\n", rezultat);

	return 0;
}

Node* push(Node* top, int broj) {
	Node* novi = (Node*)malloc(sizeof(Node));
	if (novi == NULL) {
		printf("Greska pri alokaciji\n");
		return top;
	}
	novi->element = broj;
	novi->next = top;

	return novi;
}

Node* pop(Node* top, int* skinuti_broj) {
	if (top == NULL) {
		printf("Stog je prazan.\n");
		return NULL;
	}
	Node* temp = top;
	*skinuti_broj = temp->element;
	Node* novi_top = top->next;
	free(temp);
	
	return novi_top;
}

int izracunajPostfix(const char* ime_datoteke) {
	FILE* fp = fopen(ime_datoteke, "r");
	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke %s!\n", ime_datoteke);
		return 0;
	}

	Node* head = NULL;
	int znak = 0;

	while ((znak = fgetc(fp)) != EOF) {
		if (znak == ' ' || znak == '\n' || znak == '\r') {
			continue;
		}

		if (znak >= '0' && znak <= '9') {
			head = push(head, znak - '0');
		}
		else {
			int op2 = 0, op1 = 0;
			head = pop(head, &op2);
			head = pop(head, &op1);

			int rez = 0;
			switch (znak) {
			case '+': rez = op1 + op2; break;
			case '-': rez = op1 - op2; break;
			case '*': rez = op1 * op2; break;
			case '/':
				if (op2 == 0) {
					printf("Greska, dijeljenje s nulom\n");
					fclose(fp);
					return 0;
				}
				rez = op1 / op2;
				break;
			default:
				printf("Nepoznat operator: %c\n", znak);
				break;
			}
			head = push(head, rez);
		}
	}

	fclose(fp);

	int konacni_rezultat = 0;
	head = pop(head, &konacni_rezultat);

	return konacni_rezultat;
}
