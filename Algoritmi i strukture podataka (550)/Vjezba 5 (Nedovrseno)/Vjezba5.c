#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>


// VJEZBA 5:
//	Za dvije sortirane liste L1 i L2 (mogu se pročitati iz datoteke ili unijeti ručno,
//	bitno je samo da su sortirane), napisati program koji stvara novu vezanu listu tako da računa :
//		a) L1∪L2,
//		b) L1∩ L2.
//	Liste osim pokazivača na slijedeću strukturu imaju i jedan cjelobrojni element, po kojem su sortirane.

struct Cvor;
typedef struct Cvor* Pozicija;

struct Cvor {
	int Element;
	Pozicija next;
};

void citajListu(Pozicija);
void ispisiListu(Pozicija);
void Presjek(Pozicija, Pozicija, Pozicija);
void Unija(Pozicija, Pozicija, Pozicija);

void main(){
	Pozicija headL1, headL2, headP, headU;

	headL1 = (Pozicija)malloc(sizeof(struct Cvor));
	if (headL1 == NULL) return;
	headL1->next = NULL;

	headL2 = (Pozicija)malloc(sizeof(struct Cvor));
	if (headL2 == NULL) return;
	headL2->next = NULL;
	
	headP = (Pozicija)malloc(sizeof(struct Cvor));
	if (headP == NULL) return;
	headP->next = NULL;
	
	headU = (Pozicija)malloc(sizeof(struct Cvor));
	if (headU == NULL) return;
	headU->next = NULL;

	printf("Primjer - datoteka.txt\n");
	printf("#1 ) ");
	citajListu(headL1);
	printf("#2 ) ");
	citajListu(headL2);

	printf("\nLista 1: ");
	ispisiListu(headL1->next);

	printf("\nLista 2: ");
	ispisiListu(headL2->next);

	Presjek(headP, headL1->next, headL2->next);

	printf("\n\nPresjek (L1 n L2): ");
	ispisiListu(headP->next);
	printf("\n");

}

void citajListu(Pozicija P) {
	char dat[1024];
	Pozicija q, temp;

	printf("Unesite ime datoteke za citanje: ");
	scanf(" %s", dat);

	FILE* fp = fopen(dat, "r");

		if (fp == NULL) {
			printf("Greska! Datoteka ( %s ) nije otvorena.\n", dat);
			return;
		}

	int broj;
	while (fscanf(fp, "%d", &broj) == 1) {
		q = (Pozicija)malloc(sizeof(struct Cvor));
		if (q == NULL) {
			printf("\nGreska u alociranju memorije.\n");
			break;
		}
		q->Element = broj;

		temp = P;

		while (temp->next != NULL && temp->next->Element > q->Element) {
			temp = temp->next;
		}
		q->next = temp->next;
		temp->next = q;
	}
	fclose(fp);
}

void ispisiListu(Pozicija P) {
	while (P != NULL) {
		printf(" %d", P->Element);
		P = P->next;
	}
}

void Presjek(Pozicija Rez, Pozicija L1, Pozicija L2) {
	Pozicija zadnji = Rez;

	while (L1 != NULL && L2 != NULL) {
		if (L1->Element == L2->Element) {
			if (zadnji == Rez || zadnji->Element != L1->Element) {
				Pozicija noviCvor = (Pozicija)malloc(sizeof(struct Cvor));
				if (noviCvor == NULL) return;
				noviCvor->Element = L1->Element;
				noviCvor->next = NULL;

				zadnji->next = noviCvor;
				zadnji = noviCvor;
			}
			L1 = L1->next;
			L2 = L2->next;
		}
		else if (L1->Element > L2->Element) {
			L1 = L1->next;
		}
		else {
			L2 = L2->next;
		}
	}
}


void Unija(Pozicija Rez, Pozicija L1, Pozicija L2) {

}